/*
 * BRUXA 3D - Implementação do Motor de Raycasting
 * Autor: Luiz Tiago Wilcke
 * 
 * Algoritmo DDA (Digital Differential Analyzer) igual ao Doom
 * Renderização otimizada com z-buffer
 */

#include "../include/raycasting.h"
#include "../include/sprites.h"
#include "../include/portas.h"
#include "../include/iluminacao.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
 
extern SistemaIluminacao sistema_iluminacao;

/* Declaração forward */
Imagem* sprite_animado_obter_frame(SpriteAnimado* sprite);

/* ========== Renderização de Piso e Teto ========== */

void renderizar_piso_teto(Jogo* jogo, uint32_t* buffer) {
    int largura = LARGURA_TELA;
    int altura = ALTURA_TELA;
    int metade = altura / 2;
    
    /* Head bob offset */
    float head_bob = 0.0f;
    if (jogo->jogador.distancia_percorrida > 0) {
        head_bob = sinf(jogo->jogador.distancia_percorrida * jogo->jogador.frequencia_bob) 
                   * jogo->jogador.amplitude_bob;
    }
    int offset_bob = (int)(head_bob * altura);
    
    /* Céu estrelado com gradiente noturno */
    for (int y = 0; y < metade + offset_bob; y++) {
        float progresso = (float)y / metade;
        /* Gradiente do céu noturno (azul escuro para roxo) */
        uint8_t r = (uint8_t)(5 + 15 * progresso);
        uint8_t g = (uint8_t)(5 + 10 * progresso);
        uint8_t b = (uint8_t)(20 + 30 * progresso);
        uint32_t cor_ceu = (r << 16) | (g << 8) | b;
        
        for (int x = 0; x < largura; x++) {
            if (y >= 0 && y < altura) {
                buffer[y * largura + x] = cor_ceu;
                
                /* Estrelas aleatórias baseadas em posição fixa */
                int seed = (x * 73 + y * 137) % 1000;
                if (seed < 8 && y < metade - 20) { /* ~0.8% de chance de estrela */
                    /* Brilho das estrelas varia com tempo */
                    float brilho = 0.7f + 0.3f * sinf(jogo->tempo_total * 2.0f + seed);
                    uint8_t star_b = (uint8_t)(200 * brilho + 55);
                    buffer[y * largura + x] = (star_b << 16) | (star_b << 8) | star_b;
                }
            }
        }
    }
    
    /* Piso com textura de terra/pedra */
    for (int y = metade + offset_bob; y < altura; y++) {
        float progresso = (float)(y - metade) / metade;
        uint8_t r = (uint8_t)(60 - 30 * progresso);
        uint8_t g = (uint8_t)(50 - 25 * progresso);
        uint8_t b = (uint8_t)(40 - 20 * progresso);
        uint32_t cor = (r << 16) | (g << 8) | b;
        
        for (int x = 0; x < largura; x++) {
            if (y >= 0 && y < altura) {
                buffer[y * largura + x] = cor;
            }
        }
    }
}

/* ========== Algoritmo DDA para Lançamento de Raio ========== */

