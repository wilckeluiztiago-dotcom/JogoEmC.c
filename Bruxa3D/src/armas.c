/*
 * BRUXA 3D - Implementação do Sistema de Armas
 * Autor: Luiz Tiago Wilcke
 * 
 * Sistema de armas múltiplas inspirado no Heretic
 */

#include "../include/armas.h"
#include "../include/matematica.h"
#include "../include/sprites.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

/* ========== Tabela de Informações de Armas ========== */

ArmaInfo armas_info[NUM_ARMAS] = {
    /* WP_STAFF - Cajado Mágico (gora dispara bolas de energia INFINITAS E LETAIS) */
    {
        .tipo = WP_STAFF,
        .nome = "Cajado do Infinito",
        .dano_base = 1000,  /* INSTA-KILL */
        .dano_variacao = 0,
        .uso_mana = 0,      /* Infinita */
        .taxa_disparo = 0.5f,
        .velocidade_projetil = 25.0f, /* Muito Rápido */
        .is_melee = false,
        .penetrante = true, /* Atravessa inimigos */
        .explosivo = false,
        .raio_explosao = 0.0f,
        .cor_projetil = 0x00FFFF, /* Cyan Brilhante */
        .frames_fire = 3
    },
    /* WP_WAND - Varinha Dourada (como Gold Wand do Heretic) */
    {
        .tipo = WP_WAND,
        .nome = "Varinha Dourada",
        .dano_base = 10,
        .dano_variacao = 3,
        .uso_mana = 5,
        .taxa_disparo = 0.25f,
        .velocidade_projetil = 12.0f,
        .is_melee = false,
        .penetrante = false,
        .explosivo = false,
        .raio_explosao = 0.0f,
        .cor_projetil = 0xFFD700,
        .frames_fire = 4
    },
    /* WP_CROSSBOW - Besta Etérea (como Ethereal Crossbow) */
    {
        .tipo = WP_CROSSBOW,
        .nome = "Besta Eterea",
        .dano_base = 20,
        .dano_variacao = 8,
        .uso_mana = 8,
        .taxa_disparo = 0.6f,
        .velocidade_projetil = 15.0f,
        .is_melee = false,
        .penetrante = true,  /* Atravessa inimigos */
        .explosivo = false,
        .raio_explosao = 0.0f,
        .cor_projetil = 0x00FFFF,
        .frames_fire = 5
    },
    /* WP_BLASTER - Bastão Dragão (como Dragon Claw/Blaster) */
    {
        .tipo = WP_BLASTER,
        .nome = "Bastao Dragao",
        .dano_base = 15,
        .dano_variacao = 5,
        .uso_mana = 10,
        .taxa_disparo = 0.15f,  /* Rápido */
        .velocidade_projetil = 18.0f,
        .is_melee = false,
        .penetrante = false,
        .explosivo = false,
        .raio_explosao = 0.0f,
        .cor_projetil = 0x00FF00,
        .frames_fire = 3
    },
    /* WP_PHOENIX - Cajado Fênix (como Phoenix Rod) */
    {
        .tipo = WP_PHOENIX,
        .nome = "Cajado Fenix",
        .dano_base = 50,
        .dano_variacao = 20,
        .uso_mana = 25,
        .taxa_disparo = 1.0f,
        .velocidade_projetil = 10.0f,
        .is_melee = false,
        .penetrante = false,
        .explosivo = true,   /* Explosivo! */
        .raio_explosao = 2.0f,
        .cor_projetil = 0xFF4500,
        .frames_fire = 6
    },
    /* WP_MACHINEGUN - Metralhadora */
    {
        .tipo = WP_MACHINEGUN,
        .nome = "Metralhadora",
        .dano_base = 8,
        .dano_variacao = 4,
        .uso_mana = 2,
        .taxa_disparo = 0.08f,  /* Muito rápida! */
        .velocidade_projetil = 20.0f,
        .is_melee = false,
        .penetrante = false,
        .explosivo = false,
        .raio_explosao = 0.0f,
        .cor_projetil = 0xFFFF00, /* Amarelo */
        .frames_fire = 2
    },
    /* WP_ADAGA - Adaga (Melee Rapido) */
    {
        .tipo = WP_ADAGA,
        .nome = "Adaga Sacrificial",
        .dano_base = 15,
        .dano_variacao = 10, /* Críticos */
        .uso_mana = 0,
        .taxa_disparo = 0.3f, /* Rapido */
        .velocidade_projetil = 0,
        .is_melee = true,
        .penetrante = false,
        .explosivo = false,
        .raio_explosao = 0.0f,
        .cor_projetil = 0xFFFFFF,
        .frames_fire = 3 /* Corte */
    }
};

