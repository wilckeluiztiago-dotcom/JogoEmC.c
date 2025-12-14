/*
 * BRUXA 3D - Inimigos Avançados
 * Autor: Luiz Tiago Wilcke
 * 
 * Novos tipos de inimigos com comportamentos especiais
 */

#ifndef INIMIGOS_AVANCADOS_H
#define INIMIGOS_AVANCADOS_H

#include <stdbool.h>
#include "tipos.h"

/* 
 * Tipos de inimigos avançados definidos em tipos.h:
 * INIMIGO_MAGO, INIMIGO_GOLEM, INIMIGO_FANTASMA, INIMIGO_CHEFE
 */

/* Estados especiais para inimigos avançados */
typedef enum {
    ESPEC_NENHUM,
    ESPEC_TELEPORTANDO,     /* Mago teleportando */
    ESPEC_ATRAVESSANDO,     /* Fantasma atravessando parede */
    ESPEC_INVISIVEL,        /* Fantasma invisível */
    ESPEC_ENRAIVECIDO,      /* Golem em fúria */
    ESPEC_INVOCANDO         /* Boss invocando */
} EstadoEspecial;

/* Dados extras para inimigos avançados */
typedef struct {
    EstadoEspecial estado_especial;
    float timer_especial;
    float cooldown_habilidade;
    float alpha;            /* Para invisibilidade */
    int fase;               /* Para boss */
    int invocacoes;         /* Contagem de minions invocados */
    Vetor2D destino_teleporte;
    bool preparando_ataque;
    float tempo_preparacao;
} DadosInimigoAvancado;

/* Constantes de inimigos */
#define MAGO_VIDA           80
#define MAGO_DANO           25
#define MAGO_COOLDOWN       3.0f
#define MAGO_DISTANCIA_ATAQUE 10.0f

#define GOLEM_VIDA          250
#define GOLEM_DANO          40
#define GOLEM_VELOCIDADE    0.5f
#define GOLEM_RESISTENCIA   0.5f  /* 50% de redução de dano */

#define FANTASMA_VIDA       60
#define FANTASMA_DANO       15
#define FANTASMA_INVIS_TEMPO 3.0f
#define FANTASMA_VELOCIDADE 2.5f

#define CHEFE_VIDA          500
#define CHEFE_DANO          50
#define CHEFE_INVOCACOES    3

/* Funções de inicialização */
void inimigo_avancado_inicializar(Inimigo* inimigo, TipoInimigo tipo, Vetor2D posicao);
DadosInimigoAvancado* inimigo_avancado_dados(Inimigo* inimigo);

/* Funções de atualização por tipo */
void mago_atualizar(Inimigo* inimigo, Jogo* jogo, float delta_time);
void golem_atualizar(Inimigo* inimigo, Jogo* jogo, float delta_time);
void fantasma_atualizar(Inimigo* inimigo, Jogo* jogo, float delta_time);
void chefe_atualizar(Inimigo* inimigo, Jogo* jogo, float delta_time);

/* Ataques especiais */
void mago_lancar_magia(Inimigo* inimigo, Jogo* jogo);
void mago_teleportar(Inimigo* inimigo, Jogo* jogo);
void golem_esmagar(Inimigo* inimigo, Jogo* jogo);
void fantasma_drenar(Inimigo* inimigo, Jogo* jogo);
void chefe_invocar_minions(Inimigo* inimigo, Jogo* jogo);
void chefe_ataque_devastador(Inimigo* inimigo, Jogo* jogo);

/* Verificações especiais */
bool fantasma_pode_atravessar(Inimigo* inimigo, Mapa* mapa, float x, float y);
bool inimigo_e_avancado(TipoInimigo tipo);

#endif /* INIMIGOS_AVANCADOS_H */