ResultadoRaio lancar_raio(Jogo* jogo, float origem_x, float origem_y, float angulo) {
    ResultadoRaio resultado = {0};
    resultado.acertou = false;
    
    /* Direção do raio */
    float dir_x = cosf(angulo);
    float dir_y = sinf(angulo);
    
    /* Posição no grid do mapa */
    int map_x = (int)origem_x;
    int map_y = (int)origem_y;
    
    /* Distância entre linhas do grid (DDA) */
    float delta_dist_x = (dir_x != 0) ? fabsf(1.0f / dir_x) : 1e30f;
    float delta_dist_y = (dir_y != 0) ? fabsf(1.0f / dir_y) : 1e30f;
    
    /* Direção do passo e distância lateral */
    int step_x, step_y;
    float side_dist_x, side_dist_y;
    
    if (dir_x < 0) {
        step_x = -1;
        side_dist_x = (origem_x - map_x) * delta_dist_x;
    } else {
        step_x = 1;
        side_dist_x = (map_x + 1.0f - origem_x) * delta_dist_x;
    }
    
    if (dir_y < 0) {
        step_y = -1;
        side_dist_y = (origem_y - map_y) * delta_dist_y;
    } else {
        step_y = 1;
        side_dist_y = (map_y + 1.0f - origem_y) * delta_dist_y;
    }
    
    /* Loop DDA principal */
    int lado = 0;
    int max_passos = 64;
    
    for (int i = 0; i < max_passos; i++) {
        /* Avançar para próxima célula */
        if (side_dist_x < side_dist_y) {
            side_dist_x += delta_dist_x;
            map_x += step_x;
            lado = 0;  /* Parede vertical */
        } else {
            side_dist_y += delta_dist_y;
            map_y += step_y;
            lado = 1;  /* Parede horizontal */
        }
        
        /* Verificar limites do mapa */
        if (map_x < 0 || map_x >= MAPA_LARGURA || 
            map_y < 0 || map_y >= MAPA_ALTURA) {
            break;
        }
        
        /* Verificar colisão com parede */
        int tile = jogo->mapa_atual->tiles[map_y][map_x];
        if (tile > 0) {
            
            /* Lógica para portas (Tile 6) */
            if (tile == 6) {
                float hit_wall_x; /* Ponto exato onde bateu na "parede" (0.0 a 1.0) */
                float dist_temp;
                
                /* Calcular distância temporária e wall_x */
                if (lado == 0) {
                    dist_temp = side_dist_x - delta_dist_x;
                    hit_wall_x = origem_y + dist_temp * dir_y;
                } else {
                    dist_temp = side_dist_y - delta_dist_y;
                    hit_wall_x = origem_x + dist_temp * dir_x;
                }
                hit_wall_x -= floor(hit_wall_x);
                
                /* Verificar se a porta permite passagem */
                Porta* p = mapa_obter_porta(jogo->mapa_atual, map_x, map_y);
                if (p) {
                    if (p->aberto_pct > hit_wall_x) {
                        /* Raio passa pela parte aberta -> CONTINUAR (não break) */
                        /* NOTA: Isso assume porta abrindo da esquerda pra direita */
                        continue; 
                    }
                    /* Bateu na parte fechada -> Ajustar offset de textura */
                    resultado.offset_textura = p->aberto_pct;
                }
            } else {
                resultado.offset_textura = 0.0f;
            }
            
            resultado.acertou = true;
            resultado.tipo_tile = tile;
            resultado.lado = lado;
            
            /* Calcular distância perpendicular (evita fish-eye) */
            if (lado == 0) {
                resultado.distancia = side_dist_x - delta_dist_x;
            } else {
                resultado.distancia = side_dist_y - delta_dist_y;
            }
            
            /* Calcular ponto exato de colisão */
            resultado.hit_x = origem_x + resultado.distancia * dir_x;
            resultado.hit_y = origem_y + resultado.distancia * dir_y;
            
            break;
        }
    }
    
    return resultado;
}

/* ========== Aplicar Sombreamento ========== */

uint32_t aplicar_sombra(uint32_t cor, float distancia) {
    /* Fator de escurecimento baseado na distância */
    float fator = 1.0f - (distancia / DISTANCIA_MAXIMA);
    if (fator < 0.2f) fator = 0.2f;
    if (fator > 1.0f) fator = 1.0f;
    
    uint8_t r = (uint8_t)(((cor >> 16) & 0xFF) * fator);
    uint8_t g = (uint8_t)(((cor >> 8) & 0xFF) * fator);
    uint8_t b = (uint8_t)((cor & 0xFF) * fator);
    
    return (r << 16) | (g << 8) | b;
}

/* ========== Renderização de Paredes ========== */

