/*
 * BRUXA 3D - Sistema de Áudio
 * Autor: Luiz Tiago Wilcke
 * 
 * Implementação de música e efeitos sonoros
 * Nota: Requer SDL2_mixer para funcionar completamente
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "../include/audio.h"

/* 
 * NOTA: Este arquivo contém stubs que funcionam sem SDL_mixer.
 * Para ativar o áudio real, descomente as linhas de SDL_mixer
 * e adicione -lSDL2_mixer no Makefile.
 */

// #include <SDL2/SDL_mixer.h>

/* Caminhos dos arquivos de áudio */
static const char* caminhos_sons[] = {
    "audio/tiro.wav",
    "audio/explosao.wav",
    "audio/impacto.wav",
    "audio/dor.wav",
    "audio/morte.wav",
    "audio/pickup.wav",
    "audio/porta.wav",
    "audio/switch.wav",
    "audio/passos.wav",
    "audio/magia.wav",
    "audio/cura.wav",
    "audio/alerta.wav",
    "audio/ataque.wav",
    "audio/inimigo_morte.wav",
    "audio/menu_select.wav",
    "audio/menu_confirm.wav"
};

static const char* caminhos_musicas[] = {
    "audio/musica_menu.ogg",
    "audio/musica_clinica.ogg",
    "audio/musica_floresta.ogg",
    "audio/musica_catacumbas.ogg",
    "audio/musica_boss.ogg",
    "audio/musica_vitoria.ogg",
    "audio/musica_derrota.ogg"
};

/* Inicialização */
bool audio_inicializar(SistemaAudio* sistema) {
    memset(sistema, 0, sizeof(SistemaAudio));
    
    sistema->volume_master = VOLUME_MAX;
    sistema->volume_efeitos = VOLUME_MAX;
    sistema->volume_musica = VOLUME_MAX / 2;
    sistema->mudo = false;
    
    /*
    // Inicializar SDL_mixer
    if (Mix_OpenAudio(AUDIO_FREQUENCY, MIX_DEFAULT_FORMAT, 
                      AUDIO_CHANNELS, AUDIO_CHUNKSIZE) < 0) {
        printf("Erro ao inicializar SDL_mixer: %s\n", Mix_GetError());
        return false;
    }
    
    Mix_AllocateChannels(32);
    */
    
    sistema->inicializado = true;
    printf("Sistema de audio inicializado (modo stub)\n");
    
    return true;
}

void audio_finalizar(SistemaAudio* sistema) {
    if (!sistema->inicializado) return;
    
    /*
    // Liberar sons
    for (int i = 0; i < MAX_SONS; i++) {
        if (sistema->sons[i].chunk) {
            Mix_FreeChunk((Mix_Chunk*)sistema->sons[i].chunk);
        }
    }
    
    // Liberar músicas
    for (int i = 0; i < MAX_MUSICAS; i++) {
        if (sistema->musicas[i].musica) {
            Mix_FreeMusic((Mix_Music*)sistema->musicas[i].musica);
        }
    }
    
    Mix_CloseAudio();
    */
    
    sistema->inicializado = false;
}

void audio_atualizar(SistemaAudio* sistema) {
    (void)sistema;
    /* Atualização contínua se necessário */
}

/* Carregar recursos */
bool audio_carregar_som(SistemaAudio* sistema, TipoSom tipo, const char* arquivo) {
    if (!sistema->inicializado || tipo >= MAX_SONS) return false;
    
    sistema->sons[tipo].arquivo = arquivo;
    
    /*
    Mix_Chunk* chunk = Mix_LoadWAV(arquivo);
    if (!chunk) {
        printf("Aviso: Nao foi possivel carregar som %s\n", arquivo);
        return false;
    }
    
    sistema->sons[tipo].chunk = chunk;
    sistema->sons[tipo].carregado = true;
    */
    
    return true;
}

