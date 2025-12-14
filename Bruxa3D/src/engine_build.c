#include "../include/engine_build.h"
#include <stdio.h>
#include <stdlib.h>

/*
 * ENGINE BUILD - Core de Renderização
 * Implementação simplificada de renderização por portais
 */

#define SCREEN_W 800
#define SCREEN_H 600

/* Estrutura de Clipping (1D Horizontal) */
/* Mantém oclusão horizontal para saber onde desenhar paredes */
int y_buffer_top[SCREEN_W];
int y_buffer_bottom[SCREEN_W];

void build_init(void) {
    /* Inicializar tabelas trigonométricas se necessário */
}

/* Criar um mapa de teste hardcoded com 2 setores conectados */
void build_load_map_test(build_map_t* map) {
    if (!map) return;
    
    map->num_sectors = 2;
    map->num_walls = 8;
    
    /* Setor 0 - Sala Inicial */
    sector_t* s0 = &map->sectors[0];
    s0->wall_ptr = 0;
    s0->wall_num = 4;
    s0->floor_z = INT2FIX(0);
    s0->ceiling_z = INT2FIX(20); /* Z positivo é "alto" aqui para simplificar mentalmente, mas inverteremos na projeção */
    s0->floor_slope = 0;
    
    /* Paredes Setor 0 (quadrado 10x10) */
    /* Vértices devem ser horário ou anti-horário? Build usa Clockwise */
    /* 0: 0,0 -> 10,0 */
    map->walls[0].x = INT2FIX(0);  map->walls[0].y = INT2FIX(0);
    map->walls[0].next_wall = 1;   map->walls[0].next_sector = -1;
    
    /* 1: 10,0 -> 10,10 (PORTAL para Setor 1) */
    map->walls[1].x = INT2FIX(10); map->walls[1].y = INT2FIX(0);
    map->walls[1].next_wall = 2;   map->walls[1].next_sector = 1; /* Portal! */
    map->walls[1].next_wall_in_sector = 4; /* Aponta para a parede do setor 1 que coincide */
    
    /* 2: 10,10 -> 0,10 */
    map->walls[2].x = INT2FIX(10); map->walls[2].y = INT2FIX(10);
    map->walls[2].next_wall = 3;   map->walls[2].next_sector = -1;
    
    /* 3: 0,10 -> 0,0 */
    map->walls[3].x = INT2FIX(0);  map->walls[3].y = INT2FIX(10);
    map->walls[3].next_wall = 0;   map->walls[3].next_sector = -1;
    
    /* Setor 1 - Sala Conectada (Piso mais alto) */
    sector_t* s1 = &map->sectors[1];
    s1->wall_ptr = 4;
    s1->wall_num = 4;
    s1->floor_z = INT2FIX(5); /* Degrau sobe */
    s1->ceiling_z = INT2FIX(25);
    
    /* Paredes Setor 1 (compartilha aresta 10,0->10,10 do setor 0) */
    /* Atenção: A aresta compartilhada deve ser 10,10 -> 10,0 para manter winding order */
    
    /* 4: 10,10 -> 10,0 (Portal de volta para Setor 0) */
    map->walls[4].x = INT2FIX(10); map->walls[4].y = INT2FIX(10);
    map->walls[4].next_wall = 5;   map->walls[4].next_sector = 0;
    map->walls[3].next_wall_in_sector = 1;
    
    /* 5: 10,0 -> 20,0 */
    map->walls[5].x = INT2FIX(10); map->walls[5].y = INT2FIX(0);
    map->walls[5].next_wall = 6;   map->walls[5].next_sector = -1;
    
    /* 6: 20,0 -> 20,10 */
    map->walls[6].x = INT2FIX(20); map->walls[6].y = INT2FIX(0);
    map->walls[6].next_wall = 7;   map->walls[6].next_sector = -1;
    
    /* 7: 20,10 -> 10,10 */
    map->walls[7].x = INT2FIX(20); map->walls[7].y = INT2FIX(10);
    map->walls[7].next_wall = 4;   map->walls[7].next_sector = -1;
    
    map->start_x = INT2FIX(5);
    map->start_y = INT2FIX(5);
    map->start_sector = 0;
    map->start_ang = 0;
}

