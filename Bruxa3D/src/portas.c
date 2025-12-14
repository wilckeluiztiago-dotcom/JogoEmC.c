#include "../include/portas.h"
#include <stdlib.h>
#include <math.h>
#include <stdio.h>

#define TEMPO_ABRIR 1.0f
#define TEMPO_ABERTO 4.0f
#define DISTANCIA_INTERACAO 1.5f

void portas_inicializar(Jogo* jogo) {
    if (!jogo || !jogo->mapa_atual) return;
    
    Mapa* mapa = jogo->mapa_atual;
    mapa->portas = (Porta*)malloc(MAX_PORTAS * sizeof(Porta));
    mapa->num_portas = 0;
    
    for (int y = 0; y < MAPA_ALTURA; y++) {
        for (int x = 0; x < MAPA_LARGURA; x++) {
            if (mapa->tiles[y][x] == 6) { /* 6 = Porta */
                if (mapa->num_portas < MAX_PORTAS) {
                    Porta* p = &mapa->portas[mapa->num_portas];
                    p->x = x;
                    p->y = y;
                    p->estado = PORTA_FECHADA;
                    p->timer = 0.0f;
                    p->aberto_pct = 0.0f;
                    
                    /* Determinar orientação (vertical se paredes em x-1 ou x+1) */
                    /* Por padrão é horizontal (EW), se tiver parede em cima/baixo é vertical (NS) ? */
                    /* Vamos simplificar: Se tiles em x-1 e x+1 são paredes, é porta horizontal (move-se em Y?) - Não, porta geralmente sobe ou desliza lateralmente. */
                    /* No Doom, portas sobem. Vamos fazer portas que sobem (sliding up) visualmente ou deslizam lateralmente? */
                    /* O plano mencionou "sliding textures", geralmente slide lateral emWolf3D ou slide vertical em Doom */
                    /* Vamos assumir slide lateral como Wolf3D para simplicidade visual primeiro, ou vertical "abrir" */
                    
                    mapa->num_portas++;
                }
            }
        }
    }
    printf("Sistema de portas inicializado: %d portas encontradas\n", mapa->num_portas);
}

void portas_atualizar(Jogo* jogo, float delta_time) {
    if (!jogo || !jogo->mapa_atual) return;
    
    Mapa* mapa = jogo->mapa_atual;
    
    for (int i = 0; i < mapa->num_portas; i++) {
        Porta* p = &mapa->portas[i];
        
        switch (p->estado) {
            case PORTA_ABRINDO:
                p->aberto_pct += delta_time / TEMPO_ABRIR;
                if (p->aberto_pct >= 1.0f) {
                    p->aberto_pct = 1.0f;
                    p->estado = PORTA_ABERTA;
                    p->timer = TEMPO_ABERTO;
                }
                break;
                
            case PORTA_ABERTA:
                p->timer -= delta_time;
                if (p->timer <= 0.0f) {
                    /* Verificar se jogador está na porta antes de fechar */
                    if ((int)jogo->jogador.posicao.x == p->x && (int)jogo->jogador.posicao.y == p->y) {
                        p->timer = 1.0f; /* Espera mais um pouco */
                    } else {
                        p->estado = PORTA_FECHANDO;
                    }
                }
                break;
                
            case PORTA_FECHANDO:
                p->aberto_pct -= delta_time / TEMPO_ABRIR;
                if (p->aberto_pct <= 0.0f) {
                    p->aberto_pct = 0.0f;
                    p->estado = PORTA_FECHADA;
                }
                break;
                
            default:
                break;
        }
    }
}

Porta* mapa_obter_porta(Mapa* mapa, int x, int y) {
    if (!mapa) return NULL;
    for (int i = 0; i < mapa->num_portas; i++) {
        if (mapa->portas[i].x == x && mapa->portas[i].y == y) {
            return &mapa->portas[i];
        }
    }
    return NULL;
}

void portas_tentar_abrir(Jogo* jogo) {
    /* Lança um raio curto na frente do jogador para detectar porta */
    float dist_max = DISTANCIA_INTERACAO;
    float dir_x = cosf(jogo->jogador.angulo);
    float dir_y = sinf(jogo->jogador.angulo);
    
    /* Posição do teste */
    int map_x = (int)(jogo->jogador.posicao.x + dir_x * dist_max);
    int map_y = (int)(jogo->jogador.posicao.y + dir_y * dist_max);
    
    /* Verificar se é porta */
    if (jogo->mapa_atual->tiles[map_y][map_x] == 6) {
        Porta* p = mapa_obter_porta(jogo->mapa_atual, map_x, map_y);
        if (p) {
            if (p->estado == PORTA_FECHADA || p->estado == PORTA_FECHANDO) {
                p->estado = PORTA_ABRINDO;
                printf("Abrindo porta em %d,%d\n", map_x, map_y);
            }
        }
    }
}
