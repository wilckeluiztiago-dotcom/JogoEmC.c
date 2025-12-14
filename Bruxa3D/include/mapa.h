#ifndef MAPA_H
#define MAPA_H

#include "tipos.h"
#include <stdbool.h>

/* Funções de gerenciamento de mapa */
Mapa* mapa_criar_de_matriz(const int matriz[64][64]);
void mapa_destruir(Mapa* mapa);

/* Funções de verificação e colisão */
bool mapa_e_parede(Mapa* mapa, int x, int y);
bool mapa_e_agua(Mapa* mapa, int x, int y);
bool mapa_verificar_colisao(Mapa* mapa, float x, float y, float raio);
int mapa_obter_tile(Mapa* mapa, int x, int y);

/* Stub para compatibilidade */
Mapa* mapa_clinica_carregar(void);

#endif /* MAPA_H */
