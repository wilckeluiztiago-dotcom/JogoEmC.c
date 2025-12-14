#ifndef PORTAS_H
#define PORTAS_H

#include "tipos.h"

/* Inicializa o sistema de portas lendo o mapa */
void portas_inicializar(Jogo* jogo);

/* Atualiza a animação das portas */
void portas_atualizar(Jogo* jogo, float delta_time);

/* Tenta abrir uma porta na frente do jogador */
void portas_tentar_abrir(Jogo* jogo);

/* Retorna a porta na posição x,y ou NULL se não houver */
Porta* mapa_obter_porta(Mapa* mapa, int x, int y);

#endif /* PORTAS_H */
