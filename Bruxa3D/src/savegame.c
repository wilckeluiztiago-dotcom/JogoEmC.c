/*
 * BRUXA 3D - Sistema de Save/Load
 * Autor: Luiz Tiago Wilcke
 * 
 * Implementação de persistência
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include "../include/savegame.h"
#include "../include/tipos.h"
#include "../include/inventario.h"

/* Caminhos */
static char caminho_buffer[256];

const char* savegame_caminho_slot(int slot) {
    snprintf(caminho_buffer, sizeof(caminho_buffer), "%s/save%d.dat", SAVE_DIR, slot);
    return caminho_buffer;
}

const char* savegame_caminho_autosave(void) {
    snprintf(caminho_buffer, sizeof(caminho_buffer), "%s/autosave.dat", SAVE_DIR);
    return caminho_buffer;
}

/* Calcular checksum simples */
static uint32_t calcular_checksum(SaveGame* save) {
    uint32_t sum = 0;
    uint8_t* data = (uint8_t*)&save->jogador;
    size_t size = sizeof(SaveJogador) + sizeof(SaveInventario) + sizeof(SaveProgresso);
    
    for (size_t i = 0; i < size; i++) {
        sum = sum * 31 + data[i];
    }
    
    return sum;
}

/* Inicialização */
void savegame_inicializar(SistemaSave* sistema) {
    memset(sistema, 0, sizeof(SistemaSave));
    
    /* Criar diretório de saves se não existir */
    mkdir(SAVE_DIR, 0755);
    
    savegame_atualizar_slots(sistema);
}

void savegame_atualizar(SistemaSave* sistema, float delta_time) {
    if (sistema->timer_mensagem > 0) {
        sistema->timer_mensagem -= delta_time;
        if (sistema->timer_mensagem <= 0) {
            sistema->mensagem[0] = '\0';
        }
    }
}

/* Salvar jogo */
bool savegame_salvar(SistemaSave* sistema, int slot, void* jogo_ptr, void* inv_ptr) {
    if (slot < 0 || slot >= MAX_SLOTS_SAVE) return false;
    
    Jogo* jogo = (Jogo*)jogo_ptr;
    Inventario* inv = (Inventario*)inv_ptr;
    
    SaveGame save;
    memset(&save, 0, sizeof(SaveGame));
    
    /* Header */
    save.header.magic = SAVE_MAGIC;
    save.header.versao = SAVE_VERSION;
    save.header.timestamp = time(NULL);
    snprintf(save.header.nome_slot, sizeof(save.header.nome_slot), "Slot %d", slot + 1);
    
    /* Jogador */
    save.jogador.posicao_x = jogo->jogador.posicao.x;
    save.jogador.posicao_y = jogo->jogador.posicao.y;
    save.jogador.angulo = jogo->jogador.angulo;
    save.jogador.vida = jogo->jogador.vida;
    save.jogador.mana = jogo->jogador.mana;
    save.jogador.pontuacao = jogo->pontuacao;
    
    /* Inventário */
    if (inv) {
        save.inventario.pocoes_vida = inventario_contar(inv, ITEM_POCAO_VIDA);
        save.inventario.pocoes_mana = inventario_contar(inv, ITEM_POCAO_MANA);
        save.inventario.chave_ouro = inv->chaves.ouro;
        save.inventario.chave_prata = inv->chaves.prata;
        save.inventario.chave_bronze = inv->chaves.bronze;
        save.inventario.moedas = inv->moedas;
        save.inventario.gemas = inv->gemas;
        save.inventario.bonus_dano = inv->bonus.bonus_dano;
        save.inventario.bonus_defesa = inv->bonus.bonus_defesa;
        save.inventario.bonus_velocidade = inv->bonus.bonus_velocidade;
    }
    
    /* Progresso */
    save.progresso.nivel_atual = 1;  /* TODO: integrar com sistema de níveis */
    save.progresso.inimigos_mortos = jogo->inimigos_mortos;
    save.progresso.tempo_jogo = jogo->tempo_total;
    
    /* Checksum */
    save.header.checksum = calcular_checksum(&save);
    
    /* Escrever arquivo */
    FILE* f = fopen(savegame_caminho_slot(slot), "wb");
    if (!f) {
        snprintf(sistema->mensagem, sizeof(sistema->mensagem), "Erro ao salvar!");
        sistema->timer_mensagem = 3.0f;
        return false;
    }
    
    fwrite(&save, sizeof(SaveGame), 1, f);
    fclose(f);
    
    snprintf(sistema->mensagem, sizeof(sistema->mensagem), "Jogo salvo no Slot %d", slot + 1);
    sistema->timer_mensagem = 2.0f;
    
    savegame_atualizar_slots(sistema);
    return true;
}