void renderizar_paredes(Jogo* jogo, uint32_t* buffer) {
    int largura = LARGURA_TELA;
    int altura = ALTURA_TELA;
    float angulo_jogador = jogo->jogador.angulo;
    
    /* Head bob */
    float head_bob = 0.0f;
    if (jogo->jogador.distancia_percorrida > 0) {
        head_bob = sinf(jogo->jogador.distancia_percorrida * jogo->jogador.frequencia_bob) 
                   * jogo->jogador.amplitude_bob;
    }
    int offset_bob = (int)(head_bob * altura);
    
    /* Para cada coluna da tela */
    for (int x = 0; x < largura; x += 2) {  /* Passo de 2 para performance */
        /* Calcular ângulo do raio */
        float raio_angulo = (angulo_jogador - METADE_FOV) + 
                           ((float)x / largura) * FOV;
        
        /* Lançar raio */
        ResultadoRaio resultado = lancar_raio(jogo, 
                                              jogo->jogador.posicao.x,
                                              jogo->jogador.posicao.y,
                                              raio_angulo);
        
        if (!resultado.acertou) {
            jogo->z_buffer[x] = DISTANCIA_MAXIMA;
            if (x + 1 < largura) jogo->z_buffer[x + 1] = DISTANCIA_MAXIMA;
            continue;
        }
        
        /* Correção fish-eye */
        float dist_corrigida = resultado.distancia * 
                               cosf(raio_angulo - angulo_jogador);
        
        /* Guardar no z-buffer */
        jogo->z_buffer[x] = dist_corrigida;
        if (x + 1 < largura) jogo->z_buffer[x + 1] = dist_corrigida;
        
        /* Calcular altura da parede projetada */
        int altura_parede;
        if (dist_corrigida > 0.1f) {
            altura_parede = (int)(altura / dist_corrigida);
        } else {
            altura_parede = altura * 2;
        }
        if (altura_parede > altura * 2) altura_parede = altura * 2;
        
        /* Calcular posição vertical */
        int topo = (altura - altura_parede) / 2 + offset_bob;
        int base = topo + altura_parede;
        
        /* Obter textura */
        Imagem* textura = jogo->texturas[resultado.tipo_tile % 16];
        
        /* Calcular coordenada de textura X */
        float tex_x_f;
        if (resultado.lado == 0) {
            tex_x_f = resultado.hit_y - floorf(resultado.hit_y);
        } else {
            tex_x_f = resultado.hit_x - floorf(resultado.hit_x);
        }
        
        /* Aplicar offset de textura (para portas) */
        tex_x_f -= resultado.offset_textura;
        if (tex_x_f < 0) tex_x_f += 1.0f;
        
        int tex_x = (int)(tex_x_f * (textura ? textura->largura : 64));
        
        /* ILUMINAÇÃO DINÂMICA */
        /* Calcular cor da luz para esta tira vertical de parede */
        /* Usamos branco como base para obter o tint da luz */
        uint32_t cor_luz = iluminacao_aplicar_cor(&sistema_iluminacao, 0xFFFFFF, 
                                                (Vetor2D){resultado.hit_x, resultado.hit_y});
        
        /* Separar componentes da luz */
        uint8_t luz_r = (cor_luz >> 16) & 0xFF;
        uint8_t luz_g = (cor_luz >> 8) & 0xFF;
        uint8_t luz_b = cor_luz & 0xFF;
        
        /* Fator de sombreamento por distância (fog) */
        float fator_sombra = 1.0f - (dist_corrigida / DISTANCIA_MAXIMA);
        if (fator_sombra < 0.0f) fator_sombra = 0.0f;
        if (resultado.lado == 1) fator_sombra *= 0.7f;  /* Paredes NS mais escuras */
        
        /* Desenhar coluna de parede */
        for (int y = topo; y < base; y++) {
            if (y < 0 || y >= altura) continue;
            
            /* Calcular coordenada Y na textura */
            float tex_y_f = (float)(y - topo) / altura_parede;
            int tex_y = (int)(tex_y_f * (textura ? textura->altura : 64));
            
            /* Obter cor da textura */
            uint32_t cor;
            if (textura && tex_x >= 0 && tex_x < textura->largura &&
                tex_y >= 0 && tex_y < textura->altura) {
                cor = textura->pixels[tex_y * textura->largura + tex_x];
            } else {
                /* Cor procedural baseada no tipo de tile */
                if (resultado.tipo_tile == 9) {
                    /* TILE DE SAIDA - Portal Verde Neon */
                    cor = 0x00FF00; 
                } else {
                    uint8_t base_r = 100 + (resultado.tipo_tile * 20) % 100;
                    uint8_t base_g = 80 + (resultado.tipo_tile * 15) % 80;
                    uint8_t base_b = 60 + (resultado.tipo_tile * 10) % 60;
                    cor = (base_r << 16) | (base_g << 8) | base_b;
                }
            }
            
            /* Aplicar iluminação dinâmica + sombreamento de distância */
            uint8_t r = (uint8_t)((cor >> 16) & 0xFF);
            uint8_t g = (uint8_t)((cor >> 8) & 0xFF);
            uint8_t b = (uint8_t)(cor & 0xFF);
            
            /* Multiplicar pela cor da luz (tint) e pelo fator de sombra */
            r = (uint8_t)((r * luz_r / 255) * fator_sombra);
            g = (uint8_t)((g * luz_g / 255) * fator_sombra);
            b = (uint8_t)((b * luz_b / 255) * fator_sombra);
            
            cor = (r << 16) | (g << 8) | b;
            
            /* Desenhar (2 pixels de largura para performance) */
            buffer[y * largura + x] = cor;
            if (x + 1 < largura) {
                buffer[y * largura + x + 1] = cor;
            }
        }
    }
}