bool audio_carregar_musica(SistemaAudio* sistema, TipoMusica tipo, const char* arquivo) {
    if (!sistema->inicializado || tipo >= MAX_MUSICAS) return false;
    
    sistema->musicas[tipo].arquivo = arquivo;
    
    /*
    Mix_Music* musica = Mix_LoadMUS(arquivo);
    if (!musica) {
        printf("Aviso: Nao foi possivel carregar musica %s\n", arquivo);
        return false;
    }
    
    sistema->musicas[tipo].musica = musica;
    sistema->musicas[tipo].carregado = true;
    */
    
    return true;
}

void audio_carregar_todos(SistemaAudio* sistema) {
    printf("Carregando recursos de audio...\n");
    
    for (int i = 0; i < MAX_SONS; i++) {
        audio_carregar_som(sistema, i, caminhos_sons[i]);
    }
    
    for (int i = 0; i < MAX_MUSICAS; i++) {
        audio_carregar_musica(sistema, i, caminhos_musicas[i]);
    }
    
    printf("Recursos de audio registrados\n");
}

/* Reprodução de sons */
void audio_tocar_som(SistemaAudio* sistema, TipoSom tipo) {
    if (!sistema->inicializado || sistema->mudo || tipo >= MAX_SONS) return;
    
    /*
    if (sistema->sons[tipo].chunk) {
        int volume = (sistema->volume_master * sistema->volume_efeitos) / VOLUME_MAX;
        Mix_VolumeChunk((Mix_Chunk*)sistema->sons[tipo].chunk, volume);
        Mix_PlayChannel(-1, (Mix_Chunk*)sistema->sons[tipo].chunk, 0);
    }
    */
    
    /* Debug output */
    /* printf("Som: %s\n", caminhos_sons[tipo]); */
    (void)tipo;
}

void audio_tocar_som_3d(SistemaAudio* sistema, TipoSom tipo, float x, float y,
                        float jogador_x, float jogador_y, float jogador_ang) {
    if (!sistema->inicializado || sistema->mudo || tipo >= MAX_SONS) return;
    
    /* Calcular posição relativa */
    float dx = x - jogador_x;
    float dy = y - jogador_y;
    float dist = sqrtf(dx * dx + dy * dy);
    
    /* Atenuação por distância */
    float volume_mult = 1.0f - (dist / 20.0f);
    if (volume_mult < 0) volume_mult = 0;
    if (volume_mult > 1) volume_mult = 1;
    
    /* Calcular pan (esquerda/direita) baseado no ângulo */
    float angulo_som = atan2f(dy, dx);
    float diff = angulo_som - jogador_ang;
    while (diff > 3.14159f) diff -= 6.28318f;
    while (diff < -3.14159f) diff += 6.28318f;
    
    /* Pan: -1 = esquerda, 0 = centro, 1 = direita */
    float pan = sinf(diff);
    
    /*
    if (sistema->sons[tipo].chunk) {
        int volume = (int)(sistema->volume_master * sistema->volume_efeitos * 
                          volume_mult / VOLUME_MAX);
        int channel = Mix_PlayChannel(-1, (Mix_Chunk*)sistema->sons[tipo].chunk, 0);
        
        // Aplicar panning
        if (channel >= 0) {
            Uint8 left = (Uint8)(255 * (1.0f - pan) / 2.0f);
            Uint8 right = (Uint8)(255 * (1.0f + pan) / 2.0f);
            Mix_SetPanning(channel, left, right);
        }
    }
    */
    
    (void)pan;
    (void)tipo;
}

void audio_parar_som(SistemaAudio* sistema, TipoSom tipo) {
    (void)sistema;
    (void)tipo;
    /* Mix_HaltChannel(-1); para parar todos */
}

