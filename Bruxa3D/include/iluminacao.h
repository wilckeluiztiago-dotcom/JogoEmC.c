/*
 * BRUXA 3D - Sistema de Iluminação Dinâmica
 * Autor: Luiz Tiago Wilcke
 * 
 * Sistema de luzes pontuais para atmosfera
 */

#ifndef ILUMINACAO_H
#define ILUMINACAO_H

#include <stdint.h>
#include <stdbool.h>
#include "tipos.h"

/* Tipos de luz */
typedef enum {
    LUZ_TOCHA,
    LUZ_MAGIA,
    LUZ_PROJETIL,
    LUZ_EXPLOSAO,
    LUZ_AMBIENTE
} TipoLuz;

/* Estrutura de luz pontual */
typedef struct {
    Vetor2D posicao;
    uint32_t cor;
    float intensidade;      /* 0-1 */
    float raio;             /* Alcance da luz */
    float flicker;          /* Oscilação (para tochas) */
    float flicker_timer;
    TipoLuz tipo;
    bool ativa;
    float duracao;          /* -1 = permanente */
    float tempo_ativo;
} LuzPontual;

/* Constantes */
#define MAX_LUZES 128
#define LUZ_AMBIENTE_BASE 0.2f  /* Iluminação mínima */

/* Sistema de iluminação */
typedef struct {
    LuzPontual luzes[MAX_LUZES];
    int num_luzes_ativas;
    float ambiente;         /* Luz ambiente global */
    uint32_t cor_ambiente;  /* Cor da luz ambiente */
} SistemaIluminacao;

/* Funções do sistema */
void iluminacao_inicializar(SistemaIluminacao* sistema);
void iluminacao_atualizar(SistemaIluminacao* sistema, float delta_time);

/* Gerenciamento de luzes */
int iluminacao_criar_luz(SistemaIluminacao* sistema, Vetor2D posicao, 
                         TipoLuz tipo, uint32_t cor, float intensidade, float raio);
void iluminacao_destruir_luz(SistemaIluminacao* sistema, int id);
void iluminacao_mover_luz(SistemaIluminacao* sistema, int id, Vetor2D posicao);

/* Cálculo de iluminação */
float iluminacao_calcular_ponto(SistemaIluminacao* sistema, Vetor2D posicao);
uint32_t iluminacao_aplicar_cor(SistemaIluminacao* sistema, uint32_t cor_base, Vetor2D posicao);

/* Luzes especiais */
int iluminacao_criar_tocha(SistemaIluminacao* sistema, Vetor2D posicao);
int iluminacao_criar_projetil(SistemaIluminacao* sistema, Vetor2D posicao, uint32_t cor);
void iluminacao_flash_explosao(SistemaIluminacao* sistema, Vetor2D posicao);

/* Cores predefinidas para luzes */
#define LUZ_COR_TOCHA       0xFF6633
#define LUZ_COR_MAGIA       0x8800FF
#define LUZ_COR_FOGO        0xFF3300
#define LUZ_COR_GELO        0x00CCFF
#define LUZ_COR_CURA        0x00FF00
#define LUZ_COR_EXPLOSAO    0xFFCC00

#endif /* ILUMINACAO_H */
