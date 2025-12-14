#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <string.h>

#define ML 64
#define NUM_FASES 4

// Estrutura para spawns
typedef struct {
    float x, y;
    int tipo; 
} Spawn;

// Dados de uma fase
typedef struct {
    int mapa[ML][ML];
    Spawn spawns[32];
    int num_spawns;
    float start_x, start_y;
    int exit_x, exit_y; 
} Fase;

Fase fases[NUM_FASES];

// --- Helpers ---
void clear_map(int f, int wall_type) {
    for(int y=0; y<ML; y++)
        for(int x=0; x<ML; x++)
            fases[f].mapa[y][x] = wall_type;
}

void draw_rect(int f, int x, int y, int w, int h, int val) {
    for(int i=y; i<y+h; i++) {
        for(int j=x; j<x+w; j++) {
            if(i>=0 && i<ML && j>=0 && j<ML)
                fases[f].mapa[i][j] = val;
        }
    }
}

// --- Maze Generator (DFS) ---
int visited[ML][ML];
void generate_maze(int f, int x, int y) {
    visited[y][x] = 1;
    fases[f].mapa[y][x] = 0; // Chão

    int dirs[4][2] = {{0,-2}, {2,0}, {0,2}, {-2,0}};
    // Shuffle directions
    for(int i=0; i<4; i++) {
        int r = rand()%4;
        int t[2] = {dirs[i][0], dirs[i][1]};
        dirs[i][0] = dirs[r][0]; dirs[i][1] = dirs[r][1];
        dirs[r][0] = t[0]; dirs[r][1] = t[1];
    }

    for(int i=0; i<4; i++) {
        int nx = x + dirs[i][0];
        int ny = y + dirs[i][1];
        
        if(nx > 0 && nx < ML-1 && ny > 0 && ny < ML-1 && !visited[ny][nx]) {
            // Break wall between
            fases[f].mapa[y + dirs[i][1]/2][x + dirs[i][0]/2] = 0;
            generate_maze(f, nx, ny);
        }
    }
}

void add_enemy(int f, float x, float y, int tipo) {
    if(fases[f].num_spawns < 32) {
        fases[f].spawns[fases[f].num_spawns].x = x;
        fases[f].spawns[fases[f].num_spawns].y = y;
        fases[f].spawns[fases[f].num_spawns].tipo = tipo;
        fases[f].num_spawns++;
    }
}

// Tentar encontrar lugar vazio
int find_empty_spot(int f, float* out_x, float* out_y) {
    for(int k=0; k<100; k++) {
        int ex = rand()%ML; 
        int ey = rand()%ML;
        if(fases[f].mapa[ey][ex] == 0) {
            *out_x = ex + 0.5f;
            *out_y = ey + 0.5f;
            return 1;
        }
    }
    return 0;
}

// --- FASE 1: CLINICA PSIQUIATRICA (Labirinto/Medicos/Enfermeiras + Elite) ---
void gerar_clinica(int f) {
    clear_map(f, 4); // Paredes de Metal Tecnologico
    
    // Gerar Labirinto Complexo
    memset(visited, 0, sizeof(visited));
    generate_maze(f, 3, 3);
    
    fases[f].start_x = 3.5f; fases[f].start_y = 3.5f;
    
    // GARANTIA DE AREA INICIAL VAZIA (Crucial para nao nascer preso)
    draw_rect(f, 2, 2, 3, 3, 0);
    
    // Criar algumas salas maiores "Enfermarias" no meio do labirinto
    // Aumentado para 6 salas para mais espaco
    for(int i=0; i<6; i++) {
        int rx = 5 + rand()%(ML-10);
        int ry = 5 + rand()%(ML-10);
        draw_rect(f, rx, ry, 6, 6, 0); // Sala aberta
        
        // Adicionar Médicos e Enfermeiras nessas salas
        // E agora um "Chefe de Ala" (Mago ou Demonio) com aparencia sofisticada
        add_enemy(f, rx+2.5f, ry+2.5f, 4); // Medico
        add_enemy(f, rx+3.5f, ry+3.5f, 5); // Enfermeira
        
        if (i % 2 == 0) {
            add_enemy(f, rx+3.0f, ry+3.0f, 3); // Mago (Visual sofisticado)
        }
    }
    
    // Espalhar Zumbis (Pacientes) e mais Enfermeiras pelos corredores
    // Usar o helper para garantir spawns
    for(int i=0; i<30; i++) {
        if (fases[f].num_spawns >= 30) break; // Limite de seguranca
        
        float ex, ey;
        if(find_empty_spot(f, &ex, &ey)) {
            int tipo = 1; // Default Zumbi
            int r = rand() % 100;
            
            if (r < 30) tipo = 1; // 30% Zumbi
            else if (r < 60) tipo = 5; // 30% Enfermeira
            else if (r < 80) tipo = 4; // 20% Medico
            else if (r < 90) tipo = 2; // 10% Demonio (Guarda de Elite)
            else tipo = 3; // 10% Mago
            
            add_enemy(f, ex, ey, tipo);
        }
    }
    
    // Saída no canto oposto
    int ex = ML-3; if(ex%2==0) ex--;
    int ey = ML-3; if(ey%2==0) ey--;
    
    // Garantir caminho para a saída
    draw_rect(f, ex-1, ey-1, 3, 3, 0); 
    
    fases[f].exit_x = ex; fases[f].exit_y = ey;
    fases[f].mapa[ey][ex] = 9; // TILE DE SAIDA
    
    // Guardiao da Saida - Mago e Demonio
    add_enemy(f, ex-1.5f, ey-1.5f, 3); // Mago
    add_enemy(f, ex-0.5f, ey-1.5f, 2); // Demonio
}

