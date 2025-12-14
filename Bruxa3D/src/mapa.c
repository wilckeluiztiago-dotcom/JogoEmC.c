/*
 * BRUXA 3D - Funções do Mapa
 * Autor: Luiz Tiago Wilcke
 */

#include "../include/mapa_clinica.h"
#include <stdlib.h>
#include <string.h>

Mapa* mapa_criar_de_matriz(const int matriz[64][64]) {
    Mapa* mapa = (Mapa*)malloc(sizeof(Mapa));
    if (!mapa) return NULL;
    
    // Copiar dados da matriz 64x64
    for (int y = 0; y < 64; y++) {
        for (int x = 0; x < 64; x++) {
            if (y < MAPA_ALTURA && x < MAPA_LARGURA) {
                mapa->tiles[y][x] = matriz[y][x];
            }
        }
    }
    
    // Configurar padrao
    mapa->spawn_jogador.x = 2.5f;
    mapa->spawn_jogador.y = 2.5f;
    mapa->angulo_inicial = 0;
    
    return mapa;
}

// Mantido para compatibilidade se necessario, mas redireciona
Mapa* mapa_clinica_carregar(void) {
    // Stub
    return NULL; 
}

bool mapa_e_parede(Mapa* mapa, int x, int y) {
    if (!mapa) return true;
    if (x < 0 || x >= MAPA_LARGURA || y < 0 || y >= MAPA_ALTURA) return true;
    
    int tile = mapa->tiles[y][x];
    return (tile >= 1 && tile <= 4);  /* 1-4 são paredes */
}

bool mapa_e_agua(Mapa* mapa, int x, int y) {
    if (!mapa) return false;
    if (x < 0 || x >= MAPA_LARGURA || y < 0 || y >= MAPA_ALTURA) return false;
    
    return mapa->tiles[y][x] == 5;  /* 5 = água */
}

bool mapa_verificar_colisao(Mapa* mapa, float x, float y, float raio) {
    if (!mapa) return true;
    
    /* Verificar 4 cantos + centro */
    int pontos_x[] = {(int)(x - raio), (int)(x + raio), (int)x};
    int pontos_y[] = {(int)(y - raio), (int)(y + raio), (int)y};
    
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (mapa_e_parede(mapa, pontos_x[i], pontos_y[j])) {
                return true;
            }
        }
    }
    return false;
}

int mapa_obter_tile(Mapa* mapa, int x, int y) {
    if (!mapa) return 0;
    if (x < 0 || x >= MAPA_LARGURA || y < 0 || y >= MAPA_ALTURA) return 1;
    return mapa->tiles[y][x];
}

void mapa_destruir(Mapa* mapa) {
    if (mapa) free(mapa);
}
