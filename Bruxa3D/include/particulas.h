/*
 * BRUXA 3D - Sistema de Partículas
 * Autor: Luiz Tiago Wilcke
 * 
 * Sistema de efeitos visuais com partículas
 */

#ifndef PARTICULAS_H
#define PARTICULAS_H

#include <stdint.h>
#include <stdbool.h>
#include "tipos.h"

/* Tipos de partículas */
typedef enum {
    PART_FOGO,
    PART_FUMACA,
    PART_SANGUE,
    PART_MAGIA,
    PART_FAISCAS,
    PART_GELO,
    PART_EXPLOSAO,
    PART_CURA,
    PART_POEIRA
} TipoParticula;

/* Estrutura de uma partícula individual */
typedef struct {
    Vetor2D posicao;
    Vetor2D velocidade;
    float vida;             /* Tempo restante de vida */
    float vida_maxima;      /* Tempo total de vida */
    float tamanho;          /* Tamanho atual */
    float tamanho_inicial;
    uint32_t cor;           /* Cor atual */
    uint32_t cor_inicial;
    uint32_t cor_final;
    TipoParticula tipo;
    bool ativa;
    float alpha;            /* Transparência 0-1 */
    float gravidade;        /* Afetada por gravidade */
    float rotacao;          /* Rotação visual */
    float vel_rotacao;
} Particula;

/* Emissor de partículas */
typedef struct {
    Vetor2D posicao;
    TipoParticula tipo;
    float taxa_emissao;     /* Partículas por segundo */
    float timer_emissao;
    float angulo_min;       /* Direção de emissão */
    float angulo_max;
    float velocidade_min;
    float velocidade_max;
    float vida_min;
    float vida_max;
    float tamanho_min;
    float tamanho_max;
    int particulas_por_emissao;
    bool ativo;
    bool loop;              /* Emissão contínua */
    float duracao;          /* Duração do emissor (-1 = infinito) */
    float tempo_ativo;
} EmissorParticulas;

/* Constantes */
#define MAX_PARTICULAS 2000
#define MAX_EMISSORES 64

/* Sistema global de partículas */
typedef struct {
    Particula particulas[MAX_PARTICULAS];
    EmissorParticulas emissores[MAX_EMISSORES];
    int num_particulas_ativas;
    int num_emissores_ativos;
    float* zbuffer;         /* Referência para depth testing */
} SistemaParticulas;

/* Funções do sistema */
void particulas_inicializar(SistemaParticulas* sistema);
void particulas_atualizar(SistemaParticulas* sistema, float delta_time);
void particulas_renderizar(SistemaParticulas* sistema, uint32_t* buffer, 
                           int largura, int altura, Jogador* jogador);

/* Emissão de partículas */
int particulas_criar_emissor(SistemaParticulas* sistema, Vetor2D posicao, 
                             TipoParticula tipo);
void particulas_destruir_emissor(SistemaParticulas* sistema, int id);
void particulas_emitir_explosao(SistemaParticulas* sistema, Vetor2D posicao, 
                                TipoParticula tipo, int quantidade);

/* Efeitos pré-definidos */
void efeito_explosao_fogo(SistemaParticulas* sistema, Vetor2D posicao);
void efeito_sangue(SistemaParticulas* sistema, Vetor2D posicao, Vetor2D direcao);
void efeito_magia(SistemaParticulas* sistema, Vetor2D posicao, uint32_t cor);
void efeito_cura(SistemaParticulas* sistema, Vetor2D posicao);
void efeito_gelo(SistemaParticulas* sistema, Vetor2D posicao);
void efeito_impacto(SistemaParticulas* sistema, Vetor2D posicao, TipoParticula tipo);
void efeito_tocha(SistemaParticulas* sistema, Vetor2D posicao);

/* Cores predefinidas para partículas */
#define COR_FOGO_1      0xFF6600
#define COR_FOGO_2      0xFF3300
#define COR_FOGO_3      0xFFCC00
#define COR_FUMACA_1    0x333333
#define COR_FUMACA_2    0x666666
#define COR_SANGUE_1    0xAA0000
#define COR_SANGUE_2    0x660000
#define COR_MAGIA_1     0x8800FF
#define COR_MAGIA_2     0xFF00FF
#define COR_GELO_1      0x00CCFF
#define COR_GELO_2      0xAAEEFF
#define COR_CURA_1      0x00FF00
#define COR_CURA_2      0xAAFFAA
#define COR_FAISCAS     0xFFFF00

#endif /* PARTICULAS_H */
