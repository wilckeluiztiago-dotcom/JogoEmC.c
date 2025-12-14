#include "../include/switches.h"
#include "../include/portas.h"
#include <stdlib.h>
#include <math.h>
#include <stdio.h>

#define DISTANCIA_INTERACAO 1.5f

void switches_inicializar(Jogo* jogo) {
    if (!jogo || !jogo->mapa_atual) return;
    
    Mapa* mapa = jogo->mapa_atual;
    mapa->switches = (Switch*)malloc(MAX_SWITCHES * sizeof(Switch));
    mapa->num_switches = 0;
    
    for (int y = 0; y < MAPA_ALTURA; y++) {
        for (int x = 0; x < MAPA_LARGURA; x++) {
            if (mapa->tiles[y][x] == 7) { /* 7 = Switch */
                if (mapa->num_switches < MAX_SWITCHES) {
                    Switch* s = &mapa->switches[mapa->num_switches];
                    s->x = x;
                    s->y = y;
                    s->estado = SWITCH_OFF;
                    s->target_tag = 1; /* Default tag 1 for testing */
                    s->timer_anim = 0.0f;
                    
                    mapa->num_switches++;
                }
            }
        }
    }
    printf("Sistema de switches inicializado: %d switches encontrados\n", mapa->num_switches);
}

Switch* mapa_obter_switch(Mapa* mapa, int x, int y) {
    if (!mapa) return NULL;
    for (int i = 0; i < mapa->num_switches; i++) {
        if (mapa->switches[i].x == x && mapa->switches[i].y == y) {
            return &mapa->switches[i];
        }
    }
    return NULL;
}

void switches_ativar(Jogo* jogo, Switch* s) {
    if (!s) return;
    
    s->estado = (s->estado == SWITCH_OFF) ? SWITCH_ON : SWITCH_OFF;
    printf("Switch %d,%d ativado! Novo estado: %d\n", s->x, s->y, s->estado);
    
    /* Ação: Abrir portas com a mesma tag */
    /* Como não temos tags no mapa ainda, vamos abrir TODAS as portas trancadas */
    /* Ou, apenas para teste, abrir uma porta próxima? */
    /* Vamos fazer assim: Se tag > 0, procura portas com essa tag. */
    /* Por enquanto, como teste, vamos abrir TODAS as portas que estão FECHADAS. */
    
    for (int i = 0; i < jogo->mapa_atual->num_portas; i++) {
        Porta* p = &jogo->mapa_atual->portas[i];
        if (p->estado == PORTA_FECHADA) {
             p->estado = PORTA_ABRINDO;
             printf("Porta %d,%d aberta remotamente!\n", p->x, p->y);
        }
    }
}

bool switches_tentar_interagir(Jogo* jogo) {
    float dist_max = DISTANCIA_INTERACAO;
    float dir_x = cosf(jogo->jogador.angulo);
    float dir_y = sinf(jogo->jogador.angulo);
    
    int map_x = (int)(jogo->jogador.posicao.x + dir_x * dist_max);
    int map_y = (int)(jogo->jogador.posicao.y + dir_y * dist_max);
    
    if (jogo->mapa_atual->tiles[map_y][map_x] == 7) {
        Switch* s = mapa_obter_switch(jogo->mapa_atual, map_x, map_y);
        if (s) {
            switches_ativar(jogo, s);
            return true;
        }
    }
    return false;
}

void switches_atualizar(Jogo* jogo, float delta_time) {
    /* Animações se necessário */
    (void)jogo; (void)delta_time;
}
