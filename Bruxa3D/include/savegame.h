/*
 * BRUXA 3D - Sistema de Save/Load
 * Autor: Luiz Tiago Wilcke
 * 
 * Persistência do estado do jogo
 */

#ifndef SAVEGAME_H
#define SAVEGAME_H

#include <stdbool.h>
#include <stdint.h>
#include <time.h>

/* Constantes */
#define MAX_SLOTS_SAVE 3
#define SAVE_MAGIC 0x42525558  /* "BRUX" */
#define SAVE_VERSION 1
#define SAVE_DIR "saves"

/* Dados salvos do jogador */
typedef struct {
    float posicao_x;
    float posicao_y;
    float angulo;
    int vida;
    int mana;
    int pontuacao;
} SaveJogador;

/* Dados salvos do inventário */
typedef struct {
    int pocoes_vida;
    int pocoes_mana;
    bool chave_ouro;
    bool chave_prata;
    bool chave_bronze;
    int moedas;
    int gemas;
    float bonus_dano;
    float bonus_defesa;
    float bonus_velocidade;
} SaveInventario;

/* Dados salvos do progresso */
typedef struct {
    int nivel_atual;
    int inimigos_mortos;
    int segredos_encontrados;
    float tempo_jogo;
    bool boss_derrotado;
} SaveProgresso;

/* Header do arquivo de save */
typedef struct {
    uint32_t magic;
    uint32_t versao;
    uint32_t checksum;
    time_t timestamp;
    char nome_slot[32];
} SaveHeader;

/* Estrutura completa de save */
typedef struct {
    SaveHeader header;
    SaveJogador jogador;
    SaveInventario inventario;
    SaveProgresso progresso;
} SaveGame;

/* Informações de slot */
typedef struct {
    int slot;
    bool existe;
    char nome[32];
    time_t data;
    int nivel;
    int pontuacao;
    float tempo;
} SlotInfo;

/* Sistema de save */
typedef struct {
    SlotInfo slots[MAX_SLOTS_SAVE];
    int slot_atual;
    bool salvando;
    bool carregando;
    char mensagem[64];
    float timer_mensagem;
} SistemaSave;

/* Funções do sistema */
void savegame_inicializar(SistemaSave* sistema);
void savegame_atualizar(SistemaSave* sistema, float delta_time);

/* Salvar/Carregar */
bool savegame_salvar(SistemaSave* sistema, int slot, void* jogo, void* inventario);
bool savegame_carregar(SistemaSave* sistema, int slot, void* jogo, void* inventario);
bool savegame_existe(SistemaSave* sistema, int slot);
void savegame_deletar(SistemaSave* sistema, int slot);

/* Informações dos slots */
void savegame_atualizar_slots(SistemaSave* sistema);
SlotInfo* savegame_obter_slot(SistemaSave* sistema, int slot);
const char* savegame_formatar_tempo(float segundos);
const char* savegame_formatar_data(time_t timestamp);

/* Auto-save */
void savegame_autosave(SistemaSave* sistema, void* jogo, void* inventario);
bool savegame_tem_autosave(SistemaSave* sistema);
bool savegame_carregar_autosave(SistemaSave* sistema, void* jogo, void* inventario);

/* Caminho dos arquivos */
const char* savegame_caminho_slot(int slot);
const char* savegame_caminho_autosave(void);

#endif /* SAVEGAME_H */
