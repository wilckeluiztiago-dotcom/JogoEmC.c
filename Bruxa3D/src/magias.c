/*
 * BRUXA 3D - Sistema de Magias
 * Autor: Luiz Tiago Wilcke
 * 
 * Implementação das magias da bruxa Larissa
 */

#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "../include/magias.h"
#include "../include/matematica.h"
#include "../include/mapa.h"

/* Nomes das magias */
static const char* nomes_magias[] = {
    "Bola de Fogo",
    "Raio de Gelo",
    "Invocar Familiar",
    "Escudo Magico",
    "Cura",
    "Relampago",
    "Nuvem Venenosa",
    "Teleporte"
};

/* Inicialização */
void magias_inicializar(SistemaMagias* sistema) {
    memset(sistema, 0, sizeof(SistemaMagias));
    
    /* Bola de Fogo */
    sistema->magias[0] = (Magia){
        .tipo = MAGIA_BOLA_FOGO,
        .nome = nomes_magias[0],
        .custo_mana = MAGIA_FOGO_CUSTO,
        .cooldown = MAGIA_FOGO_COOLDOWN,
        .dano_base = MAGIA_FOGO_DANO,
        .raio_efeito = MAGIA_FOGO_RAIO,
        .cor = COR_MAGIA_FOGO,
        .desbloqueada = true,
        .estado = MAGIA_INATIVA
    };
    
    /* Raio de Gelo */
    sistema->magias[1] = (Magia){
        .tipo = MAGIA_RAIO_GELO,
        .nome = nomes_magias[1],
        .custo_mana = MAGIA_GELO_CUSTO,
        .cooldown = MAGIA_GELO_COOLDOWN,
        .duracao = MAGIA_GELO_DURACAO,
        .dano_base = MAGIA_GELO_DANO,
        .cor = COR_MAGIA_GELO,
        .desbloqueada = true,
        .estado = MAGIA_INATIVA
    };
    
    /* Invocar */
    sistema->magias[2] = (Magia){
        .tipo = MAGIA_INVOCAR,
        .nome = nomes_magias[2],
        .custo_mana = MAGIA_INVOCAR_CUSTO,
        .cooldown = MAGIA_INVOCAR_COOLDOWN,
        .duracao = MAGIA_INVOCAR_DURACAO,
        .cor = COR_MAGIA_INVOCAR,
        .desbloqueada = true,
        .estado = MAGIA_INATIVA
    };
    
    /* Escudo */
    sistema->magias[3] = (Magia){
        .tipo = MAGIA_ESCUDO,
        .nome = nomes_magias[3],
        .custo_mana = MAGIA_ESCUDO_CUSTO,
        .cooldown = MAGIA_ESCUDO_COOLDOWN,
        .duracao = MAGIA_ESCUDO_DURACAO,
        .cor = COR_MAGIA_ESCUDO,
        .desbloqueada = true,
        .estado = MAGIA_INATIVA
    };
    
    /* Cura */
    sistema->magias[4] = (Magia){
        .tipo = MAGIA_CURA,
        .nome = nomes_magias[4],
        .custo_mana = MAGIA_CURA_CUSTO,
        .cooldown = MAGIA_CURA_COOLDOWN,
        .cor = COR_MAGIA_CURA,
        .desbloqueada = true,
        .estado = MAGIA_INATIVA
    };
    
    /* Relâmpago */
    sistema->magias[5] = (Magia){
        .tipo = MAGIA_RELAMPAGO,
        .nome = nomes_magias[5],
        .custo_mana = MAGIA_RELAMPAGO_CUSTO,
        .cooldown = MAGIA_RELAMPAGO_COOLDOWN,
        .dano_base = MAGIA_RELAMPAGO_DANO,
        .cor = COR_MAGIA_RELAMPAGO,
        .desbloqueada = true,
        .estado = MAGIA_INATIVA
    };
    
    /* Veneno */
    sistema->magias[6] = (Magia){
        .tipo = MAGIA_VENENO,
        .nome = nomes_magias[6],
        .custo_mana = MAGIA_VENENO_CUSTO,
        .cooldown = MAGIA_VENENO_COOLDOWN,
        .duracao = MAGIA_VENENO_DURACAO,
        .dano_base = MAGIA_VENENO_DANO,
        .raio_efeito = MAGIA_VENENO_RAIO,
        .cor = COR_MAGIA_VENENO,
        .desbloqueada = true,
        .estado = MAGIA_INATIVA
    };
    
    /* Teleporte */
    sistema->magias[7] = (Magia){
        .tipo = MAGIA_TELEPORTE,
        .nome = nomes_magias[7],
        .custo_mana = MAGIA_TELEPORTE_CUSTO,
        .cooldown = MAGIA_TELEPORTE_COOLDOWN,
        .cor = COR_MAGIA_TELEPORTE,
        .desbloqueada = true,
        .estado = MAGIA_INATIVA
    };
    
    sistema->num_magias = 8;
    sistema->magia_selecionada = 0;
}

