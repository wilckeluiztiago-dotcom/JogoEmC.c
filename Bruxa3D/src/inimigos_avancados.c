/*
 * BRUXA 3D - Inimigos Avançados
 * Autor: Luiz Tiago Wilcke
 * 
 * Implementação de inimigos com comportamentos especiais
 */

#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "../include/inimigos_avancados.h"
#include "../include/matematica.h"
#include "../include/mapa.h"

/* Storage para dados extras (usando o campo existente ou alocação) */
static DadosInimigoAvancado dados_avancados[MAX_INIMIGOS];

/* Verificar se é inimigo avançado */
bool inimigo_e_avancado(TipoInimigo tipo) {
    return tipo >= INIMIGO_MAGO;
}

/* Obter dados avançados */
DadosInimigoAvancado* inimigo_avancado_dados(Inimigo* inimigo) {
    /* Usar índice baseado na posição no array do jogo (simplificado) */
    static int contador = 0;
    if (contador >= MAX_INIMIGOS) contador = 0;
    return &dados_avancados[contador++];
}

/* Inicializar inimigo avançado */
void inimigo_avancado_inicializar(Inimigo* inimigo, TipoInimigo tipo, Vetor2D posicao) {
    inimigo->posicao = posicao;
    inimigo->tipo = tipo;
    inimigo->vivo = true;
    inimigo->ativo = true;
    inimigo->movedir = 8; /* DI_NODIR - Crucial to prevent garbage memory access */
    inimigo->movecount = 0;
    
    switch (tipo) {
        case INIMIGO_MAGO:
            inimigo->vida = MAGO_VIDA;
            inimigo->dano = MAGO_DANO;
            inimigo->distancia_ataque = MAGO_DISTANCIA_ATAQUE;
            inimigo->distancia_alerta = 15.0f;
            break;
            
        case INIMIGO_GOLEM:
            inimigo->vida = GOLEM_VIDA;
            inimigo->dano = GOLEM_DANO;
            inimigo->distancia_ataque = 2.0f;
            inimigo->distancia_alerta = 10.0f;
            break;
            
        case INIMIGO_FANTASMA:
            inimigo->vida = FANTASMA_VIDA;
            inimigo->dano = FANTASMA_DANO;
            inimigo->distancia_ataque = 1.5f;
            inimigo->distancia_alerta = 12.0f;
            break;
            
        case INIMIGO_CHEFE:
            inimigo->vida = CHEFE_VIDA;
            inimigo->dano = CHEFE_DANO;
            inimigo->distancia_ataque = 8.0f;
            inimigo->distancia_alerta = 20.0f;
            break;
            
        default:
            /* Tipos normais tratados pela IA padrão */
            break;
    }
}

/* === MAGO === */
void mago_atualizar(Inimigo* inimigo, Jogo* jogo, float delta_time) {
    static float cooldown_mago[MAX_INIMIGOS] = {0};
    static int idx_mago = 0;
    
    float dist = vetor2d_distancia(inimigo->posicao, jogo->jogador.posicao);
    
    /* Atualizar cooldown */
    if (cooldown_mago[idx_mago % MAX_INIMIGOS] > 0) {
        cooldown_mago[idx_mago % MAX_INIMIGOS] -= delta_time;
    }
    
    /* Comportamento: manter distância e atacar */
    if (dist <= inimigo->distancia_alerta) {
        if (dist < 5.0f) {
            /* Muito perto, fugir */
            float dx = inimigo->posicao.x - jogo->jogador.posicao.x;
            float dy = inimigo->posicao.y - jogo->jogador.posicao.y;
            float len = sqrtf(dx * dx + dy * dy);
            if (len > 0) {
                dx /= len; dy /= len;
                float nova_x = inimigo->posicao.x + dx * 2.0f * delta_time;
                float nova_y = inimigo->posicao.y + dy * 2.0f * delta_time;
                if (!mapa_e_parede(jogo->mapa_atual, (int)nova_x, (int)nova_y)) {
                    inimigo->posicao.x = nova_x;
                    inimigo->posicao.y = nova_y;
                }
            }
        }
        
        /* Atacar */
        if (dist <= inimigo->distancia_ataque && cooldown_mago[idx_mago % MAX_INIMIGOS] <= 0) {
            mago_lancar_magia(inimigo, jogo);
            cooldown_mago[idx_mago % MAX_INIMIGOS] = MAGO_COOLDOWN;
        }
    }
    
    idx_mago++;
}

