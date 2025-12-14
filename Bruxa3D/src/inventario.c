/*
 * BRUXA 3D - Sistema de Inventário
 * Autor: Luiz Tiago Wilcke
 * 
 * Implementação do gerenciamento de items
 */

#include <stdlib.h>
#include <string.h>
#include "../include/inventario.h"
#include "../include/tipos.h"

/* Dados estáticos de items */
static const char* nomes_items[] = {
    "Pocao de Vida",
    "Pocao de Mana",
    "Pocao Superior",
    "Chave de Ouro",
    "Chave de Prata",
    "Chave de Bronze",
    "Artefato de Poder",
    "Artefato de Protecao",
    "Artefato de Velocidade",
    "Pergaminho Magico",
    "Moeda",
    "Gema"
};

static const char* descricoes_items[] = {
    "Restaura 50 de vida",
    "Restaura 50 de mana",
    "Restaura 30 vida e mana",
    "Abre portas douradas",
    "Abre portas prateadas",
    "Abre portas de bronze",
    "+25% de dano",
    "+25% de defesa",
    "+20% de velocidade",
    "Conjura uma magia poderosa",
    "Moeda de valor",
    "Gema preciosa"
};

static uint32_t cores_items[] = {
    0xFF0000,  /* Poção vida */
    0x0000FF,  /* Poção mana */
    0xFF00FF,  /* Poção super */
    0xFFD700,  /* Chave ouro */
    0xC0C0C0,  /* Chave prata */
    0xCD7F32,  /* Chave bronze */
    0xFF4400,  /* Artefato poder */
    0x00FFFF,  /* Artefato proteção */
    0xFFFF00,  /* Artefato velocidade */
    0xAA00FF,  /* Pergaminho */
    0xFFD700,  /* Moeda */
    0x00FF88   /* Gema */
};

static Raridade raridades_items[] = {
    RARIDADE_COMUM,     /* Poção vida */
    RARIDADE_COMUM,     /* Poção mana */
    RARIDADE_INCOMUM,   /* Poção super */
    RARIDADE_RARO,      /* Chave ouro */
    RARIDADE_INCOMUM,   /* Chave prata */
    RARIDADE_COMUM,     /* Chave bronze */
    RARIDADE_EPICO,     /* Artefato poder */
    RARIDADE_EPICO,     /* Artefato proteção */
    RARIDADE_RARO,      /* Artefato velocidade */
    RARIDADE_RARO,      /* Pergaminho */
    RARIDADE_COMUM,     /* Moeda */
    RARIDADE_INCOMUM    /* Gema */
};

/* Inicialização */
void inventario_inicializar(Inventario* inv) {
    memset(inv, 0, sizeof(Inventario));
    
    for (int i = 0; i < MAX_SLOTS; i++) {
        inv->slots[i].ocupado = false;
        inv->slots[i].item = NULL;
        inv->slots[i].quantidade = 0;
    }
    
    inv->chaves.ouro = false;
    inv->chaves.prata = false;
    inv->chaves.bronze = false;
    inv->chaves.total = 0;
    
    inv->bonus.bonus_dano = 0;
    inv->bonus.bonus_defesa = 0;
    inv->bonus.bonus_velocidade = 0;
    inv->bonus.bonus_mana_regen = 0;
    inv->bonus.bonus_vida_max = 0;
    
    inv->moedas = 0;
    inv->gemas = 0;
    inv->slot_selecionado = 0;
}

void inventario_limpar(Inventario* inv) {
    for (int i = 0; i < MAX_SLOTS; i++) {
        if (inv->slots[i].item) {
            free(inv->slots[i].item);
            inv->slots[i].item = NULL;
        }
        inv->slots[i].ocupado = false;
        inv->slots[i].quantidade = 0;
    }
    inv->num_slots_usados = 0;
}

/* Encontrar slot com item */
static int encontrar_slot_item(Inventario* inv, TipoItemInventario tipo) {
    for (int i = 0; i < MAX_SLOTS; i++) {
        if (inv->slots[i].ocupado && inv->slots[i].item && 
            inv->slots[i].item->tipo == tipo) {
            return i;
        }
    }
    return -1;
}

/* Encontrar slot livre */
static int encontrar_slot_livre(Inventario* inv) {
    for (int i = 0; i < MAX_SLOTS; i++) {
        if (!inv->slots[i].ocupado) {
            return i;
        }
    }
    return -1;
}