/* Atualização */
void magias_atualizar(SistemaMagias* sistema, Jogo* jogo, float delta_time) {
    /* Atualizar cooldowns */
    for (int i = 0; i < sistema->num_magias; i++) {
        if (sistema->magias[i].cooldown_atual > 0) {
            sistema->magias[i].cooldown_atual -= delta_time;
            if (sistema->magias[i].cooldown_atual < 0) {
                sistema->magias[i].cooldown_atual = 0;
            }
        }
    }
    
    /* Atualizar escudo */
    if (sistema->escudo_ativo > 0) {
        sistema->escudo_ativo -= delta_time;
    }
    
    /* Atualizar nuvem de veneno */
    if (sistema->veneno_ativo) {
        sistema->veneno_tempo -= delta_time;
        if (sistema->veneno_tempo <= 0) {
            sistema->veneno_ativo = false;
        } else {
            /* Aplicar dano a inimigos na área */
            for (int i = 0; i < jogo->num_inimigos; i++) {
                Inimigo* ini = &jogo->inimigos[i];
                if (!ini->vivo) continue;
                
                float dist = vetor2d_distancia(ini->posicao, sistema->veneno_posicao);
                if (dist <= MAGIA_VENENO_RAIO) {
                    ini->vida -= (int)(MAGIA_VENENO_DANO * delta_time);
                    if (ini->vida <= 0) {
                        ini->vivo = false;
                        jogo->inimigos_mortos++;
                        jogo->pontuacao += 100;
                    }
                }
            }
        }
    }
    
    /* Atualizar familiares */
    for (int i = 0; i < 4; i++) {
        Familiar* f = &sistema->familiares[i];
        if (!f->ativo) continue;
        
        f->tempo_ativo += delta_time;
        if (f->tempo_ativo >= f->duracao) {
            f->ativo = false;
            sistema->num_familiares--;
            continue;
        }
        
        /* Familiar ataca inimigos próximos */
        float menor_dist = 10.0f;
        Inimigo* alvo = NULL;
        
        for (int j = 0; j < jogo->num_inimigos; j++) {
            Inimigo* ini = &jogo->inimigos[j];
            if (!ini->vivo) continue;
            
            float dist = vetor2d_distancia(f->posicao, ini->posicao);
            if (dist < menor_dist) {
                menor_dist = dist;
                alvo = ini;
            }
        }
        
        if (alvo) {
            /* Mover em direção ao alvo */
            float dx = alvo->posicao.x - f->posicao.x;
            float dy = alvo->posicao.y - f->posicao.y;
            float len = sqrtf(dx * dx + dy * dy);
            if (len > 0) {
                f->posicao.x += (dx / len) * 3.0f * delta_time;
                f->posicao.y += (dy / len) * 3.0f * delta_time;
            }
            
            /* Atacar se próximo */
            if (menor_dist < 1.0f) {
                alvo->vida -= (int)(15 * delta_time);
                if (alvo->vida <= 0) {
                    alvo->vivo = false;
                    jogo->inimigos_mortos++;
                    jogo->pontuacao += 100;
                }
            }
        } else {
            /* Orbitar jogador */
            float angulo = f->tempo_ativo * 2.0f + (float)i * PI / 2;
            f->posicao.x = jogo->jogador.posicao.x + cosf(angulo) * 2.0f;
            f->posicao.y = jogo->jogador.posicao.y + sinf(angulo) * 2.0f;
        }
    }
}