/* ========== Inicialização ========== */

void armas_inicializar(SistemaArmas* sistema) {
    memset(sistema, 0, sizeof(SistemaArmas));
    
    sistema->arma_atual = WP_STAFF;
    sistema->arma_pendente = WP_STAFF;
    sistema->estado = WS_READY;
    sistema->timer = 0.0f;
    
    /* Desbloquear armas iniciais */
    sistema->armas_desbloqueadas[WP_STAFF] = true;
    sistema->armas_desbloqueadas[WP_WAND] = true;  /* Começa com 2 armas */
    sistema->armas_desbloqueadas[WP_CROSSBOW] = true;
    sistema->armas_desbloqueadas[WP_BLASTER] = true;
    sistema->armas_desbloqueadas[WP_PHOENIX] = true;  /* Todas desbloqueadas para teste */
    sistema->armas_desbloqueadas[WP_MACHINEGUN] = true; /* Metralhadora */
    sistema->armas_desbloqueadas[WP_ADAGA] = true; /* Começa com adaga também */
    
    sistema->frame_atual = 0;
    sistema->timer_frame = 0.0f;
    sistema->recoil = 0.0f;
    sistema->bob = 0.0f;
}

/* ========== Verificações ========== */

bool armas_pode_atirar(SistemaArmas* sistema, Jogo* jogo) {
    if (sistema->estado != WS_READY) {
        return false;
    }
    
    ArmaInfo* info = &armas_info[sistema->arma_atual];
    
    /* Verificar mana */
    if (jogo->jogador.mana < info->uso_mana) {
        return false;
    }
    
    return true;
}

/* ========== Atirar ========== */

void armas_atirar(SistemaArmas* sistema, Jogo* jogo) {
    if (!sistema || !jogo) return;
    printf("DEBUG: armas_atirar chamado. Arma: %d\n", sistema->arma_atual);
    if (!armas_pode_atirar(sistema, jogo)) {
        printf("DEBUG: Nao pode atirar (mana ou cooldown)\n");
        return;
    }
    
    ArmaInfo* info = &armas_info[sistema->arma_atual];
    
    /* Consumir mana */
    jogo->jogador.mana -= info->uso_mana;
    
    /* Iniciar animação de tiro */
    sistema->estado = WS_FIRE;
    sistema->timer = info->taxa_disparo;
    sistema->frame_atual = 0;
    sistema->recoil = 1.0f;  /* Recuo máximo */
    
    if (info->is_melee) {
        /* Ataque melee - verificar inimigos próximos */
        for (int i = 0; i < jogo->num_inimigos; i++) {
            Inimigo* ini = &jogo->inimigos[i];
            if (!ini->vivo || !ini->ativo) continue;
            
            float dx = ini->posicao.x - jogo->jogador.posicao.x;
            float dy = ini->posicao.y - jogo->jogador.posicao.y;
            float dist = sqrtf(dx * dx + dy * dy);
            
            if (dist < 1.5f) {
                /* Verificar se está na frente do jogador */
                float angulo_ini = atan2f(dy, dx);
                float diff = angulo_ini - jogo->jogador.angulo;
                while (diff > PI) diff -= 2 * PI;
                while (diff < -PI) diff += 2 * PI;
                
                if (fabsf(diff) < PI / 3) {  /* 60 graus de tolerância */
                    int dano = info->dano_base + (rand() % (info->dano_variacao + 1));
                    ini->vida -= dano;
                    
                    if (ini->vida <= 0) {
                        ini->vivo = false;
                        jogo->inimigos_mortos++;
                        jogo->pontuacao += 100;
                    }
                }
            }
        }
    } else {
        /* Criar projétil */
        if (jogo->num_projeteis < MAX_PROJETEIS) {
            Projetil* p = &jogo->projeteis[jogo->num_projeteis];
            
            /* Posição inicial (um pouco à frente do jogador) */
            p->posicao.x = jogo->jogador.posicao.x + cosf(jogo->jogador.angulo) * 0.5f;
            p->posicao.y = jogo->jogador.posicao.y + sinf(jogo->jogador.angulo) * 0.5f;
            
            p->direcao.x = cosf(jogo->jogador.angulo);
            p->direcao.y = sinf(jogo->jogador.angulo);
            p->velocidade = info->velocidade_projetil;
            p->dano = info->dano_base + (rand() % (info->dano_variacao + 1));
            p->ativo = true;
            p->do_jogador = true;
            
            /* Definir tipo de projétil baseado na arma */
            switch (sistema->arma_atual) {
                case WP_STAFF: p->tipo = 0; break; /* Energia Azul */
                case WP_CROSSBOW: p->tipo = 1; break; /* Flecha */
                case WP_PHOENIX: p->tipo = 2; break; /* Fogo */
                case WP_BLASTER: p->tipo = 3; break; /* Plasma Verde */
                case WP_WAND: p->tipo = 4; break; /* Ouro */
                default: p->tipo = 0; break;
            }
            
            jogo->num_projeteis++;
        } else {
             /* Opcional: Reciclar projétil mais antigo ou simplesmente ignorar */
             printf("DEBUG: Limite de projeteis atingido!\n");
        }
    }
    
    /* Alertar inimigos próximos */
    /* extern void P_NoiseAlert(Jogo* jogo, Vetor2D origem, float raio);
    P_NoiseAlert(jogo, jogo->jogador.posicao, 15.0f); */
}