/* Criar item */
static ItemInventario* criar_item(TipoItemInventario tipo) {
    ItemInventario* item = (ItemInventario*)malloc(sizeof(ItemInventario));
    if (!item) return NULL;
    
    item->tipo = tipo;
    item->nome = nomes_items[tipo];
    item->descricao = descricoes_items[tipo];
    item->quantidade = 0;
    item->cor = cores_items[tipo];
    item->raridade = raridades_items[tipo];
    
    /* Configurar por tipo */
    switch (tipo) {
        case ITEM_POCAO_VIDA:
            item->quantidade_max = MAX_POCOES_VIDA;
            item->valor = POCAO_VIDA_CURA;
            item->stackavel = true;
            item->usavel = true;
            break;
            
        case ITEM_POCAO_MANA:
            item->quantidade_max = MAX_POCOES_MANA;
            item->valor = POCAO_MANA_RESTAURA;
            item->stackavel = true;
            item->usavel = true;
            break;
            
        case ITEM_POCAO_SUPER:
            item->quantidade_max = 5;
            item->valor = POCAO_SUPER_CURA;
            item->stackavel = true;
            item->usavel = true;
            break;
            
        case ITEM_CHAVE_OURO:
        case ITEM_CHAVE_PRATA:
        case ITEM_CHAVE_BRONZE:
            item->quantidade_max = 1;
            item->stackavel = false;
            item->usavel = false;
            break;
            
        case ITEM_ARTEFATO_PODER:
        case ITEM_ARTEFATO_PROTECAO:
        case ITEM_ARTEFATO_VELOCIDADE:
            item->quantidade_max = 1;
            item->stackavel = false;
            item->usavel = true;  /* Equipar */
            break;
            
        case ITEM_PERGAMINHO:
            item->quantidade_max = 10;
            item->stackavel = true;
            item->usavel = true;
            break;
            
        case ITEM_MOEDA:
            item->quantidade_max = 9999;
            item->stackavel = true;
            item->usavel = false;
            break;
            
        case ITEM_GEMA:
            item->quantidade_max = 99;
            item->stackavel = true;
            item->usavel = false;
            break;
    }
    
    return item;
}

/* Adicionar item */
bool inventario_adicionar(Inventario* inv, TipoItemInventario tipo, int quantidade) {
    /* Tratar moedas e gemas separadamente */
    if (tipo == ITEM_MOEDA) {
        inv->moedas += quantidade;
        return true;
    }
    if (tipo == ITEM_GEMA) {
        inv->gemas += quantidade;
        return true;
    }
    
    /* Chaves */
    if (tipo == ITEM_CHAVE_OURO || tipo == ITEM_CHAVE_PRATA || tipo == ITEM_CHAVE_BRONZE) {
        return inventario_pegar_chave(inv, tipo);
    }
    
    /* Verificar se já existe o item (stackável) */
    int slot_existente = encontrar_slot_item(inv, tipo);
    if (slot_existente >= 0) {
        SlotInventario* slot = &inv->slots[slot_existente];
        if (slot->item->stackavel) {
            int novo_total = slot->quantidade + quantidade;
            if (novo_total > slot->item->quantidade_max) {
                novo_total = slot->item->quantidade_max;
            }
            slot->quantidade = novo_total;
            return true;
        }
    }
    
    /* Criar novo slot */
    int slot_livre = encontrar_slot_livre(inv);
    if (slot_livre < 0) return false;  /* Inventário cheio */
    
    ItemInventario* novo_item = criar_item(tipo);
    if (!novo_item) return false;
    
    inv->slots[slot_livre].item = novo_item;
    inv->slots[slot_livre].quantidade = quantidade;
    inv->slots[slot_livre].ocupado = true;
    inv->num_slots_usados++;
    
    return true;
}

/* Remover item */
bool inventario_remover(Inventario* inv, TipoItemInventario tipo, int quantidade) {
    int slot = encontrar_slot_item(inv, tipo);
    if (slot < 0) return false;
    
    SlotInventario* s = &inv->slots[slot];
    if (s->quantidade < quantidade) return false;
    
    s->quantidade -= quantidade;
    if (s->quantidade <= 0) {
        free(s->item);
        s->item = NULL;
        s->ocupado = false;
        inv->num_slots_usados--;
    }
    
    return true;
}

/* Usar item */
bool inventario_usar(Inventario* inv, int slot, void* jogo_ptr) {
    Jogo* jogo = (Jogo*)jogo_ptr;
    
    if (slot < 0 || slot >= MAX_SLOTS) return false;
    if (!inv->slots[slot].ocupado) return false;
    
    ItemInventario* item = inv->slots[slot].item;
    if (!item || !item->usavel) return false;
    
    bool usado = false;
    
    switch (item->tipo) {
        case ITEM_POCAO_VIDA:
            if (jogo->jogador.vida < VIDA_MAXIMA) {
                jogo->jogador.vida += POCAO_VIDA_CURA;
                if (jogo->jogador.vida > VIDA_MAXIMA) {
                    jogo->jogador.vida = VIDA_MAXIMA;
                }
                usado = true;
            }
            break;
            
        case ITEM_POCAO_MANA:
            if (jogo->jogador.mana < MANA_MAXIMA) {
                jogo->jogador.mana += POCAO_MANA_RESTAURA;
                if (jogo->jogador.mana > MANA_MAXIMA) {
                    jogo->jogador.mana = MANA_MAXIMA;
                }
                usado = true;
            }
            break;
            
        case ITEM_POCAO_SUPER:
            if (jogo->jogador.vida < VIDA_MAXIMA || jogo->jogador.mana < MANA_MAXIMA) {
                jogo->jogador.vida += POCAO_SUPER_CURA;
                jogo->jogador.mana += POCAO_SUPER_MANA;
                if (jogo->jogador.vida > VIDA_MAXIMA) jogo->jogador.vida = VIDA_MAXIMA;
                if (jogo->jogador.mana > MANA_MAXIMA) jogo->jogador.mana = MANA_MAXIMA;
                usado = true;
            }
            break;
            
        case ITEM_ARTEFATO_PODER:
            inv->bonus.bonus_dano += ARTEFATO_PODER_BONUS;
            usado = true;
            break;
            
        case ITEM_ARTEFATO_PROTECAO:
            inv->bonus.bonus_defesa += ARTEFATO_PROTECAO_BONUS;
            usado = true;
            break;
            
        case ITEM_ARTEFATO_VELOCIDADE:
            inv->bonus.bonus_velocidade += ARTEFATO_VELOCIDADE_BONUS;
            usado = true;
            break;
            
        default:
            break;
    }
    
    if (usado) {
        inventario_remover(inv, item->tipo, 1);
    }
    
    return usado;
}