void mago_lancar_magia(Inimigo* inimigo, Jogo* jogo) {
    if (jogo->num_projeteis >= MAX_PROJETEIS) return;
    
    Projetil* p = &jogo->projeteis[jogo->num_projeteis++];
    p->posicao = inimigo->posicao;
    
    float dx = jogo->jogador.posicao.x - inimigo->posicao.x;
    float dy = jogo->jogador.posicao.y - inimigo->posicao.y;
    float len = sqrtf(dx * dx + dy * dy);
    
    p->direcao.x = dx / len;
    p->direcao.y = dy / len;
    p->velocidade = 6.0f;
    p->dano = MAGO_DANO;
    p->do_jogador = false;
    p->ativo = true;
    p->tipo = 1;  /* Projétil mágico */
}

void mago_teleportar(Inimigo* inimigo, Jogo* jogo) {
    /* Teleportar para posição aleatória próxima */
    for (int tentativas = 0; tentativas < 10; tentativas++) {
        float angulo = ((float)rand() / RAND_MAX) * 2 * PI;
        float dist = 3.0f + ((float)rand() / RAND_MAX) * 5.0f;
        
        float nova_x = inimigo->posicao.x + cosf(angulo) * dist;
        float nova_y = inimigo->posicao.y + sinf(angulo) * dist;
        
        if (!mapa_e_parede(jogo->mapa_atual, (int)nova_x, (int)nova_y)) {
            inimigo->posicao.x = nova_x;
            inimigo->posicao.y = nova_y;
            break;
        }
    }
}

/* === GOLEM === */
void golem_atualizar(Inimigo* inimigo, Jogo* jogo, float delta_time) {
    static float cooldown_esmagar[MAX_INIMIGOS] = {0};
    static int idx_golem = 0;
    
    float dist = vetor2d_distancia(inimigo->posicao, jogo->jogador.posicao);
    
    if (cooldown_esmagar[idx_golem % MAX_INIMIGOS] > 0) {
        cooldown_esmagar[idx_golem % MAX_INIMIGOS] -= delta_time;
    }
    
    /* Golem: lento mas persistente */
    if (dist <= inimigo->distancia_alerta) {
        /* Perseguir lentamente */
        float dx = jogo->jogador.posicao.x - inimigo->posicao.x;
        float dy = jogo->jogador.posicao.y - inimigo->posicao.y;
        float len = sqrtf(dx * dx + dy * dy);
        
        if (len > 0) {
            dx /= len; dy /= len;
            float vel = GOLEM_VELOCIDADE * delta_time;
            float nova_x = inimigo->posicao.x + dx * vel;
            float nova_y = inimigo->posicao.y + dy * vel;
            
            if (!mapa_e_parede(jogo->mapa_atual, (int)nova_x, (int)nova_y)) {
                inimigo->posicao.x = nova_x;
                inimigo->posicao.y = nova_y;
            }
        }
        
        /* Ataque esmagar */
        if (dist <= inimigo->distancia_ataque && cooldown_esmagar[idx_golem % MAX_INIMIGOS] <= 0) {
            golem_esmagar(inimigo, jogo);
            cooldown_esmagar[idx_golem % MAX_INIMIGOS] = 2.0f;
        }
    }
    
    idx_golem++;
}

void golem_esmagar(Inimigo* inimigo, Jogo* jogo) {
    /* Ataque de área */
    float dist = vetor2d_distancia(inimigo->posicao, jogo->jogador.posicao);
    if (dist < 3.0f) {
        /* jogo->jogador.vida -= GOLEM_DANO; // Dano desativado (GOD MODE) */
    }
}

/* === FANTASMA === */
void fantasma_atualizar(Inimigo* inimigo, Jogo* jogo, float delta_time) {
    static float timer_invis[MAX_INIMIGOS] = {0};
    static bool invisivel[MAX_INIMIGOS] = {false};
    static int idx_fantasma = 0;
    int idx = idx_fantasma % MAX_INIMIGOS;
    
    float dist = vetor2d_distancia(inimigo->posicao, jogo->jogador.posicao);
    
    /* Alternar invisibilidade */
    timer_invis[idx] += delta_time;
    if (timer_invis[idx] >= FANTASMA_INVIS_TEMPO) {
        timer_invis[idx] = 0;
        invisivel[idx] = !invisivel[idx];
    }
    
    /* Fantasma: atravessa paredes, muito rápido */
    if (dist <= inimigo->distancia_alerta) {
        float dx = jogo->jogador.posicao.x - inimigo->posicao.x;
        float dy = jogo->jogador.posicao.y - inimigo->posicao.y;
        float len = sqrtf(dx * dx + dy * dy);
        
        if (len > 0) {
            dx /= len; dy /= len;
            float vel = FANTASMA_VELOCIDADE * delta_time;
            
            /* Fantasma atravessa paredes! */
            inimigo->posicao.x += dx * vel;
            inimigo->posicao.y += dy * vel;
        }
        
        /* Ataque de drenagem */
        if (dist <= inimigo->distancia_ataque && !invisivel[idx]) {
            fantasma_drenar(inimigo, jogo);
        }
    }
    
    idx_fantasma++;
}

