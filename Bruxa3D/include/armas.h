/*
 * BRUXA 3D - Sistema de Armas (baseado no Heretic)
 * Autor: Luiz Tiago Wilcke
 * 
 * Sistema de armas múltiplas inspirado no Heretic
 */

#ifndef ARMAS_H
#define ARMAS_H

#include "tipos.h"
#include <stdbool.h>

/* ========== Tipos de Arma ========== */

typedef enum {
    WP_STAFF,       /* Cajado mágico - ataque melee */
    WP_WAND,        /* Varinha dourada - projéteis rápidos */
    WP_CROSSBOW,    /* Besta etérea - projéteis penetrantes */
    WP_BLASTER,     /* Bastão dragão - rajada de energia */
    WP_PHOENIX,     /* Cajado fênix - explosivo */
    WP_MACHINEGUN,  /* Metralhadora - tiro rápido */
    WP_ADAGA,       /* Adaga - Melee rápido */
    NUM_ARMAS
} TipoArma;

/* ========== Estados da Arma (como pspdef_t do Heretic) ========== */

typedef enum {
    WS_READY,       /* Pronta para atirar */
    WS_UP,          /* Subindo (troca de arma) */
    WS_DOWN,        /* Descendo (troca de arma) */
    WS_FIRE,        /* Atirando */
    WS_FLASH        /* Efeito de flash */
} EstadoArma;

/* ========== Informações da Arma ========== */

typedef struct {
    TipoArma tipo;
    const char* nome;
    
    /* Atributos */
    int dano_base;          /* Dano por tiro */
    int dano_variacao;      /* Variação do dano (random) */
    int uso_mana;           /* Mana consumida por tiro */
    float taxa_disparo;     /* Segundos entre tiros */
    float velocidade_projetil;  /* Para armas de projétil */
    
    /* Comportamento */
    bool is_melee;          /* true = melee, false = projétil */
    bool penetrante;        /* Atravessa inimigos */
    bool explosivo;         /* Causa dano em área */
    float raio_explosao;    /* Raio do dano de área */
    
    /* Visual */
    uint32_t cor_projetil;  /* Cor do projétil */
    int frames_fire;        /* Número de frames de animação de tiro */
} ArmaInfo;

/* Tabela de informações de armas */
extern ArmaInfo armas_info[NUM_ARMAS];

/* ========== Estado do Sistema de Armas do Jogador ========== */

typedef struct {
    TipoArma arma_atual;
    TipoArma arma_pendente;     /* Para troca de arma */
    EstadoArma estado;
    float timer;                /* Timer do estado atual */
    bool armas_desbloqueadas[NUM_ARMAS];
    
    /* Animação */
    int frame_atual;
    float timer_frame;
    float recoil;               /* Recuo visual */
    float bob;                  /* Balanço ao andar */
} SistemaArmas;

/* ========== Funções de Armas ========== */

/* Inicialização */
void armas_inicializar(SistemaArmas* sistema);

/* Atualização */
void armas_atualizar(SistemaArmas* sistema, Jogo* jogo, float delta_time);

/* Controle */
void armas_trocar(SistemaArmas* sistema, TipoArma nova_arma);
void armas_atirar(SistemaArmas* sistema, Jogo* jogo);
bool armas_pode_atirar(SistemaArmas* sistema, Jogo* jogo);

/* Renderização */
void armas_renderizar(SistemaArmas* sistema, Jogo* jogo, uint32_t* buffer);

/* Utilidades */
const char* armas_obter_nome(TipoArma tipo);
int armas_obter_dano(TipoArma tipo);

#endif /* ARMAS_H */