bool inventario_tem_item(Inventario* inv, TipoItemInventario tipo) {
    return encontrar_slot_item(inv, tipo) >= 0;
}

int inventario_contar(Inventario* inv, TipoItemInventario tipo) {
    if (tipo == ITEM_MOEDA) return inv->moedas;
    if (tipo == ITEM_GEMA) return inv->gemas;
    
    int slot = encontrar_slot_item(inv, tipo);
    if (slot < 0) return 0;
    return inv->slots[slot].quantidade;
}

/* Chaves */
bool inventario_pegar_chave(Inventario* inv, TipoItemInventario tipo_chave) {
    switch (tipo_chave) {
        case ITEM_CHAVE_OURO:
            if (!inv->chaves.ouro) {
                inv->chaves.ouro = true;
                inv->chaves.total++;
                return true;
            }
            break;
        case ITEM_CHAVE_PRATA:
            if (!inv->chaves.prata) {
                inv->chaves.prata = true;
                inv->chaves.total++;
                return true;
            }
            break;
        case ITEM_CHAVE_BRONZE:
            if (!inv->chaves.bronze) {
                inv->chaves.bronze = true;
                inv->chaves.total++;
                return true;
            }
            break;
        default:
            break;
    }
    return false;
}

bool inventario_usar_chave(Inventario* inv, TipoItemInventario tipo_chave) {
    switch (tipo_chave) {
        case ITEM_CHAVE_OURO:
            if (inv->chaves.ouro) {
                inv->chaves.ouro = false;
                inv->chaves.total--;
                return true;
            }
            break;
        case ITEM_CHAVE_PRATA:
            if (inv->chaves.prata) {
                inv->chaves.prata = false;
                inv->chaves.total--;
                return true;
            }
            break;
        case ITEM_CHAVE_BRONZE:
            if (inv->chaves.bronze) {
                inv->chaves.bronze = false;
                inv->chaves.total--;
                return true;
            }
            break;
        default:
            break;
    }
    return false;
}

bool inventario_tem_chave(Inventario* inv, TipoItemInventario tipo_chave) {
    switch (tipo_chave) {
        case ITEM_CHAVE_OURO: return inv->chaves.ouro;
        case ITEM_CHAVE_PRATA: return inv->chaves.prata;
        case ITEM_CHAVE_BRONZE: return inv->chaves.bronze;
        default: return false;
    }
}

/* Seleção */
void inventario_selecionar(Inventario* inv, int slot) {
    if (slot >= 0 && slot < MAX_SLOTS) {
        inv->slot_selecionado = slot;
    }
}

void inventario_selecionar_proximo(Inventario* inv) {
    inv->slot_selecionado++;
    if (inv->slot_selecionado >= MAX_SLOTS) {
        inv->slot_selecionado = 0;
    }
}

void inventario_selecionar_anterior(Inventario* inv) {
    inv->slot_selecionado--;
    if (inv->slot_selecionado < 0) {
        inv->slot_selecionado = MAX_SLOTS - 1;
    }
}

ItemInventario* inventario_obter_selecionado(Inventario* inv) {
    if (inv->slots[inv->slot_selecionado].ocupado) {
        return inv->slots[inv->slot_selecionado].item;
    }
    return NULL;
}

/* Informações */
const char* item_obter_nome(TipoItemInventario tipo) {
    if (tipo >= 0 && tipo < 12) {
        return nomes_items[tipo];
    }
    return "Desconhecido";
}

uint32_t item_obter_cor(TipoItemInventario tipo) {
    if (tipo >= 0 && tipo < 12) {
        return cores_items[tipo];
    }
    return 0xFFFFFF;
}

Raridade item_obter_raridade(TipoItemInventario tipo) {
    if (tipo >= 0 && tipo < 12) {
        return raridades_items[tipo];
    }
    return RARIDADE_COMUM;
}