void fantasma_drenar(Inimigo* inimigo, Jogo* jogo) {
    /* Drena mana em vez de vida */
    /* jogo->jogador.mana -= 5; // Desativado */
    inimigo->vida += 2;  /* Cura ao drenar */
    if (inimigo->vida > FANTASMA_VIDA) {
        inimigo->vida = FANTASMA_VIDA;
    }
}

bool fantasma_pode_atravessar(Inimigo* inimigo, Mapa* mapa, float x, float y) {
    (void)inimigo;
    (void)mapa;
    (void)x;
    (void)y;
    return true;  /* Fantasma sempre pode atravessar */
}

/* === CHEFE === */
void chefe_atualizar(Inimigo* inimigo, Jogo* jogo, float delta_time) {
    static float timer_invocar = 0;
    static float timer_ataque = 0;
    static int fase = 1;
    
    float dist = vetor2d_distancia(inimigo->posicao, jogo->jogador.posicao);
    
    /* Determinar fase baseado na vida */
    float vida_pct = (float)inimigo->vida / CHEFE_VIDA;
    if (vida_pct < 0.33f) fase = 3;
    else if (vida_pct < 0.66f) fase = 2;
    else fase = 1;
    
    timer_invocar += delta_time;
    timer_ataque += delta_time;
    
    /* Fase 1: Invocar e atacar */
    if (fase == 1) {
        if (timer_invocar >= 5.0f) {
            chefe_invocar_minions(inimigo, jogo);
            timer_invocar = 0;
        }
    }
    
    /* Fase 2: Mais agressivo */
    if (fase >= 2) {
        /* Perseguir */
        if (dist > 3.0f) {
            float dx = jogo->jogador.posicao.x - inimigo->posicao.x;
            float dy = jogo->jogador.posicao.y - inimigo->posicao.y;
            float len = sqrtf(dx * dx + dy * dy);
            
            if (len > 0) {
                dx /= len; dy /= len;
                float vel = 1.5f * delta_time;
                float nova_x = inimigo->posicao.x + dx * vel;
                float nova_y = inimigo->posicao.y + dy * vel;
                
                if (!mapa_e_parede(jogo->mapa_atual, (int)nova_x, (int)nova_y)) {
                    inimigo->posicao.x = nova_x;
                    inimigo->posicao.y = nova_y;
                }
            }
        }
        
        if (timer_ataque >= 2.0f && dist <= inimigo->distancia_ataque) {
            chefe_ataque_devastador(inimigo, jogo);
            timer_ataque = 0;
        }
    }
    
    /* Fase 3: Frenético */
    if (fase == 3) {
        if (timer_invocar >= 3.0f) {
            chefe_invocar_minions(inimigo, jogo);
            timer_invocar = 0;
        }
    }
}

void chefe_invocar_minions(Inimigo* inimigo, Jogo* jogo) {
    /* Invocar esqueletos ao redor */
    for (int i = 0; i < CHEFE_INVOCACOES && jogo->num_inimigos < MAX_INIMIGOS; i++) {
        float angulo = ((float)i / CHEFE_INVOCACOES) * 2 * PI;
        float dist = 3.0f;
        
        Vetor2D pos = {
            inimigo->posicao.x + cosf(angulo) * dist,
            inimigo->posicao.y + sinf(angulo) * dist
        };
        
        if (!mapa_e_parede(jogo->mapa_atual, (int)pos.x, (int)pos.y)) {
            Inimigo* minion = &jogo->inimigos[jogo->num_inimigos++];
            minion->posicao = pos;
            minion->tipo = INIMIGO_ESQUELETO;
            minion->vida = 30;
            minion->dano = 10;
            minion->vivo = true;
            minion->ativo = true;
            minion->distancia_ataque = 1.5f;
            minion->distancia_alerta = 10.0f;
        }
    }
}

void chefe_ataque_devastador(Inimigo* inimigo, Jogo* jogo) {
    /* Criar múltiplos projéteis em cone */
    for (int i = 0; i < 5; i++) {
        if (jogo->num_projeteis >= MAX_PROJETEIS) break;
        
        Projetil* p = &jogo->projeteis[jogo->num_projeteis++];
        p->posicao = inimigo->posicao;
        
        float dx = jogo->jogador.posicao.x - inimigo->posicao.x;
        float dy = jogo->jogador.posicao.y - inimigo->posicao.y;
        float angulo = atan2f(dy, dx);
        float spread = ((float)i - 2.0f) * 0.2f;
        
        p->direcao.x = cosf(angulo + spread);
        p->direcao.y = sinf(angulo + spread);
        p->velocidade = 8.0f;
        p->dano = CHEFE_DANO;
        p->do_jogador = false;
        p->ativo = true;
        p->tipo = 2;  /* Projétil do boss */
    }
}
