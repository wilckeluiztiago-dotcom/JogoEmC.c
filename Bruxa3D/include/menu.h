/*
 * BRUXA 3D - Sistema de Menu
 * Autor: Luiz Tiago Wilcke
 * 
 * Menu principal e opções
 */

#ifndef MENU_H
#define MENU_H

#include <stdbool.h>
#include <stdint.h>

/* Estados do menu */
typedef enum {
    MENU_PRINCIPAL,
    MENU_NOVO_JOGO,
    MENU_CARREGAR,
    MENU_OPCOES,
    MENU_OPCOES_AUDIO,
    MENU_OPCOES_VIDEO,
    MENU_OPCOES_CONTROLES,
    MENU_CREDITOS,
    MENU_PAUSA,
    MENU_CONFIRMACAO
} EstadoMenu;

/* Item de menu */
typedef struct {
    const char* texto;
    int acao;
    bool selecionavel;
    bool destaque;
} ItemMenu;

/* Opções do jogo */
typedef struct {
    int dificuldade;        /* 0=fácil, 1=normal, 2=difícil */
    int volume_musica;      /* 0-100 */
    int volume_efeitos;     /* 0-100 */
    int resolucao;          /* Índice de resolução */
    bool fullscreen;
    bool vsync;
    float sensibilidade_mouse;
    bool inverter_y;
} OpcoesJogo;

/* Sistema de menu */
typedef struct {
    EstadoMenu estado;
    EstadoMenu estado_anterior;
    ItemMenu* items;
    int num_items;
    int item_selecionado;
    OpcoesJogo opcoes;
    bool ativo;
    float transicao;
    int confirmacao_acao;
    const char* confirmacao_texto;
} SistemaMenu;

/* Ações do menu */
typedef enum {
    ACAO_NENHUMA = 0,
    ACAO_NOVO_JOGO,
    ACAO_CONTINUAR,
    ACAO_CARREGAR,
    ACAO_OPCOES,
    ACAO_CREDITOS,
    ACAO_SAIR,
    ACAO_VOLTAR,
    ACAO_APLICAR,
    ACAO_SLOT_1,
    ACAO_SLOT_2,
    ACAO_SLOT_3
} AcaoMenu;

/* Funções do sistema */
void menu_inicializar(SistemaMenu* menu);
void menu_atualizar(SistemaMenu* menu, float delta_time);
void menu_renderizar(SistemaMenu* menu, uint32_t* buffer, int largura, int altura);

/* Navegação */
void menu_selecionar_cima(SistemaMenu* menu);
void menu_selecionar_baixo(SistemaMenu* menu);
AcaoMenu menu_confirmar(SistemaMenu* menu);
void menu_voltar(SistemaMenu* menu);

/* Estados */
void menu_abrir(SistemaMenu* menu, EstadoMenu estado);
void menu_fechar(SistemaMenu* menu);
void menu_pausar(SistemaMenu* menu);
void menu_retomar(SistemaMenu* menu);

/* Opções */
void menu_ajustar_opcao(SistemaMenu* menu, int delta);
void menu_aplicar_opcoes(SistemaMenu* menu);
void menu_carregar_opcoes(SistemaMenu* menu);
void menu_salvar_opcoes(SistemaMenu* menu);

/* Confirmação */
void menu_pedir_confirmacao(SistemaMenu* menu, const char* texto, int acao);
bool menu_confirmado(SistemaMenu* menu);

#endif /* MENU_H */
