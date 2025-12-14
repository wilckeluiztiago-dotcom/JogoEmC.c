/*
 * BRUXA 3D - Sistema de Magias
 * Autor: Luiz Tiago Wilcke
 * 
 * Sistema de magias para a bruxa Larissa
 */

#ifndef MAGIAS_H
#define MAGIAS_H

#include <stdbool.h>
#include <stdint.h>
#include "tipos.h"

/* Tipos de magia */
typedef enum {
    MAGIA_BOLA_FOGO,      /* Dano em área */
    MAGIA_RAIO_GELO,      /* Slow + dano */
    MAGIA_INVOCAR,        /* Invoca familiar */
    MAGIA_ESCUDO,         /* Escudo protetor */
    MAGIA_CURA,           /* Recupera vida */
    MAGIA_RELAMPAGO,      /* Dano instantâneo */
    MAGIA_VENENO,         /* Dano ao longo do tempo */
    MAGIA_TELEPORTE       /* Movimento instantâneo */
} TipoMagia;

/* Estados de magia */
typedef enum {
    MAGIA_INATIVA,
    MAGIA_CARREGANDO,
    MAGIA_ATIVA,
    MAGIA_COOLDOWN
} EstadoMagia;

/* Estrutura de uma magia */
typedef struct {
    TipoMagia tipo;
    const char* nome;
    int custo_mana;
    float cooldown;
    float cooldown_atual;
    float duracao;          /* Para magias de efeito contínuo */
    float tempo_carga;      /* Tempo para carregar */
    int dano_base;
    float raio_efeito;
    uint32_t cor;
    bool desbloqueada;
    EstadoMagia estado;
} Magia;

/* Familiar invocado */
typedef struct {
    Vetor2D posicao;
    float vida;
    float duracao;
    float tempo_ativo;
    bool ativo;
    int tipo;               /* 0 = orbe, 1 = espírito */
} Familiar;

/* Sistema de magias */
typedef struct {
    Magia magias[8];
    int magia_selecionada;
    int num_magias;
    Familiar familiares[4];
    int num_familiares;
    float escudo_ativo;     /* Tempo restante do escudo */
    float escudo_forca;     /* Absorção do escudo */
    bool veneno_ativo;
    float veneno_tempo;
    Vetor2D veneno_posicao;
} SistemaMagias;

/* Funções do sistema */
void magias_inicializar(SistemaMagias* sistema);
void magias_atualizar(SistemaMagias* sistema, Jogo* jogo, float delta_time);

/* Usar magia */
bool magias_usar(SistemaMagias* sistema, Jogo* jogo, TipoMagia tipo);
bool magias_usar_selecionada(SistemaMagias* sistema, Jogo* jogo);
void magias_selecionar(SistemaMagias* sistema, int indice);
void magias_selecionar_proxima(SistemaMagias* sistema);
void magias_selecionar_anterior(SistemaMagias* sistema);

/* Magias específicas */
void magia_bola_fogo(SistemaMagias* sistema, Jogo* jogo);
void magia_raio_gelo(SistemaMagias* sistema, Jogo* jogo);
void magia_invocar(SistemaMagias* sistema, Jogo* jogo);
void magia_escudo(SistemaMagias* sistema, Jogo* jogo);
void magia_cura(SistemaMagias* sistema, Jogo* jogo);
void magia_relampago(SistemaMagias* sistema, Jogo* jogo);
void magia_veneno(SistemaMagias* sistema, Jogo* jogo);
void magia_teleporte(SistemaMagias* sistema, Jogo* jogo);

/* Obter informações */
const char* magia_obter_nome(TipoMagia tipo);
int magia_obter_custo(SistemaMagias* sistema, TipoMagia tipo);
bool magia_disponivel(SistemaMagias* sistema, TipoMagia tipo, int mana_atual);
Magia* magia_obter_atual(SistemaMagias* sistema);

/* Constantes de magias */
#define MAGIA_FOGO_CUSTO        25
#define MAGIA_FOGO_DANO         40
#define MAGIA_FOGO_RAIO         3.0f
#define MAGIA_FOGO_COOLDOWN     2.0f

#define MAGIA_GELO_CUSTO        20
#define MAGIA_GELO_DANO         20
#define MAGIA_GELO_SLOW         0.5f
#define MAGIA_GELO_DURACAO      3.0f
#define MAGIA_GELO_COOLDOWN     3.0f

#define MAGIA_INVOCAR_CUSTO     40
#define MAGIA_INVOCAR_DURACAO   15.0f
#define MAGIA_INVOCAR_COOLDOWN  10.0f

#define MAGIA_ESCUDO_CUSTO      30
#define MAGIA_ESCUDO_DURACAO    5.0f
#define MAGIA_ESCUDO_ABSORCAO   50.0f
#define MAGIA_ESCUDO_COOLDOWN   8.0f

#define MAGIA_CURA_CUSTO        35
#define MAGIA_CURA_QUANTIDADE   50
#define MAGIA_CURA_COOLDOWN     5.0f

#define MAGIA_RELAMPAGO_CUSTO   30
#define MAGIA_RELAMPAGO_DANO    60
#define MAGIA_RELAMPAGO_COOLDOWN 4.0f

#define MAGIA_VENENO_CUSTO      25
#define MAGIA_VENENO_DANO       5  /* Por segundo */
#define MAGIA_VENENO_DURACAO    8.0f
#define MAGIA_VENENO_RAIO       4.0f
#define MAGIA_VENENO_COOLDOWN   6.0f

#define MAGIA_TELEPORTE_CUSTO   20
#define MAGIA_TELEPORTE_DIST    5.0f
#define MAGIA_TELEPORTE_COOLDOWN 3.0f

/* Cores das magias */
#define COR_MAGIA_FOGO      0xFF4400
#define COR_MAGIA_GELO      0x00CCFF
#define COR_MAGIA_INVOCAR   0xFFFF00
#define COR_MAGIA_ESCUDO    0x00FFFF
#define COR_MAGIA_CURA      0x00FF00
#define COR_MAGIA_RELAMPAGO 0xFFFFFF
#define COR_MAGIA_VENENO    0x00FF00
#define COR_MAGIA_TELEPORTE 0xAA00FF

#endif /* MAGIAS_H */
