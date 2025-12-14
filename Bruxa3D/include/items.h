/*
 * BRUXA 3D - Sistema de Items e Pickups (baseado no Heretic)
 * Autor: Luiz Tiago Wilcke
 */

#ifndef ITEMS_H
#define ITEMS_H

#include "tipos.h"
#include "armas.h"
#include <stdbool.h>

/* ========== Tipos de Item ========== */

typedef enum {
    ITEM_VIDA_PEQUENA,      /* Crystal Vial (+10 vida) */
    ITEM_VIDA_GRANDE,       /* Quartz Flask (+25 vida) */
    ITEM_MANA_PEQUENA,      /* Wand Crystal (+10 mana) */
    ITEM_MANA_GRANDE,       /* Greater Runes (+50 mana) */
    ITEM_MUNICAO_WAND,      /* Gold Wand Ammo */
    ITEM_MUNICAO_CROSSBOW,  /* Crossbow Ammo */
    ITEM_MUNICAO_BLASTER,   /* Blaster Ammo */
    ITEM_MUNICAO_PHOENIX,   /* Phoenix Rod Ammo */
    ITEM_ARMA_CROSSBOW,     /* Ethereal Crossbow Pickup */
    ITEM_ARMA_BLASTER,      /* Dragon Claw Pickup */
    ITEM_ARMA_PHOENIX,      /* Phoenix Rod Pickup */
    ITEM_ESCUDO_PRATA,      /* Silver Shield (+50 armor) */
    ITEM_ESCUDO_ENCHANT,    /* Enchanted Shield (+100 armor) */
    ITEM_MAPA,              /* Map Scroll */
    ITEM_POCAO_CURA,        /* Potion (+50 Health) */
    NUM_TIPOS_ITEMS
} TipoItem;

/* ========== Informações do Item ========== */

typedef struct {
    TipoItem tipo;
    const char* nome;
    uint32_t cor_base;      /* Cor para sprite procedural */
    int valor;              /* Quantidade restaurada/adicionada */
    const char* mensagem;   /* Mensagem ao pegar */
} ItemInfo;

/* Tabela de informações */
extern ItemInfo items_info[NUM_TIPOS_ITEMS];

/* ========== Estrutura de Item na Cena ========== */

typedef struct {
    Vetor2D posicao;
    TipoItem tipo;
    bool ativo;
    float flutuacao;        /* Offset Y para animação de flutuar */
    float timer_anim;
} Item;

#define MAX_ITEMS 100

/* ========== Sistema de Items ========== */

typedef struct {
    Item lista[MAX_ITEMS];
    int num_items;
} SistemaItems;

/* ========== Funções ========== */

/* Inicialização */
void items_inicializar(SistemaItems* sistema);

/* Gerar items no mapa */
void items_gerar_mapa(SistemaItems* sistema, Mapa* mapa);

/* Spawnar item específico */
void items_spawnar(SistemaItems* sistema, TipoItem tipo, float x, float y);

/* Atualizar e verificar colisão */
void items_atualizar(SistemaItems* sistema, Jogo* jogo, SistemaArmas* sistema_armas, float delta_time);

/* Renderizar items */
void items_renderizar(SistemaItems* sistema, Jogo* jogo, uint32_t* buffer);

/* Efeito do pickup */
void items_aplicar_efeito(TipoItem tipo, Jogo* jogo, SistemaArmas* sistema_armas);

#endif /* ITEMS_H */
