/*
 * BRUXA 3D - Sistema de Inventário
 * Autor: Luiz Tiago Wilcke
 * 
 * Gerenciamento de items, chaves e artefatos
 */

#ifndef INVENTARIO_H
#define INVENTARIO_H

#include <stdbool.h>
#include <stdint.h>

/* Tipos de item */
typedef enum {
    ITEM_POCAO_VIDA,
    ITEM_POCAO_MANA,
    ITEM_POCAO_SUPER,     /* Vida + Mana */
    ITEM_CHAVE_OURO,
    ITEM_CHAVE_PRATA,
    ITEM_CHAVE_BRONZE,
    ITEM_ARTEFATO_PODER,  /* +Dano */
    ITEM_ARTEFATO_PROTECAO, /* +Defesa */
    ITEM_ARTEFATO_VELOCIDADE,
    ITEM_PERGAMINHO,      /* Magia única */
    ITEM_MOEDA,
    ITEM_GEMA
} TipoItemInventario;

/* Raridade */
typedef enum {
    RARIDADE_COMUM,
    RARIDADE_INCOMUM,
    RARIDADE_RARO,
    RARIDADE_EPICO,
    RARIDADE_LENDARIO
} Raridade;

/* Item no inventário */
typedef struct {
    TipoItemInventario tipo;
    const char* nome;
    const char* descricao;
    int quantidade;
    int quantidade_max;
    int valor;            /* Efeito ou preço */
    Raridade raridade;
    uint32_t cor;
    bool stackavel;
    bool usavel;
} ItemInventario;

/* Slot de inventário */
typedef struct {
    ItemInventario* item;
    int quantidade;
    bool ocupado;
} SlotInventario;

/* Chaves coletadas */
typedef struct {
    bool ouro;
    bool prata;
    bool bronze;
    int total;
} Chaves;

/* Estatísticas modificadas por artefatos */
typedef struct {
    float bonus_dano;
    float bonus_defesa;
    float bonus_velocidade;
    float bonus_mana_regen;
    float bonus_vida_max;
} BonusStats;

/* Constantes */
#define MAX_SLOTS 20
#define MAX_POCOES_VIDA 10
#define MAX_POCOES_MANA 10

/* Sistema de inventário */
typedef struct {
    SlotInventario slots[MAX_SLOTS];
    int num_slots_usados;
    Chaves chaves;
    BonusStats bonus;
    int moedas;
    int gemas;
    int slot_selecionado;
} Inventario;

/* Funções do sistema */
void inventario_inicializar(Inventario* inv);
void inventario_limpar(Inventario* inv);

/* Gerenciamento de items */
bool inventario_adicionar(Inventario* inv, TipoItemInventario tipo, int quantidade);
bool inventario_remover(Inventario* inv, TipoItemInventario tipo, int quantidade);
bool inventario_usar(Inventario* inv, int slot, void* jogo);
bool inventario_tem_item(Inventario* inv, TipoItemInventario tipo);
int inventario_contar(Inventario* inv, TipoItemInventario tipo);

/* Chaves */
bool inventario_pegar_chave(Inventario* inv, TipoItemInventario tipo_chave);
bool inventario_usar_chave(Inventario* inv, TipoItemInventario tipo_chave);
bool inventario_tem_chave(Inventario* inv, TipoItemInventario tipo_chave);

/* Artefatos */
void inventario_equipar_artefato(Inventario* inv, TipoItemInventario tipo);
void inventario_recalcular_bonus(Inventario* inv);

/* UI */
void inventario_selecionar(Inventario* inv, int slot);
void inventario_selecionar_proximo(Inventario* inv);
void inventario_selecionar_anterior(Inventario* inv);
ItemInventario* inventario_obter_selecionado(Inventario* inv);

/* Informações */
const char* item_obter_nome(TipoItemInventario tipo);
uint32_t item_obter_cor(TipoItemInventario tipo);
Raridade item_obter_raridade(TipoItemInventario tipo);

/* Efeitos de poções */
#define POCAO_VIDA_CURA         50
#define POCAO_MANA_RESTAURA     50
#define POCAO_SUPER_CURA        30
#define POCAO_SUPER_MANA        30

/* Bônus de artefatos */
#define ARTEFATO_PODER_BONUS    0.25f   /* +25% dano */
#define ARTEFATO_PROTECAO_BONUS 0.25f   /* +25% defesa */
#define ARTEFATO_VELOCIDADE_BONUS 0.2f  /* +20% velocidade */

/* Cores por raridade */
#define COR_COMUM       0xAAAAAA
#define COR_INCOMUM     0x00FF00
#define COR_RARO        0x0066FF
#define COR_EPICO       0xAA00FF
#define COR_LENDARIO    0xFFAA00

#endif /* INVENTARIO_H */