// --- FASE 2: FLORESTA (Madeira/Fantasmas + Golems) ---
void gerar_floresta(int f) {
    clear_map(f, 3); // Madeira
    
    // Open areas logic
    for(int y=2; y<ML-2; y++) {
        for(int x=2; x<ML-2; x++) {
            if(rand()%100 < 85) fases[f].mapa[y][x] = 0; // 85% vazio
            else fases[f].mapa[y][x] = 3; // Arvores esparsas
        }
    }
    // Bordas solidas
    for(int i=0; i<ML; i++) {
        fases[f].mapa[0][i]=3; fases[f].mapa[ML-1][i]=3;
        fases[f].mapa[i][0]=3; fases[f].mapa[i][ML-1]=3;
    }
    
    fases[f].start_x = 5.5f; fases[f].start_y = 5.5f;
    fases[f].exit_x = 60; fases[f].exit_y = 60;
    fases[f].mapa[60][60] = 9; // Exit
    
    // Fantasmas, Magos e Golems (Sofisticados)
    for(int i=0; i<25; i++) {
        int tipo = 7; // Fantasma base
        int r = rand() % 100;
        if (r < 50) tipo = 7; // 50% Fantasma
        else if (r < 75) tipo = 6; // 25% Golem (Pedra/Madeira)
        else tipo = 3; // 25% Mago
        
        add_enemy(f, 10 + rand()%40, 10 + rand()%40, tipo);
    }
}

// --- FASE 3: CATACUMBAS (Labirinto/Esqueletos + Demonios) ---
void gerar_catacumbas(int f) {
    clear_map(f, 1); // Pedra
    memset(visited, 0, sizeof(visited));
    
    generate_maze(f, 3, 3); 
    
    fases[f].start_x = 3.5f; fases[f].start_y = 3.5f;
    
    // Find exit
    int ex = ML-3; if(ex%2==0) ex--;
    int ey = ML-3; if(ey%2==0) ey--;
    fases[f].mapa[ey][ex] = 9;
    fases[f].exit_x = ex; fases[f].exit_y = ey;
    
    // Esqueletos e Demonios
    for(int i=0; i<30; i++) {
        int ex = rand()%ML; int ey = rand()%ML;
        if(fases[f].mapa[ey][ex] == 0) {
            int tipo = 0; // Esqueleto base
            int r = rand() % 100;
            if (r < 60) tipo = 0; // 60% Esqueleto
            else if (r < 80) tipo = 6; // 20% Golem
            else tipo = 2; // 20% Demonio
            
            add_enemy(f, ex+0.5f, ey+0.5f, tipo); 
        }
    }
}