/* Reprodução de música */
void audio_tocar_musica(SistemaAudio* sistema, TipoMusica tipo) {
    if (!sistema->inicializado || tipo >= MAX_MUSICAS) return;
    
    sistema->musica_atual = tipo;
    
    /*
    if (sistema->musicas[tipo].musica) {
        int volume = (sistema->volume_master * sistema->volume_musica) / VOLUME_MAX;
        Mix_VolumeMusic(volume);
        Mix_PlayMusic((Mix_Music*)sistema->musicas[tipo].musica, -1);
        sistema->musicas[tipo].tocando = true;
    }
    */
    
    printf("Musica: %s\n", caminhos_musicas[tipo]);
}

void audio_parar_musica(SistemaAudio* sistema) {
    if (!sistema->inicializado) return;
    
    /*
    Mix_HaltMusic();
    */
    
    for (int i = 0; i < MAX_MUSICAS; i++) {
        sistema->musicas[i].tocando = false;
    }
}

void audio_pausar_musica(SistemaAudio* sistema) {
    (void)sistema;
    /* Mix_PauseMusic(); */
}

void audio_resumir_musica(SistemaAudio* sistema) {
    (void)sistema;
    /* Mix_ResumeMusic(); */
}

void audio_fade_musica(SistemaAudio* sistema, TipoMusica tipo, int ms) {
    if (!sistema->inicializado || tipo >= MAX_MUSICAS) return;
    
    /*
    if (sistema->musicas[tipo].musica) {
        Mix_FadeInMusic((Mix_Music*)sistema->musicas[tipo].musica, -1, ms);
    }
    */
    
    (void)ms;
    audio_tocar_musica(sistema, tipo);
}

/* Controles de volume */
void audio_set_volume_master(SistemaAudio* sistema, int volume) {
    if (volume < 0) volume = 0;
    if (volume > VOLUME_MAX) volume = VOLUME_MAX;
    sistema->volume_master = volume;
}

void audio_set_volume_efeitos(SistemaAudio* sistema, int volume) {
    if (volume < 0) volume = 0;
    if (volume > VOLUME_MAX) volume = VOLUME_MAX;
    sistema->volume_efeitos = volume;
}

void audio_set_volume_musica(SistemaAudio* sistema, int volume) {
    if (volume < 0) volume = 0;
    if (volume > VOLUME_MAX) volume = VOLUME_MAX;
    sistema->volume_musica = volume;
    
    /*
    int vol = (sistema->volume_master * volume) / VOLUME_MAX;
    Mix_VolumeMusic(vol);
    */
}

void audio_toggle_mudo(SistemaAudio* sistema) {
    sistema->mudo = !sistema->mudo;
    
    /*
    if (sistema->mudo) {
        Mix_VolumeMusic(0);
        Mix_Volume(-1, 0);
    } else {
        audio_set_volume_musica(sistema, sistema->volume_musica);
    }
    */
}

/* Sons específicos */
void audio_som_tiro_arma(SistemaAudio* sistema, int tipo_arma) {
    (void)tipo_arma;
    audio_tocar_som(sistema, SOM_TIRO);
}

void audio_som_inimigo(SistemaAudio* sistema, int tipo_inimigo, bool morte) {
    (void)tipo_inimigo;
    if (morte) {
        audio_tocar_som(sistema, SOM_INIMIGO_MORTE);
    } else {
        audio_tocar_som(sistema, SOM_INIMIGO_ATAQUE);
    }
}

void audio_som_ambiente(SistemaAudio* sistema, int nivel) {
    TipoMusica musica = MUSICA_CLINICA;
    
    switch (nivel) {
        case 0: musica = MUSICA_MENU; break;
        case 1: musica = MUSICA_CLINICA; break;
        case 2: musica = MUSICA_FLORESTA; break;
        case 3: musica = MUSICA_CATACUMBAS; break;
        case 4: musica = MUSICA_BOSS; break;
    }
    
    if (sistema->musica_atual != musica) {
        audio_fade_musica(sistema, musica, 1000);
    }
}
