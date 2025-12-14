/*
 * BRUXA 3D - Sistema de Níveis
 * Autor: Luiz Tiago Wilcke
 * 
 * Gerenciamento de níveis e transições
 */

#ifndef NIVEIS_H
#define NIVEIS_H

#include <stdbool.h>
#include "tipos.h"

/* Identificadores de nível */
typedef enum {
    NIVEL_CLINICA = 0,
    NIVEL_FLORESTA = 1,
    NIVEL_CATACUMBAS = 2,
    NIVEL_BOSS = 3,
    MAX_NIVEIS = 4
} IdNivel;

/* Objetivos do nível */
typedef enum {
    OBJETIVO_MATAR_TODOS,
    OBJETIVO_ENCONTRAR_SAIDA,
    OBJETIVO_MATAR_BOSS,
    OBJETIVO_COLETAR_ITEMS,
    OBJETIVO_SOBREVIVER
} TipoObjetivo;

/* Configuração de um nível */
typedef struct {
    IdNivel id;
    const char* nome;
    const char* descricao;
    int largura;
    int altura;
    float spawn_x;
    float spawn_y;
    float spawn_angulo;
    TipoObjetivo objetivo;
    int objetivo_quantidade;  /* Ex: matar X inimigos */
    int musica;
    int dificuldade;
    bool tem_boss;
    IdNivel proximo_nivel;
} ConfigNivel;

/* Estado do nível atual */
typedef struct {
    IdNivel nivel_atual;
    bool nivel_completo;
    bool boss_derrotado;
    int inimigos_spawned;
    int items_coletados;
    float tempo_nivel;
    int segredos_encontrados;
    int total_segredos;
} EstadoNivel;

/* Sistema de níveis */
typedef struct {
    ConfigNivel configs[MAX_NIVEIS];
    EstadoNivel estado;
    bool transicao_ativa;
    float transicao_tempo;
    IdNivel transicao_destino;
} SistemaNiveis;

/* Funções do sistema */
void niveis_inicializar(SistemaNiveis* sistema);
void niveis_atualizar(SistemaNiveis* sistema, Jogo* jogo, float delta_time);

/* Gerenciamento de níveis */
bool niveis_carregar(SistemaNiveis* sistema, Jogo* jogo, IdNivel nivel);
void niveis_iniciar_transicao(SistemaNiveis* sistema, IdNivel destino);
bool niveis_verificar_completo(SistemaNiveis* sistema, Jogo* jogo);
void niveis_avancar(SistemaNiveis* sistema, Jogo* jogo);

/* Spawn de entidades */
void niveis_spawnar_inimigos(SistemaNiveis* sistema, Jogo* jogo);
void niveis_spawnar_items(SistemaNiveis* sistema, Jogo* jogo);

/* Obter informações */
ConfigNivel* niveis_obter_config(SistemaNiveis* sistema, IdNivel nivel);
const char* niveis_obter_nome(IdNivel nivel);
int niveis_obter_progresso(SistemaNiveis* sistema, Jogo* jogo);

#endif /* NIVEIS_H */