// --- FASE 4: BOSS (Ouro/Arena + Elite Bodyguards) ---
void gerar_boss(int f) {
    clear_map(f, 8); // Ouro
    
    // Arena Gigante
    draw_rect(f, 10, 10, 44, 44, 0);
    
    // Pilares
    draw_rect(f, 20, 20, 4, 4, 8);
    draw_rect(f, 40, 20, 4, 4, 8);
    draw_rect(f, 20, 40, 4, 4, 8);
    draw_rect(f, 40, 40, 4, 4, 8);
    
    fases[f].start_x = 32.0f; fases[f].start_y = 12.0f;
    
    add_enemy(f, 32.5f, 32.5f, 8); // CHEFE PRINCIPAL
    
    // Guarda de Elite (Magos e Demonios)
    add_enemy(f, 25.5f, 25.5f, 3); // Mago
    add_enemy(f, 39.5f, 25.5f, 3); // Mago
    add_enemy(f, 25.5f, 39.5f, 2); // Demonio
    add_enemy(f, 39.5f, 39.5f, 2); // Demonio
    
    // Adicionar alguns fantasmas circulando
    add_enemy(f, 15.5f, 32.5f, 7);
    add_enemy(f, 49.5f, 32.5f, 7);
}

int main() {
    srand(time(NULL));
    
    gerar_clinica(0);
    gerar_floresta(1);
    gerar_catacumbas(2);
    gerar_boss(3);
    
    printf("/* DADOS DAS FASES GERADOS AUTOMATICAMENTE */\n");
    printf("#ifndef DADOS_MAPAS_H\n#define DADOS_MAPAS_H\n\n");
    printf("#include \"tipos.h\"\n\n");
    printf("#define ML 64\n#define NUM_FASES 4\n\n");
    
    // Imprimir Mapas
    printf("static const int MAPAS[NUM_FASES][ML][ML] = {\n");
    for(int f=0; f<NUM_FASES; f++) {
        printf("    { // FASE %d\n", f);
        for(int y=0; y<ML; y++) {
            printf("        {");
            for(int x=0; x<ML; x++) printf("%d,", fases[f].mapa[y][x]);
            printf("},\n");
        }
        printf("    },\n");
    }
    printf("};\n\n");
    
    // Helper struct para os dados estaticos
    printf("typedef struct { float x, y; TipoInimigo tipo; } SpawnInfoSt;\n");
    printf("typedef struct { int count; float start_x; float start_y; int exit_x; int exit_y; SpawnInfoSt spawns[32]; } FaseInfoSt;\n\n");
    
    printf("static const FaseInfoSt FASES_INFO[NUM_FASES] = {\n");
    for(int f=0; f<NUM_FASES; f++) {
        printf("    { .count = %d, .start_x = %.1ff, .start_y = %.1ff, .exit_x = %d, .exit_y = %d, .spawns = {\n", 
               fases[f].num_spawns, fases[f].start_x, fases[f].start_y, fases[f].exit_x, fases[f].exit_y);
        for(int s=0; s<fases[f].num_spawns; s++) {
            char* enum_name = "INIMIGO_ZUMBI";
            int t = fases[f].spawns[s].tipo;
            // Mapeamento baseado no TiposInimigo enum em tipos.h
            // 0=ESQ, 1=ZUM, 2=DEM, 3=MAG, 4=MED, 5=ENF, 6=GOL, 7=FAN, 8=CHF
            switch(t) {
                case 0: enum_name = "INIMIGO_ESQUELETO"; break;
                case 1: enum_name = "INIMIGO_ZUMBI"; break;
                case 2: enum_name = "INIMIGO_DEMONIO"; break;
                case 3: enum_name = "INIMIGO_MAGO"; break;
                case 4: enum_name = "INIMIGO_MEDICO"; break;
                case 5: enum_name = "INIMIGO_ENFERMEIRA"; break;
                case 6: enum_name = "INIMIGO_GOLEM"; break;
                case 7: enum_name = "INIMIGO_FANTASMA"; break;
                case 8: enum_name = "INIMIGO_CHEFE"; break;
            }
            
            printf("        {%.1ff, %.1ff, %s},\n", fases[f].spawns[s].x, fases[f].spawns[s].y, enum_name);
        }
        printf("    }},\n");
    }
    printf("};\n\n");
    
    printf("#define MAPA_CLINICA MAPAS[0] // Compatibilidade\n");
    
    printf("\n#endif\n");
    
    return 0;
}