/* Usar magia */
bool magias_usar(SistemaMagias* sistema, Jogo* jogo, TipoMagia tipo) {
    Magia* m = NULL;
    for (int i = 0; i < sistema->num_magias; i++) {
        if (sistema->magias[i].tipo == tipo) {
            m = &sistema->magias[i];
            break;
        }
    }
    
    if (!m) return false;
    if (!m->desbloqueada) return false;
    if (m->cooldown_atual > 0) return false;
    if (jogo->jogador.mana < m->custo_mana) return false;
    
    /* Usar magia */
    jogo->jogador.mana -= m->custo_mana;
    m->cooldown_atual = m->cooldown;
    
    switch (tipo) {
        case MAGIA_BOLA_FOGO: magia_bola_fogo(sistema, jogo); break;
        case MAGIA_RAIO_GELO: magia_raio_gelo(sistema, jogo); break;
        case MAGIA_INVOCAR: magia_invocar(sistema, jogo); break;
        case MAGIA_ESCUDO: magia_escudo(sistema, jogo); break;
        case MAGIA_CURA: magia_cura(sistema, jogo); break;
        case MAGIA_RELAMPAGO: magia_relampago(sistema, jogo); break;
        case MAGIA_VENENO: magia_veneno(sistema, jogo); break;
        case MAGIA_TELEPORTE: magia_teleporte(sistema, jogo); break;
    }
    
    return true;
}

bool magias_usar_selecionada(SistemaMagias* sistema, Jogo* jogo) {
    if (sistema->magia_selecionada < 0 || sistema->magia_selecionada >= sistema->num_magias) {
        return false;
    }
    return magias_usar(sistema, jogo, sistema->magias[sistema->magia_selecionada].tipo);
}

void magias_selecionar(SistemaMagias* sistema, int indice) {
    if (indice >= 0 && indice < sistema->num_magias) {
        sistema->magia_selecionada = indice;
    }
}

void magias_selecionar_proxima(SistemaMagias* sistema) {
    sistema->magia_selecionada++;
    if (sistema->magia_selecionada >= sistema->num_magias) {
        sistema->magia_selecionada = 0;
    }
}

void magias_selecionar_anterior(SistemaMagias* sistema) {
    sistema->magia_selecionada--;
    if (sistema->magia_selecionada < 0) {
        sistema->magia_selecionada = sistema->num_magias - 1;
    }
}

/* Implementação das magias */
void magia_bola_fogo(SistemaMagias* sistema, Jogo* jogo) {
    (void)sistema;
    
    if (jogo->num_projeteis >= MAX_PROJETEIS) return;
    
    Projetil* p = &jogo->projeteis[jogo->num_projeteis++];
    p->posicao = jogo->jogador.posicao;
    p->direcao.x = cosf(jogo->jogador.angulo);
    p->direcao.y = sinf(jogo->jogador.angulo);
    p->velocidade = 10.0f;
    p->dano = MAGIA_FOGO_DANO;
    p->do_jogador = true;
    p->ativo = true;
    p->tipo = 3;  /* Bola de fogo */
}

void magia_raio_gelo(SistemaMagias* sistema, Jogo* jogo) {
    (void)sistema;
    
    if (jogo->num_projeteis >= MAX_PROJETEIS) return;
    
    Projetil* p = &jogo->projeteis[jogo->num_projeteis++];
    p->posicao = jogo->jogador.posicao;
    p->direcao.x = cosf(jogo->jogador.angulo);
    p->direcao.y = sinf(jogo->jogador.angulo);
    p->velocidade = 12.0f;
    p->dano = MAGIA_GELO_DANO;
    p->do_jogador = true;
    p->ativo = true;
    p->tipo = 4;  /* Raio de gelo */
}

void magia_invocar(SistemaMagias* sistema, Jogo* jogo) {
    /* Encontrar slot livre para familiar */
    for (int i = 0; i < 4; i++) {
        if (!sistema->familiares[i].ativo) {
            Familiar* f = &sistema->familiares[i];
            f->posicao = jogo->jogador.posicao;
            f->vida = 50;
            f->duracao = MAGIA_INVOCAR_DURACAO;
            f->tempo_ativo = 0;
            f->ativo = true;
            f->tipo = 0;
            sistema->num_familiares++;
            break;
        }
    }
}