/* Carregar jogo */
bool savegame_carregar(SistemaSave* sistema, int slot, void* jogo_ptr, void* inv_ptr) {
    if (slot < 0 || slot >= MAX_SLOTS_SAVE) return false;
    if (!savegame_existe(sistema, slot)) return false;
    
    Jogo* jogo = (Jogo*)jogo_ptr;
    Inventario* inv = (Inventario*)inv_ptr;
    
    FILE* f = fopen(savegame_caminho_slot(slot), "rb");
    if (!f) {
        snprintf(sistema->mensagem, sizeof(sistema->mensagem), "Erro ao carregar!");
        sistema->timer_mensagem = 3.0f;
        return false;
    }
    
    SaveGame save;
    fread(&save, sizeof(SaveGame), 1, f);
    fclose(f);
    
    /* Validar */
    if (save.header.magic != SAVE_MAGIC) {
        snprintf(sistema->mensagem, sizeof(sistema->mensagem), "Arquivo corrompido!");
        sistema->timer_mensagem = 3.0f;
        return false;
    }
    
    uint32_t checksum = calcular_checksum(&save);
    if (checksum != save.header.checksum) {
        snprintf(sistema->mensagem, sizeof(sistema->mensagem), "Checksum invalido!");
        sistema->timer_mensagem = 3.0f;
        return false;
    }
    
    /* Restaurar jogador */
    jogo->jogador.posicao.x = save.jogador.posicao_x;
    jogo->jogador.posicao.y = save.jogador.posicao_y;
    jogo->jogador.angulo = save.jogador.angulo;
    jogo->jogador.vida = save.jogador.vida;
    jogo->jogador.mana = save.jogador.mana;
    jogo->pontuacao = save.jogador.pontuacao;
    
    /* Restaurar inventário */
    if (inv) {
        inventario_inicializar(inv);
        if (save.inventario.pocoes_vida > 0) {
            inventario_adicionar(inv, ITEM_POCAO_VIDA, save.inventario.pocoes_vida);
        }
        if (save.inventario.pocoes_mana > 0) {
            inventario_adicionar(inv, ITEM_POCAO_MANA, save.inventario.pocoes_mana);
        }
        if (save.inventario.chave_ouro) {
            inventario_pegar_chave(inv, ITEM_CHAVE_OURO);
        }
        if (save.inventario.chave_prata) {
            inventario_pegar_chave(inv, ITEM_CHAVE_PRATA);
        }
        if (save.inventario.chave_bronze) {
            inventario_pegar_chave(inv, ITEM_CHAVE_BRONZE);
        }
        inv->moedas = save.inventario.moedas;
        inv->gemas = save.inventario.gemas;
        inv->bonus.bonus_dano = save.inventario.bonus_dano;
        inv->bonus.bonus_defesa = save.inventario.bonus_defesa;
        inv->bonus.bonus_velocidade = save.inventario.bonus_velocidade;
    }
    
    /* Restaurar progresso */
    jogo->inimigos_mortos = save.progresso.inimigos_mortos;
    jogo->tempo_total = save.progresso.tempo_jogo;
    
    snprintf(sistema->mensagem, sizeof(sistema->mensagem), "Jogo carregado!");
    sistema->timer_mensagem = 2.0f;
    
    return true;
}

bool savegame_existe(SistemaSave* sistema, int slot) {
    if (slot < 0 || slot >= MAX_SLOTS_SAVE) return false;
    return sistema->slots[slot].existe;
}

void savegame_deletar(SistemaSave* sistema, int slot) {
    if (slot < 0 || slot >= MAX_SLOTS_SAVE) return;
    
    remove(savegame_caminho_slot(slot));
    savegame_atualizar_slots(sistema);
    
    snprintf(sistema->mensagem, sizeof(sistema->mensagem), "Slot %d deletado", slot + 1);
    sistema->timer_mensagem = 2.0f;
}

