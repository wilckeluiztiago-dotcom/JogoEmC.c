/*
 * BRUXA 3D - Sistema de Áudio
 * Autor: Luiz Tiago Wilcke
 * 
 * Música e efeitos sonoros com SDL_mixer
 */

#ifndef AUDIO_H
#define AUDIO_H

#include <stdbool.h>
#include <stdint.h>

/* Tipos de som */
typedef enum {
    SOM_TIRO,
    SOM_EXPLOSAO,
    SOM_IMPACTO,
    SOM_DOR,
    SOM_MORTE,
    SOM_PICKUP,
    SOM_PORTA,
    SOM_SWITCH,
    SOM_PASSOS,
    SOM_MAGIA,
    SOM_CURA,
    SOM_INIMIGO_ALERTA,
    SOM_INIMIGO_ATAQUE,
    SOM_INIMIGO_MORTE,
    SOM_MENU_SELECT,
    SOM_MENU_CONFIRM,
    MAX_SONS
} TipoSom;

/* Tipos de música */
typedef enum {
    MUSICA_MENU,
    MUSICA_CLINICA,
    MUSICA_FLORESTA,
    MUSICA_CATACUMBAS,
    MUSICA_BOSS,
    MUSICA_VITORIA,
    MUSICA_DERROTA,
    MAX_MUSICAS
} TipoMusica;

/* Estrutura de som */
typedef struct {
    void* chunk;           /* Mix_Chunk* */
    const char* arquivo;
    int volume;
    bool carregado;
} Som;

/* Estrutura de música */
typedef struct {
    void* musica;          /* Mix_Music* */
    const char* arquivo;
    int volume;
    bool carregado;
    bool tocando;
} Musica;

/* Sistema de áudio */
typedef struct {
    Som sons[MAX_SONS];
    Musica musicas[MAX_MUSICAS];
    int volume_master;
    int volume_efeitos;
    int volume_musica;
    bool inicializado;
    bool mudo;
    TipoMusica musica_atual;
} SistemaAudio;

/* Funções do sistema */
bool audio_inicializar(SistemaAudio* sistema);
void audio_finalizar(SistemaAudio* sistema);
void audio_atualizar(SistemaAudio* sistema);

/* Carregar recursos */
bool audio_carregar_som(SistemaAudio* sistema, TipoSom tipo, const char* arquivo);
bool audio_carregar_musica(SistemaAudio* sistema, TipoMusica tipo, const char* arquivo);
void audio_carregar_todos(SistemaAudio* sistema);

/* Reprodução de sons */
void audio_tocar_som(SistemaAudio* sistema, TipoSom tipo);
void audio_tocar_som_3d(SistemaAudio* sistema, TipoSom tipo, float x, float y, 
                        float jogador_x, float jogador_y, float jogador_ang);
void audio_parar_som(SistemaAudio* sistema, TipoSom tipo);

/* Reprodução de música */
void audio_tocar_musica(SistemaAudio* sistema, TipoMusica tipo);
void audio_parar_musica(SistemaAudio* sistema);
void audio_pausar_musica(SistemaAudio* sistema);
void audio_resumir_musica(SistemaAudio* sistema);
void audio_fade_musica(SistemaAudio* sistema, TipoMusica tipo, int ms);

/* Controles de volume */
void audio_set_volume_master(SistemaAudio* sistema, int volume);
void audio_set_volume_efeitos(SistemaAudio* sistema, int volume);
void audio_set_volume_musica(SistemaAudio* sistema, int volume);
void audio_toggle_mudo(SistemaAudio* sistema);

/* Sons específicos do jogo */
void audio_som_tiro_arma(SistemaAudio* sistema, int tipo_arma);
void audio_som_inimigo(SistemaAudio* sistema, int tipo_inimigo, bool morte);
void audio_som_ambiente(SistemaAudio* sistema, int nivel);

/* Constantes */
#define AUDIO_FREQUENCY     44100
#define AUDIO_FORMAT        0x8010  /* AUDIO_S16SYS */
#define AUDIO_CHANNELS      2
#define AUDIO_CHUNKSIZE     2048
#define VOLUME_MAX          128

#endif /* AUDIO_H */
