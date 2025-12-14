#ifndef SWITCHES_H
#define SWITCHES_H

#include "tipos.h"

/* Inicializa o sistema de switches */
void switches_inicializar(Jogo* jogo);

/* Tenta interagir com um switch na frente do jogador */
bool switches_tentar_interagir(Jogo* jogo);

/* Retorna o switch na posição x,y ou NULL */
Switch* mapa_obter_switch(Mapa* mapa, int x, int y);

/* Atualiza switches (animações) */
void switches_atualizar(Jogo* jogo, float delta_time);

#endif /* SWITCHES_H */