void magia_escudo(SistemaMagias* sistema, Jogo* jogo) {
    (void)jogo;
    sistema->escudo_ativo = MAGIA_ESCUDO_DURACAO;
    sistema->escudo_forca = MAGIA_ESCUDO_ABSORCAO;
}

void magia_cura(SistemaMagias* sistema, Jogo* jogo) {
    (void)sistema;
    jogo->jogador.vida += MAGIA_CURA_QUANTIDADE;
    if (jogo->jogador.vida > VIDA_MAXIMA) {
        jogo->jogador.vida = VIDA_MAXIMA;
    }
}

void magia_relampago(SistemaMagias* sistema, Jogo* jogo) {
    (void)sistema;
    
    /* Acertar inimigo mais próximo na direção de visão */
    float menor_dist = 15.0f;
    Inimigo* alvo = NULL;
    
    for (int i = 0; i < jogo->num_inimigos; i++) {
        Inimigo* ini = &jogo->inimigos[i];
        if (!ini->vivo) continue;
        
        /* Verificar se está na direção de visão */
        float dx = ini->posicao.x - jogo->jogador.posicao.x;
        float dy = ini->posicao.y - jogo->jogador.posicao.y;
        float dist = sqrtf(dx * dx + dy * dy);
        
        float angulo_inimigo = atan2f(dy, dx);
        float diff_angulo = fabsf(normalizar_angulo(angulo_inimigo - jogo->jogador.angulo));
        
        if (diff_angulo < 0.5f && dist < menor_dist) {
            menor_dist = dist;
            alvo = ini;
        }
    }
    
    if (alvo) {
        alvo->vida -= MAGIA_RELAMPAGO_DANO;
        if (alvo->vida <= 0) {
            alvo->vivo = false;
            jogo->inimigos_mortos++;
            jogo->pontuacao += 100;
        }
    }
}

void magia_veneno(SistemaMagias* sistema, Jogo* jogo) {
    /* Criar nuvem de veneno à frente do jogador */
    sistema->veneno_ativo = true;
    sistema->veneno_tempo = MAGIA_VENENO_DURACAO;
    sistema->veneno_posicao.x = jogo->jogador.posicao.x + cosf(jogo->jogador.angulo) * 3.0f;
    sistema->veneno_posicao.y = jogo->jogador.posicao.y + sinf(jogo->jogador.angulo) * 3.0f;
}

void magia_teleporte(SistemaMagias* sistema, Jogo* jogo) {
    (void)sistema;
    
    float nova_x = jogo->jogador.posicao.x + cosf(jogo->jogador.angulo) * MAGIA_TELEPORTE_DIST;
    float nova_y = jogo->jogador.posicao.y + sinf(jogo->jogador.angulo) * MAGIA_TELEPORTE_DIST;
    
    /* Verificar se destino é válido */
    if (!mapa_e_parede(jogo->mapa_atual, (int)nova_x, (int)nova_y)) {
        jogo->jogador.posicao.x = nova_x;
        jogo->jogador.posicao.y = nova_y;
    }
}

/* Utilitários */
const char* magia_obter_nome(TipoMagia tipo) {
    if (tipo >= 0 && tipo < 8) {
        return nomes_magias[tipo];
    }
    return "Desconhecida";
}

int magia_obter_custo(SistemaMagias* sistema, TipoMagia tipo) {
    for (int i = 0; i < sistema->num_magias; i++) {
        if (sistema->magias[i].tipo == tipo) {
            return sistema->magias[i].custo_mana;
        }
    }
    return 0;
}

bool magia_disponivel(SistemaMagias* sistema, TipoMagia tipo, int mana_atual) {
    for (int i = 0; i < sistema->num_magias; i++) {
        if (sistema->magias[i].tipo == tipo) {
            Magia* m = &sistema->magias[i];
            return m->desbloqueada && m->cooldown_atual <= 0 && mana_atual >= m->custo_mana;
        }
    }
    return false;
}

Magia* magia_obter_atual(SistemaMagias* sistema) {
    if (sistema->magia_selecionada >= 0 && sistema->magia_selecionada < sistema->num_magias) {
        return &sistema->magias[sistema->magia_selecionada];
    }
    return NULL;
}