/* ========== Troca de Arma ========== */

void armas_trocar(SistemaArmas* sistema, TipoArma nova_arma) {
    if (nova_arma >= NUM_ARMAS) return;
    if (!sistema->armas_desbloqueadas[nova_arma]) return;
    if (nova_arma == sistema->arma_atual && sistema->estado == WS_READY) return;
    
    sistema->arma_pendente = nova_arma;
    
    if (sistema->estado == WS_READY) {
        sistema->estado = WS_DOWN;
        sistema->timer = 0.3f;  /* Tempo para abaixar arma */
    }
}

/* ========== Atualização ========== */

void armas_atualizar(SistemaArmas* sistema, Jogo* jogo, float delta_time) {
    /* Atualizar balanço da arma ao andar */
    sistema->bob = sinf(jogo->jogador.distancia_percorrida * 6.0f) * 5.0f;
    
    /* Atualizar recuo */
    if (sistema->recoil > 0) {
        sistema->recoil -= delta_time * 5.0f;
        if (sistema->recoil < 0) sistema->recoil = 0;
    }
    
    /* Atualizar estado */
    if (sistema->timer > 0) {
        sistema->timer -= delta_time;
        
        /* Atualizar frame de animação */
        ArmaInfo* info = &armas_info[sistema->arma_atual];
        sistema->timer_frame += delta_time;
        if (sistema->timer_frame > 0.05f) {  /* 20 FPS para animação */
            sistema->timer_frame = 0;
            sistema->frame_atual++;
            if (sistema->frame_atual >= info->frames_fire) {
                sistema->frame_atual = 0;
            }
        }
        
        if (sistema->timer <= 0) {
            switch (sistema->estado) {
                case WS_FIRE:
                    sistema->estado = WS_READY;
                    break;
                    
                case WS_DOWN:
                    /* Trocar arma */
                    sistema->arma_atual = sistema->arma_pendente;
                    sistema->estado = WS_UP;
                    sistema->timer = 0.3f;
                    break;
                    
                case WS_UP:
                    sistema->estado = WS_READY;
                    break;
                    
                default:
                    break;
            }
        }
    }
}

/* ========== Renderização ========== */

void armas_renderizar(SistemaArmas* sistema, Jogo* jogo, uint32_t* buffer) {
    /* Esta função é chamada externamente para desenhar a arma na HUD */
    /* A implementação principal está no main.c, usando os sprites existentes */
    /* Esta função pode adicionar efeitos extras baseados no estado */
    
    ArmaInfo* info = &armas_info[sistema->arma_atual];
    (void)info;
    (void)buffer;
    (void)jogo;
    
    /* Efeitos visuais podem ser adicionados aqui */
}

/* ========== Utilitários ========== */

const char* armas_obter_nome(TipoArma tipo) {
    if (tipo >= NUM_ARMAS) return "Desconhecida";
    return armas_info[tipo].nome;
}

int armas_obter_dano(TipoArma tipo) {
    if (tipo >= NUM_ARMAS) return 0;
    return armas_info[tipo].dano_base;
}