/* Atualizar informações dos slots */
void savegame_atualizar_slots(SistemaSave* sistema) {
    for (int i = 0; i < MAX_SLOTS_SAVE; i++) {
        sistema->slots[i].slot = i;
        sistema->slots[i].existe = false;
        
        FILE* f = fopen(savegame_caminho_slot(i), "rb");
        if (f) {
            SaveGame save;
            if (fread(&save, sizeof(SaveGame), 1, f) == 1) {
                if (save.header.magic == SAVE_MAGIC) {
                    sistema->slots[i].existe = true;
                    strncpy(sistema->slots[i].nome, save.header.nome_slot, 
                            sizeof(sistema->slots[i].nome) - 1);
                    sistema->slots[i].data = save.header.timestamp;
                    sistema->slots[i].nivel = save.progresso.nivel_atual;
                    sistema->slots[i].pontuacao = save.jogador.pontuacao;
                    sistema->slots[i].tempo = save.progresso.tempo_jogo;
                }
            }
            fclose(f);
        }
    }
}

SlotInfo* savegame_obter_slot(SistemaSave* sistema, int slot) {
    if (slot >= 0 && slot < MAX_SLOTS_SAVE) {
        return &sistema->slots[slot];
    }
    return NULL;
}

/* Formatação */
const char* savegame_formatar_tempo(float segundos) {
    static char buffer[32];
    int horas = (int)segundos / 3600;
    int minutos = ((int)segundos % 3600) / 60;
    int segs = (int)segundos % 60;
    
    if (horas > 0) {
        snprintf(buffer, sizeof(buffer), "%02d:%02d:%02d", horas, minutos, segs);
    } else {
        snprintf(buffer, sizeof(buffer), "%02d:%02d", minutos, segs);
    }
    
    return buffer;
}

const char* savegame_formatar_data(time_t timestamp) {
    static char buffer[32];
    struct tm* tm_info = localtime(&timestamp);
    strftime(buffer, sizeof(buffer), "%d/%m/%Y %H:%M", tm_info);
    return buffer;
}

/* Auto-save */
void savegame_autosave(SistemaSave* sistema, void* jogo, void* inventario) {
    /* Usar slot especial para autosave */
    Jogo* j = (Jogo*)jogo;
    Inventario* inv = (Inventario*)inventario;
    
    SaveGame save;
    memset(&save, 0, sizeof(SaveGame));
    
    save.header.magic = SAVE_MAGIC;
    save.header.versao = SAVE_VERSION;
    save.header.timestamp = time(NULL);
    snprintf(save.header.nome_slot, sizeof(save.header.nome_slot), "Autosave");
    
    save.jogador.posicao_x = j->jogador.posicao.x;
    save.jogador.posicao_y = j->jogador.posicao.y;
    save.jogador.angulo = j->jogador.angulo;
    save.jogador.vida = j->jogador.vida;
    save.jogador.mana = j->jogador.mana;
    save.jogador.pontuacao = j->pontuacao;
    
    if (inv) {
        save.inventario.moedas = inv->moedas;
        save.inventario.gemas = inv->gemas;
    }
    
    save.progresso.inimigos_mortos = j->inimigos_mortos;
    save.progresso.tempo_jogo = j->tempo_total;
    
    save.header.checksum = calcular_checksum(&save);
    
    FILE* f = fopen(savegame_caminho_autosave(), "wb");
    if (f) {
        fwrite(&save, sizeof(SaveGame), 1, f);
        fclose(f);
    }
    
    (void)sistema;
}

bool savegame_tem_autosave(SistemaSave* sistema) {
    (void)sistema;
    FILE* f = fopen(savegame_caminho_autosave(), "rb");
    if (f) {
        fclose(f);
        return true;
    }
    return false;
}

bool savegame_carregar_autosave(SistemaSave* sistema, void* jogo, void* inventario) {
    if (!savegame_tem_autosave(sistema)) return false;
    
    FILE* f = fopen(savegame_caminho_autosave(), "rb");
    if (!f) return false;
    
    SaveGame save;
    fread(&save, sizeof(SaveGame), 1, f);
    fclose(f);
    
    if (save.header.magic != SAVE_MAGIC) return false;
    
    Jogo* j = (Jogo*)jogo;
    j->jogador.posicao.x = save.jogador.posicao_x;
    j->jogador.posicao.y = save.jogador.posicao_y;
    j->jogador.angulo = save.jogador.angulo;
    j->jogador.vida = save.jogador.vida;
    j->jogador.mana = save.jogador.mana;
    j->pontuacao = save.jogador.pontuacao;
    j->inimigos_mortos = save.progresso.inimigos_mortos;
    j->tempo_total = save.progresso.tempo_jogo;
    
    (void)inventario;
    return true;
}
