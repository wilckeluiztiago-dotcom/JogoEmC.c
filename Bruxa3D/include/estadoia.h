/*
 * BRUXA 3D - Sistema de IA baseado no Heretic
 * Autor: Luiz Tiago Wilcke
 * 
 * Adaptação dos algoritmos de P_ENEMY.C do código original do Heretic
 */

#ifndef ESTADOIA_H
#define ESTADOIA_H

#include "tipos.h"
#include <stdbool.h>

/* ========== Direções de Movimento (como no Heretic) ========== */

typedef enum {
    DI_EAST = 0,
    DI_NORTHEAST,
    DI_NORTH,
    DI_NORTHWEST,
    DI_WEST,
    DI_SOUTHWEST,
    DI_SOUTH,
    DI_SOUTHEAST,
    DI_NODIR,
    NUMDIRS
} dirtype_t;

/* Tabela de direções opostas */
extern dirtype_t direcao_oposta[9];

/* Direções diagonais */
extern dirtype_t diagonais[4];

/* Velocidades normalizadas por direção */
extern float velocidade_x[8];
extern float velocidade_y[8];

/* ========== Flags de Comportamento (baseado em MF_* do Heretic) ========== */

#define MF_SOLID        0x00000001  /* Colide com outras entidades */
#define MF_SHOOTABLE    0x00000002  /* Pode receber dano */
#define MF_AMBUSH       0x00000004  /* Só ataca se puder ver o jogador */
#define MF_JUSTHIT      0x00000008  /* Foi atingido, reage imediatamente */
#define MF_JUSTATTACKED 0x00000010  /* Acabou de atacar */
#define MF_FLOAT        0x00000020  /* Pode flutuar/voar */
#define MF_MISSILE      0x00000040  /* É um projétil */
#define MF_INFLOAT      0x00000080  /* Subindo/descendo para altura do alvo */
#define MF_COUNTKILL    0x00000100  /* Conta para o total de kills */
#define MF_BOSS         0x00000200  /* É um boss (som em volume máximo) */

/* ========== Estados de IA ========== */

typedef enum {
    IA_SPAWN,       /* Recém spawnado */
    IA_IDLE,        /* Parado, esperando */
    IA_LOOK,        /* Procurando jogador */
    IA_CHASE,       /* Perseguindo */
    IA_MELEE,       /* Atacando corpo-a-corpo */
    IA_MISSILE,     /* Atacando à distância */
    IA_PAIN,        /* Recebeu dano */
    IA_DIE,         /* Morrendo */
    IA_DEAD         /* Morto */
} EstadoIA;

/* ========== Estrutura de Informação de Monstro (mobjinfo) ========== */

typedef struct {
    int vida;               /* Pontos de vida */
    int velocidade;         /* Velocidade de movimento (unidades/frame) */
    int dano_melee;         /* Dano do ataque corpo-a-corpo */
    int dano_missile;       /* Dano do projétil */
    float distancia_alerta; /* Distância para detectar jogador */
    float distancia_melee;  /* Distância para ataque melee */
    int reactiontime;       /* Frames antes de poder atacar */
    int painchance;         /* Chance de entrar no estado pain (0-255) */
    uint32_t cor_base;      /* Cor base para sprite procedural */
    int flags;              /* Flags de comportamento */
    const char* nome;       /* Nome do inimigo */
} MobjInfo;

/* Tabela de informações de todos os tipos de inimigo */
extern MobjInfo mobjinfo[NUM_TIPOS_INIMIGOS];

/* ========== Funções de IA ========== */

/* Inicialização */
void IA_Inicializar(Jogo* jogo);

/* Funções principais de comportamento (A_* do Heretic) */
void A_Look(Inimigo* actor, Jogo* jogo);      /* Procura jogador */
void A_Chase(Inimigo* actor, Jogo* jogo);     /* Persegue jogador */
void A_FaceTarget(Inimigo* actor, Jogo* jogo); /* Vira para o alvo */
void A_Pain(Inimigo* actor, Jogo* jogo);      /* Reação a dano */

/* Funções de ataque */
void A_MeleeAttack(Inimigo* actor, Jogo* jogo);   /* Ataque melee */
void A_MissileAttack(Inimigo* actor, Jogo* jogo); /* Ataque à distância */

/* Funções auxiliares de IA (P_* do Heretic) */
bool P_LookForPlayers(Inimigo* actor, Jogo* jogo, bool allaround);
bool P_CheckMeleeRange(Inimigo* actor, Jogo* jogo);
bool P_CheckMissileRange(Inimigo* actor, Jogo* jogo);
bool P_CheckSight(Inimigo* actor, Vetor2D target, Jogo* jogo);
bool P_Move(Inimigo* actor, Jogo* jogo);
bool P_TryWalk(Inimigo* actor, Jogo* jogo);
void P_NewChaseDir(Inimigo* actor, Jogo* jogo);

/* Sistema de alerta sonoro */
void P_NoiseAlert(Jogo* jogo, Vetor2D origem, float raio);

/* Atualização principal da IA */
void IA_Atualizar(Inimigo* inimigo, Jogo* jogo, float delta_time);

/* Utilitários */
float IA_AnguloParaAlvo(Inimigo* actor, Vetor2D alvo);
float IA_DistanciaParaAlvo(Inimigo* actor, Vetor2D alvo);
int IA_Random(void);  /* Gerador pseudo-aleatório como P_Random do Heretic */

#endif /* ESTADOIA_H */
