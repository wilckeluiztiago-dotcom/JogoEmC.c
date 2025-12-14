/*
 * BRUXA 3D - Motor de Raycasting
 * Autor: Luiz Tiago Wilcke
 * 
 * Algoritmo DDA (Digital Differential Analyzer) estilo Doom
 * Renderização de paredes e sprites com z-buffer
 */

#ifndef RAYCASTING_H
#define RAYCASTING_H

#include "tipos.h"
#include "matematica.h"

/* ========== Estrutura do Resultado do Raio ========== */

typedef struct {
    float distancia;
    int lado;           /* 0 = vertical, 1 = horizontal */
    float hit_x, hit_y;
    int tipo_tile;
    float offset_textura; /* Offset para portas deslizantes */
    bool acertou;
} ResultadoRaio;

/* ========== Funções do Motor ========== */

/* Lança um raio usando algoritmo DDA */
ResultadoRaio lancar_raio(Jogo* jogo, float origem_x, float origem_y, float angulo);

/* Renderiza todas as paredes */
void renderizar_paredes(Jogo* jogo, uint32_t* buffer);

/* Renderiza sprites (inimigos, projéteis) com ordenação por distância */
void renderizar_sprites(Jogo* jogo, uint32_t* buffer);

/* Renderiza a arma da bruxa (cabeça de demônio) */
void renderizar_arma(Jogo* jogo, uint32_t* buffer);

/* Aplica sombreamento baseado em distância */
uint32_t aplicar_sombra(uint32_t cor, float distancia);

/* Renderiza piso e teto com gradiente */
void renderizar_piso_teto(Jogo* jogo, uint32_t* buffer);

#endif /* RAYCASTING_H */
