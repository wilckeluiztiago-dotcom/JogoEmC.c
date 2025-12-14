#ifndef BUILD_TYPES_H
#define BUILD_TYPES_H

#include "build_math.h"
#include <stdbool.h>

/*
 * Estruturas no estilo Build Engine
 * Baseado livremente em como o Build (Duke3D/SW) armazena dados
 */

typedef struct {
    fixed_t x, y;
} vec2_t;

/* ======= Paredes (Walls) ======= */
/* Paredes ligam vértices e definem limites de setores */
typedef struct {
    fixed_t x, y;       /* Coordenada do vértice ESQUERDO da parede */
    int next_wall;      /* Índice da próxima parede no vetor de paredes */
    int next_sector;    /* -1 se for parede sólida, >= 0 se for portal para outro setor */
    int next_wall_in_sector; /* Índice da parede correspondente no setor vizinho */
    
    /* Texturas */
    int pic_num;        /* ID da textura */
    int shade;          /* Sombreamento */
    int palette;        /* Paleta */
    int overpic_num;    /* Textura de masking (mid texture) */
} wall_t;

/* ======= Setores (Sectors) ======= */
/* Um setor é um polígono fechado de paredes */
typedef struct {
    int wall_ptr;       /* Índice da primeira parede deste setor */
    int wall_num;       /* Quantidade de paredes */
    
    /* Alturas (z é vertical, negativo é pra cima no Build, mas podemos usar padrão) */
    /* No Build original: z coordinates are multiplied by 16 compared to x,y? */
    /* Vamos usar unidades consistentes: z maior = mais alto */
    fixed_t ceiling_z;
    fixed_t floor_z;
    
    /* Inclinações (Slopes) */
    /* Shadow Warrior usa heinum para definir a inclinação */
    fixed_t ceiling_slope;  /* 0 = plano */
    fixed_t floor_slope;    /* 0 = plano */
    
    /* Aparência */
    int ceiling_pic;
    int floor_pic;
    int light_level;
} sector_t;

/* ======= Entidades / Sprites ======= */
typedef struct {
    fixed_t x, y, z;
    int sector_id;      /* Setor atual */
    int pic_num;
    int shade;
    
    /* Atributos de stat do Build (cstat) */
    bool wall_aligned;
    bool floor_aligned;
} sprite_t;

/* Estrutura Global do Mapa Build */
#define MAX_SECTORS 1024
#define MAX_WALLS 4096
#define MAX_SPRITES 1024

typedef struct {
    sector_t sectors[MAX_SECTORS];
    int num_sectors;
    
    wall_t walls[MAX_WALLS];
    int num_walls;
    
    sprite_t sprites[MAX_SPRITES];
    int num_sprites;
    
    /* Start position */
    fixed_t start_x, start_y, start_z;
    int start_sector;
    fixed_t start_ang;
} build_map_t;

#endif /* BUILD_TYPES_H */