/* ========== Comparador para ordenação de sprites ========== */

typedef struct {
    float distancia;
    int indice;
    int tipo;  /* 0 = inimigo, 1 = projétil */
} SpriteOrdenado;

int comparar_sprites(const void* a, const void* b) {
    float dist_a = ((SpriteOrdenado*)a)->distancia;
    float dist_b = ((SpriteOrdenado*)b)->distancia;
    if (dist_b > dist_a) return 1;
    if (dist_b < dist_a) return -1;
    return 0;
}

/* ========== Renderização de Sprites ========== */

void renderizar_sprites(Jogo* jogo, uint32_t* buffer) {
    int largura = LARGURA_TELA;
    int altura = ALTURA_TELA;
    
    /* Cache de sprites gerados */
    static Imagem* sprites_inimigos[NUM_TIPOS_INIMIGOS] = {NULL};
    static Imagem* sprites_projeteis[5] = {NULL}; /* 5 tipos de projéteis */
    
    /* Inicializar cache se necessário */
    for (int t = 0; t < NUM_TIPOS_INIMIGOS; t++) {
        if (!sprites_inimigos[t]) {
            sprites_inimigos[t] = gerar_sprite_inimigo((TipoInimigo)t);
        }
    }
    for (int t = 0; t < 5; t++) {
        if (!sprites_projeteis[t]) {
            sprites_projeteis[t] = gerar_sprite_projetil(t, 0);
        }
    }
    
    /* Coletar todos os sprites para ordenar */
    SpriteOrdenado sprites_ordenados[MAX_INIMIGOS + MAX_PROJETEIS];
    int num_sprites = 0;
    
    /* Adicionar inimigos */
    for (int i = 0; i < jogo->num_inimigos; i++) {
        if (jogo->inimigos[i].ativo && jogo->inimigos[i].vivo) {
            float dx = jogo->inimigos[i].posicao.x - jogo->jogador.posicao.x;
            float dy = jogo->inimigos[i].posicao.y - jogo->jogador.posicao.y;
            sprites_ordenados[num_sprites].distancia = sqrtf(dx*dx + dy*dy);
            sprites_ordenados[num_sprites].indice = i;
            sprites_ordenados[num_sprites].tipo = 0;
            num_sprites++;
        }
    }
    
    /* Adicionar projéteis */
    for (int i = 0; i < jogo->num_projeteis; i++) {
        if (jogo->projeteis[i].ativo) {
            float dx = jogo->projeteis[i].posicao.x - jogo->jogador.posicao.x;
            float dy = jogo->projeteis[i].posicao.y - jogo->jogador.posicao.y;
            sprites_ordenados[num_sprites].distancia = sqrtf(dx*dx + dy*dy);
            sprites_ordenados[num_sprites].indice = i;
            sprites_ordenados[num_sprites].tipo = 1;
            num_sprites++;
        }
    }
    
    /* Ordenar do mais longe para o mais perto (Painter's Algorithm) */
    qsort(sprites_ordenados, num_sprites, sizeof(SpriteOrdenado), comparar_sprites);
    
    /* Direção do jogador */
    float dir_x = cosf(jogo->jogador.angulo);
    float dir_y = sinf(jogo->jogador.angulo);
    float plane_x = -dir_y * 0.66f;  /* Plano da câmera perpendicular */
    float plane_y = dir_x * 0.66f;
    
    /* Renderizar cada sprite */
    for (int i = 0; i < num_sprites; i++) {
        Vetor2D pos_sprite;
        Imagem* img_sprite = NULL;
        
        if (sprites_ordenados[i].tipo == 0) {
            /* Inimigo */
            Inimigo* inimigo = &jogo->inimigos[sprites_ordenados[i].indice];
            pos_sprite = inimigo->posicao;
            img_sprite = sprites_inimigos[inimigo->tipo];
        } else {
            /* Projétil */
            Projetil* projetil = &jogo->projeteis[sprites_ordenados[i].indice];
            pos_sprite = projetil->posicao;
            int tipo_p = projetil->tipo;
            if (tipo_p < 0 || tipo_p >= 5) tipo_p = 0;
            
            if (sprites_projeteis[tipo_p]) {
                img_sprite = sprites_projeteis[tipo_p];
            } else {
                /* Tentar recuperar ou usar fallback */
                sprites_projeteis[tipo_p] = gerar_sprite_projetil(tipo_p, 0);
                img_sprite = sprites_projeteis[tipo_p];
            }
        }
        
        if (!img_sprite) continue;
        if (!img_sprite->pixels) continue; /* Double check pixel data */
        
        /* Calcular posição relativa ao jogador */
        float sprite_x = pos_sprite.x - jogo->jogador.posicao.x;
        float sprite_y = pos_sprite.y - jogo->jogador.posicao.y;
        
        /* Transformar para espaço da câmera */
        float inv_det = 1.0f / (plane_x * dir_y - dir_x * plane_y);
        float transform_x = inv_det * (dir_y * sprite_x - dir_x * sprite_y);
        float transform_y = inv_det * (-plane_y * sprite_x + plane_x * sprite_y);
        
        /* Atrás da câmera? */
        if (transform_y <= 0.1f) continue;
        
        /* Calcular posição na tela */
        int sprite_tela_x = (int)((largura / 2) * (1 + transform_x / transform_y));
        
        /* Calcular tamanho do sprite */
        int sprite_altura = abs((int)(altura / transform_y));
        int sprite_largura = sprite_altura;
        
        /* Limitar tamanho */
        if (sprite_altura > altura * 2) sprite_altura = altura * 2;
        if (sprite_largura > largura) sprite_largura = largura;
        
        /* Calcular limites de desenho */
        int draw_start_y = -sprite_altura / 2 + altura / 2;
        int draw_end_y = sprite_altura / 2 + altura / 2;
        int draw_start_x = -sprite_largura / 2 + sprite_tela_x;
        int draw_end_x = sprite_largura / 2 + sprite_tela_x;
        
        /* ILUMINAÇÃO SIMPLIFICADA (performance fix) */
        uint8_t luz_r = 255, luz_g = 255, luz_b = 255;
        
        /* Fator de sombreamento por distância */
        float dist = sprites_ordenados[i].distancia;
        float fator_sombra = 1.0f - (dist / DISTANCIA_MAXIMA);
        if (fator_sombra < 0.3f) fator_sombra = 0.3f;
        if (fator_sombra > 1.0f) fator_sombra = 1.0f;
        
        /* Se for projétil (que brilha), aumentar luz mínima */
        if (sprites_ordenados[i].tipo == 1) {
            fator_sombra = 1.0f; /* Projétil brilha no escuro */
        }
        
        /* Desenhar sprite */
        for (int stripe = draw_start_x; stripe < draw_end_x; stripe++) {
            if (stripe < 0 || stripe >= largura) continue;
            
            /* Verificar z-buffer */
            if (dist > jogo->z_buffer[stripe]) continue;
            
            /* Calcular coordenada X na textura */
            int tex_x = (stripe - draw_start_x) * img_sprite->largura / sprite_largura;
            if (tex_x < 0 || tex_x >= img_sprite->largura) continue;
            
            for (int y = draw_start_y; y < draw_end_y; y++) {
                if (y < 0 || y >= altura) continue;
                
                /* Calcular coordenada Y na textura */
                int tex_y = (y - draw_start_y) * img_sprite->altura / sprite_altura;
                if (tex_y < 0 || tex_y >= img_sprite->altura) continue;
                
                /* Obter cor do pixel */
                uint32_t cor = img_sprite->pixels[tex_y * img_sprite->largura + tex_x];
                
                /* Verificar transparência (magenta) */
                if (cor == 0xFF00FF || cor == 0x00FF00FF) continue;
                
                /* Aplicar iluminação dinâmica + sombreamento de distância */
                uint8_t r = (uint8_t)((cor >> 16) & 0xFF);
                uint8_t g = (uint8_t)((cor >> 8) & 0xFF);
                uint8_t b = (uint8_t)(cor & 0xFF);
                
                /* Multiplicar pela cor da luz (tint) e pelo fator de sombra */
                r = (uint8_t)((r * luz_r / 255) * fator_sombra);
                g = (uint8_t)((g * luz_g / 255) * fator_sombra);
                b = (uint8_t)((b * luz_b / 255) * fator_sombra);
                
                cor = (r << 16) | (g << 8) | b;
                
                buffer[y * largura + stripe] = cor;
            }
        }
    }
}

/* Função auxiliar declarada no header */
Imagem* sprite_animado_obter_frame(SpriteAnimado* sprite) {
    if (!sprite) return NULL;
    Animacao* anim = sprite->animacoes[sprite->animacao_atual];
    if (!anim) return NULL;
    return anim->frames ? &anim->frames[anim->frame_atual] : NULL;
}