/* Algoritmo de projeção simples */
void build_render(SDL_Renderer* renderer, build_map_t* map, vec2_t cam_pos, fixed_t cam_ang, fixed_t cam_z) {
    /* Limpar buffers */
    for (int x = 0; x < SCREEN_W; x++) {
        y_buffer_top[x] = 0;
        y_buffer_bottom[x] = SCREEN_H - 1;
    }
    
    /* Fila de setores a renderizar (BFS) */
    /* Para demo simples, vamos apenas renderizar o setor atual do jogador */
    /* Em um motor completo, usaríamos uma fila circular com clipping window */
    
    if (!map) return;
    
    /* Identificar setor atual (muito simples, assumindo setor 0 se não especificado) */
    int current_sector_id = 0; 
    /* (Deveria ser map->start_sector ou tracking real) */
    
    sector_t* sect = &map->sectors[current_sector_id];
    
    /* Renderizar paredes do setor */
    int first_wall = sect->wall_ptr;
    int num_walls = sect->wall_num;
    
    /* Pré-cálculo de sin/cos da câmera */
    float f_ang = FIX2FLOAT(cam_ang);
    float cos_ang = cosf(f_ang);
    float sin_ang = sinf(f_ang);
    
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    
    for (int i = 0; i < num_walls; i++) {
        wall_t* wall1 = &map->walls[first_wall + i];
        wall_t* wall2 = &map->walls[wall1->next_wall];
        
        /* 1. Transformar vértices para espaço da câmera (relativo à posição) */
        float tx1 = FIX2FLOAT(wall1->x - cam_pos.x);
        float ty1 = FIX2FLOAT(wall1->y - cam_pos.y);
        float tx2 = FIX2FLOAT(wall2->x - cam_pos.x);
        float ty2 = FIX2FLOAT(wall2->y - cam_pos.y);
        
        /* 2. Rotacionar vértices */
        float rz1 = tx1 * cos_ang + ty1 * sin_ang;
        float rx1 = tx1 * sin_ang - ty1 * cos_ang;
        
        float rz2 = tx2 * cos_ang + ty2 * sin_ang;
        float rx2 = tx2 * sin_ang - ty2 * cos_ang;
        
        /* 3. Clipping no Near Plane (z > 0) */
        if (rz1 <= 0 && rz2 <= 0) continue; /* Totalmente atrás */
        
        if (rz1 <= 0 || rz2 <= 0) {
            /* Clipar linha */
            /* Z = 0.1 near plane */
            float near_z = 0.1f;
            float dx = rx2 - rx1;
            float dz = rz2 - rz1;
            float t = (near_z - rz1) / dz;
            float cx = rx1 + t * dx;
            float cz = near_z;
            
            if (rz1 <= 0) { rx1 = cx; rz1 = cz; }
            if (rz2 <= 0) { rx2 = cx; rz2 = cz; }
        }
        
        /* 4. Projeção Perspectiva */
        float scale1 = 200.0f / rz1; /* FOV scaling */
        float scale2 = 200.0f / rz2;
        
        int x1 = (int)(SCREEN_W / 2 - rx1 * scale1);
        int x2 = (int)(SCREEN_W / 2 - rx2 * scale2);
        
        /* Desenhar wireframe da parede (base) */
        /* Só se estiver na tela */
        if (x1 >= x2) continue; /* Backface culling simples */
        if (x2 < 0 || x1 >= SCREEN_W) continue;
        
        /* Altura das paredes */
        float floor_h = FIX2FLOAT(sect->floor_z - cam_z);
        float ceil_h = FIX2FLOAT(sect->ceiling_z - cam_z);
        
        int y1a = (int)(SCREEN_H / 2 + ceil_h * scale1); /* Topo V1 */
        int y1b = (int)(SCREEN_H / 2 + floor_h * scale1); /* Base V1 */
        int y2a = (int)(SCREEN_H / 2 + ceil_h * scale2); /* Topo V2 */
        int y2b = (int)(SCREEN_H / 2 + floor_h * scale2); /* Base V2 */
        
        /* Desenhar linhas verticais (paredes) - Wireframe Style */
        SDL_RenderDrawLine(renderer, x1, y1a, x2, y2a); /* Topo */
        SDL_RenderDrawLine(renderer, x1, y1b, x2, y2b); /* Base */
        SDL_RenderDrawLine(renderer, x1, y1a, x1, y1b); /* Esquerda */
        SDL_RenderDrawLine(renderer, x2, y2a, x2, y2b); /* Direita */
        
        /* Simulação de Portal */
        if (wall1->next_sector >= 0) {
            /* Desenhar 'buraco' */
             SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
             SDL_RenderDrawLine(renderer, x1, (y1a+y1b)/2, x2, (y2a+y2b)/2);
             SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        }
    }
}
