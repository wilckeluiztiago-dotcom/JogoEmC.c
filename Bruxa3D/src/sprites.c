/*
 * BRUXA 3D - Sistema de Sprites Animados
 * Autor: Luiz Tiago Wilcke
 * 
 * Implementação do sistema de animação com múltiplos frames
 * Geração procedural de sprites estilo Doom
 */

#include "../include/sprites.h"
#include <math.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

/* ========== Carregamento de Imagem PNG ========== */

Imagem* imagem_carregar_png(const char* caminho) {
    SDL_Surface* surface = IMG_Load(caminho);
    if (!surface) {
        printf("Erro ao carregar imagem %s: %s\n", caminho, IMG_GetError());
        return NULL;
    }
    
    /* Converter para formato RGBA */
    SDL_Surface* converted = SDL_ConvertSurfaceFormat(surface, SDL_PIXELFORMAT_RGBA8888, 0);
    SDL_FreeSurface(surface);
    
    if (!converted) {
        printf("Erro ao converter imagem %s\n", caminho);
        return NULL;
    }
    
    Imagem* img = imagem_criar(converted->w, converted->h);
    if (!img) {
        SDL_FreeSurface(converted);
        return NULL;
    }
    
    /* Copiar pixels */
    uint32_t* src = (uint32_t*)converted->pixels;
    for (int y = 0; y < converted->h; y++) {
        for (int x = 0; x < converted->w; x++) {
            uint32_t pixel = src[y * converted->w + x];
            /* Converter de RGBA8888 para RGB (verificar transparência) */
            uint8_t r = (pixel >> 24) & 0xFF;
            uint8_t g = (pixel >> 16) & 0xFF;
            uint8_t b = (pixel >> 8) & 0xFF;
            uint8_t a = pixel & 0xFF;
            
            /* Transparência inteligente: 
               1. Alpha channel original
               2. Cor preta (fundo comum)
               3. Cor branca (fundo comum)
            */
            bool is_transparent = (a < 128);
            
            /* Verificar preto (tolerância baixa para evitar remover partes escuras do sprite) */
            if (!is_transparent && r < 15 && g < 15 && b < 15) {
                is_transparent = true;
            }
            
            /* Verificar branco (tolerância para artefatos de jpg/compressão) */
            if (!is_transparent && r > 240 && g > 240 && b > 240) {
                is_transparent = true;
            }

            if (is_transparent) {
                /* Pixel transparente = magenta */
                img->pixels[y * img->largura + x] = 0xFF00FF;
            } else {
                img->pixels[y * img->largura + x] = (r << 16) | (g << 8) | b;
            }
        }
    }
    
    SDL_FreeSurface(converted);
    printf("Imagem carregada: %s (%dx%d)\n", caminho, img->largura, img->altura);
    return img;
}

/* ========== Gerenciamento de Imagens ========== */

Imagem* imagem_criar(int largura, int altura) {
    Imagem* img = (Imagem*)malloc(sizeof(Imagem));
    if (!img) return NULL;
    
    img->largura = largura;
    img->altura = altura;
    img->pixels = (uint32_t*)calloc(largura * altura, sizeof(uint32_t));
    
    if (!img->pixels) {
        free(img);
        return NULL;
    }
    
    return img;
}

void imagem_destruir(Imagem* img) {
    if (img) {
        if (img->pixels) free(img->pixels);
        free(img);
    }
}

void imagem_set_pixel(Imagem* img, int x, int y, uint32_t cor) {
    if (img && x >= 0 && x < img->largura && y >= 0 && y < img->altura) {
        img->pixels[y * img->largura + x] = cor;
    }
}

uint32_t imagem_get_pixel(Imagem* img, int x, int y) {
    if (img && x >= 0 && x < img->largura && y >= 0 && y < img->altura) {
        return img->pixels[y * img->largura + x];
    }
    return 0;
}

/* ========== Animação ========== */

Animacao* animacao_criar(int num_frames, float tempo_frame, bool em_loop) {
    Animacao* anim = (Animacao*)malloc(sizeof(Animacao));
    if (!anim) return NULL;
    
    anim->frames = (Imagem*)calloc(num_frames, sizeof(Imagem));
    anim->num_frames = num_frames;
    anim->frame_atual = 0;
    anim->tempo_frame = tempo_frame;
    anim->timer = 0;
    anim->em_loop = em_loop;
    
    return anim;
}

void animacao_destruir(Animacao* anim) {
    if (anim) {
        if (anim->frames) {
            for (int i = 0; i < anim->num_frames; i++) {
                if (anim->frames[i].pixels) {
                    free(anim->frames[i].pixels);
                }
            }
            free(anim->frames);
        }
        free(anim);
    }
}

void animacao_atualizar(Animacao* anim, float delta_time) {
    if (!anim) return;
    
    anim->timer += delta_time;
    
    if (anim->timer >= anim->tempo_frame) {
        anim->timer = 0;
        anim->frame_atual++;
        
        if (anim->frame_atual >= anim->num_frames) {
            if (anim->em_loop) {
                anim->frame_atual = 0;
            } else {
                anim->frame_atual = anim->num_frames - 1;
            }
        }
    }
}

Imagem* animacao_obter_frame_atual(Animacao* anim) {
    if (!anim || !anim->frames) return NULL;
    return &anim->frames[anim->frame_atual];
}

void animacao_reiniciar(Animacao* anim) {
    if (anim) {
        anim->frame_atual = 0;
        anim->timer = 0;
    }
}

/* ========== Sprite Animado ========== */

SpriteAnimado* sprite_animado_criar(void) {
    SpriteAnimado* sprite = (SpriteAnimado*)malloc(sizeof(SpriteAnimado));
    if (!sprite) return NULL;
    
    memset(sprite->animacoes, 0, sizeof(sprite->animacoes));
    sprite->animacao_atual = 0;
    
    return sprite;
}

void sprite_animado_destruir(SpriteAnimado* sprite) {
    if (sprite) {
        for (int i = 0; i < 6; i++) {
            if (sprite->animacoes[i]) {
                animacao_destruir(sprite->animacoes[i]);
            }
        }
        free(sprite);
    }
}

void sprite_animado_set_animacao(SpriteAnimado* sprite, int estado, Animacao* anim) {
    if (sprite && estado >= 0 && estado < 6) {
        sprite->animacoes[estado] = anim;
    }
}

void sprite_animado_trocar_animacao(SpriteAnimado* sprite, int nova_animacao) {
    if (sprite && nova_animacao >= 0 && nova_animacao < 6) {
        if (sprite->animacao_atual != nova_animacao) {
            sprite->animacao_atual = nova_animacao;
            if (sprite->animacoes[nova_animacao]) {
                animacao_reiniciar(sprite->animacoes[nova_animacao]);
            }
        }
    }
}

void sprite_animado_atualizar(SpriteAnimado* sprite, float delta_time) {
    if (sprite && sprite->animacoes[sprite->animacao_atual]) {
        animacao_atualizar(sprite->animacoes[sprite->animacao_atual], delta_time);
    }
}

/* ========== Geração Procedural de Sprites ========== */

/* Helper: desenha círculo preenchido */
static void desenhar_circulo(Imagem* img, int cx, int cy, int raio, uint32_t cor) {
    for (int y = -raio; y <= raio; y++) {
        for (int x = -raio; x <= raio; x++) {
            if (x*x + y*y <= raio*raio) {
                imagem_set_pixel(img, cx + x, cy + y, cor);
            }
        }
    }
}

/* Helper: desenha elipse */
static void desenhar_elipse(Imagem* img, int cx, int cy, int rx, int ry, uint32_t cor) {
    for (int y = -ry; y <= ry; y++) {
        for (int x = -rx; x <= rx; x++) {
            float nx = (float)x / rx;
            float ny = (float)y / ry;
            if (nx*nx + ny*ny <= 1.0f) {
                imagem_set_pixel(img, cx + x, cy + y, cor);
            }
        }
    }
}

/* Gera sprite da Larissa (bruxa protagonista) */
Imagem* gerar_sprite_bruxa(int frame, bool atacando) {
    Imagem* img = imagem_criar(64, 64);
    if (!img) return NULL;
    
    /* Cores da Larissa */
    uint32_t COR_PELE = 0xE8C4A0;       /* Pele clara */
    uint32_t COR_CABELO = 0x1A1A1A;     /* Cabelo preto */
    uint32_t COR_OLHOS = 0xC4964A;      /* Olhos cor de mel */
    uint32_t COR_VESTIDO = 0x2D0A3D;    /* Vestido roxo escuro */
    uint32_t COR_CAPA = 0x1A0027;       /* Capa roxa mais escura */
    uint32_t COR_DETALHE = 0x6B2D8C;    /* Detalhes roxos */
    uint32_t TRANSPARENTE = 0xFF00FF;   /* Magenta = transparente */
    
    /* Preencher com transparente */
    for (int y = 0; y < 64; y++) {
        for (int x = 0; x < 64; x++) {
            imagem_set_pixel(img, x, y, TRANSPARENTE);
        }
    }
    
    /* Animação de balanço */
    int offset_x = (int)(sinf(frame * 0.5f) * 2);
    int offset_corpo = (int)(sinf(frame * 0.8f) * 1);
    
    /* Capa (atrás) */
    for (int y = 20; y < 60; y++) {
        int largura_capa = 10 + (y - 20) / 3;
        for (int x = 32 - largura_capa; x < 32 + largura_capa; x++) {
            if (x >= 0 && x < 64) {
                imagem_set_pixel(img, x, y, COR_CAPA);
            }
        }
    }
    
    /* Vestido/corpo */
    for (int y = 25; y < 58; y++) {
        int largura = 6 + (y - 25) / 4;
        for (int x = 32 - largura; x < 32 + largura + offset_corpo; x++) {
            if (x >= 5 && x < 59) {
                imagem_set_pixel(img, x, y, COR_VESTIDO);
            }
        }
    }
    
    /* Detalhes do vestido */
    for (int y = 30; y < 55; y += 5) {
        for (int x = 28; x < 36; x++) {
            imagem_set_pixel(img, x, y, COR_DETALHE);
        }
    }
    
    /* Cabelo longo preto */
    desenhar_elipse(img, 32 + offset_x, 12, 10, 8, COR_CABELO);
    for (int y = 12; y < 40; y++) {
        /* Mechas de cabelo dos lados */
        for (int x = 20; x < 25; x++) {
            imagem_set_pixel(img, x + offset_x, y, COR_CABELO);
        }
        for (int x = 39; x < 44; x++) {
            imagem_set_pixel(img, x + offset_x, y, COR_CABELO);
        }
    }
    
    /* Cabeça/rosto */
    desenhar_elipse(img, 32 + offset_x, 15, 8, 10, COR_PELE);
    
    /* Olhos cor de mel */
    desenhar_circulo(img, 28 + offset_x, 14, 2, COR_OLHOS);
    desenhar_circulo(img, 36 + offset_x, 14, 2, COR_OLHOS);
    /* Pupilas */
    imagem_set_pixel(img, 28 + offset_x, 14, 0x000000);
    imagem_set_pixel(img, 36 + offset_x, 14, 0x000000);
    
    /* Boca */
    if (atacando) {
        /* Boca aberta ao atacar */
        for (int x = 30; x < 35; x++) {
            imagem_set_pixel(img, x + offset_x, 20, 0x8B0000);
        }
    } else {
        /* Sorriso sutil */
        imagem_set_pixel(img, 30 + offset_x, 19, 0x8B4040);
        imagem_set_pixel(img, 31 + offset_x, 20, 0x8B4040);
        imagem_set_pixel(img, 32 + offset_x, 20, 0x8B4040);
        imagem_set_pixel(img, 33 + offset_x, 20, 0x8B4040);
        imagem_set_pixel(img, 34 + offset_x, 19, 0x8B4040);
    }
    
    /* Braços */
    if (atacando) {
        /* Braços levantados */
        for (int i = 0; i < 10; i++) {
            imagem_set_pixel(img, 20 + i, 28 - i/2, COR_PELE);
            imagem_set_pixel(img, 21 + i, 28 - i/2, COR_PELE);
            imagem_set_pixel(img, 44 - i, 28 - i/2, COR_PELE);
            imagem_set_pixel(img, 43 - i, 28 - i/2, COR_PELE);
        }
    } else {
        /* Braços abaixados */
        for (int y = 28; y < 40; y++) {
            imagem_set_pixel(img, 23, y, COR_PELE);
            imagem_set_pixel(img, 24, y, COR_PELE);
            imagem_set_pixel(img, 40, y, COR_PELE);
            imagem_set_pixel(img, 41, y, COR_PELE);
        }
    }
    
    return img;
}




/* Gera sprite de projétil baseado no tipo */
Imagem* gerar_sprite_projetil(int tipo, int frame) {
    if (tipo == 1) { 
        /* Flecha (Crossbow) */
        Imagem* img = imagem_criar(32, 32);
        if (!img) return NULL;
        uint32_t TRANSPARENTE = 0xFF00FF;
        for(int i=0; i<32*32; i++) img->pixels[i] = TRANSPARENTE;
        
        /* Corpo da flecha (verde brilhante para visibilidade) */
        for(int y=14; y<=18; y++) {
            for(int x=8; x<24; x++) {
                imagem_set_pixel(img, x, y, 0x00FF00);
            }
        }
        return img;
    }
    else if (tipo == 2) {
        /* Fogo (Phoenix) - Vermelho/Laranja */
        Imagem* img = imagem_criar(32, 32);
        if (!img) return NULL;
        uint32_t TRANSPARENTE = 0xFF00FF;
        for(int i=0; i<32*32; i++) img->pixels[i] = TRANSPARENTE;
        
        int raio = 12 + (int)(sinf(frame * 0.8f) * 2);
        desenhar_circulo(img, 16, 16, raio, 0xFF4500);
        desenhar_circulo(img, 16, 16, raio/2, 0xFFFF00);
        return img;
    }
    
    /* Padrão: Bola de Energia (Staff) */
    Imagem* img = imagem_criar(32, 32);
    if (!img) return NULL;
    
    uint32_t TRANSPARENTE = 0xFF00FF;
    
    /* Preencher com transparente */
    for (int y = 0; y < 32; y++) {
        for (int x = 0; x < 32; x++) {
            imagem_set_pixel(img, x, y, TRANSPARENTE);
        }
    }
    
    /* Animação pulsante */
    float pulso = 1.0f + 0.2f * sinf(frame * 1.5f);
    int raio = (int)(10 * pulso);
    
    /* Cor baseada no tipo */
    uint32_t cor_nucleo = 0xFFFFFF;
    uint32_t cor_borda = 0xC080FF; /* Roxo padrão */
    
    if (tipo == 3) cor_borda = 0x00FF00; /* Blaster Verde */
    if (tipo == 4) cor_borda = 0xFFD700; /* Wand Gold */
    
    /* Núcleo branco */
    desenhar_circulo(img, 16, 16, raio/3, cor_nucleo);
    
    /* Camada interna */
    for (int y = 0; y < 32; y++) {
        for (int x = 0; x < 32; x++) {
            int dx = x - 16;
            int dy = y - 16;
            float dist = sqrtf(dx*dx + dy*dy);
            if (dist < raio && dist > raio/3) {
                float intensidade = 1.0f - (dist / raio);
                /* Misturar cor borda com nucleo? Simplificado: */
                uint8_t r = (uint8_t)(((cor_borda >> 16) & 0xFF) * intensidade);
                uint8_t g = (uint8_t)(((cor_borda >> 8) & 0xFF) * intensidade);
                uint8_t b = (uint8_t)((cor_borda & 0xFF) * intensidade);
                imagem_set_pixel(img, x, y, (r << 16) | (g << 8) | b);
            }
        }
    }
    
    return img;
}

/* Gera sprite da arma (cabeça de demônio) em primeira pessoa */
Imagem* gerar_sprite_arma_cabeca_demonio(bool disparando) {
    Imagem* img = imagem_criar(256, 256);
    if (!img) return NULL;
    
    uint32_t COR_DEMONIO = 0x8B0000;      /* Vermelho escuro */
    uint32_t COR_CHIFRE = 0x2B2B2B;       /* Chifres escuros */
    uint32_t COR_OLHOS = 0x00FF00;        /* Olhos verdes brilhantes */
    uint32_t COR_MAGIA = 0xC080FF;        /* Energia roxa */
    uint32_t COR_MAO = 0xE8C4A0;          /* Mão da Larissa */
    uint32_t TRANSPARENTE = 0xFF00FF;
    
    /* Preencher com transparente */
    for (int y = 0; y < 256; y++) {
        for (int x = 0; x < 256; x++) {
            imagem_set_pixel(img, x, y, TRANSPARENTE);
        }
    }
    
    /* Posição da arma (centralizada na parte inferior) */
    int base_x = 128;
    int base_y = 180;
    
    /* Mão segurando */
    desenhar_elipse(img, base_x - 30, base_y + 40, 20, 15, COR_MAO);
    desenhar_elipse(img, base_x + 30, base_y + 40, 20, 15, COR_MAO);
    
    /* Cabeça de demônio */
    desenhar_elipse(img, base_x, base_y, 50, 40, COR_DEMONIO);
    
    /* Chifres */
    for (int i = 0; i < 40; i++) {
        int x1 = base_x - 35 - i/3;
        int y1 = base_y - 30 - i;
        int x2 = base_x + 35 + i/3;
        int y2 = base_y - 30 - i;
        desenhar_circulo(img, x1, y1, 5 - i/10, COR_CHIFRE);
        desenhar_circulo(img, x2, y2, 5 - i/10, COR_CHIFRE);
    }
    
    /* Olhos */
    desenhar_circulo(img, base_x - 20, base_y - 10, 10, 0x000000);
    desenhar_circulo(img, base_x + 20, base_y - 10, 10, 0x000000);
    desenhar_circulo(img, base_x - 20, base_y - 10, 6, COR_OLHOS);
    desenhar_circulo(img, base_x + 20, base_y - 10, 6, COR_OLHOS);
    
    /* Boca */
    desenhar_elipse(img, base_x, base_y + 20, 25, 10, 0x000000);
    /* Dentes */
    for (int i = 0; i < 6; i++) {
        int x = base_x - 20 + i * 8;
        imagem_set_pixel(img, x, base_y + 18, 0xFFFFFF);
        imagem_set_pixel(img, x, base_y + 19, 0xFFFFFF);
        imagem_set_pixel(img, x, base_y + 22, 0xFFFFFF);
        imagem_set_pixel(img, x, base_y + 23, 0xFFFFFF);
    }
    
    /* Efeito de disparo */
    if (disparando) {
        /* Energia saindo da boca */
        for (int i = 0; i < 30; i++) {
            float angulo = (float)i / 30 * 3.14159f * 2;
            int raio = 15 + i/2;
            int px = base_x + (int)(cosf(angulo) * raio);
            int py = base_y + 20 + (int)(sinf(angulo) * raio);
            if (px >= 0 && px < 256 && py >= 0 && py < 256) {
                desenhar_circulo(img, px, py, 3, COR_MAGIA);
            }
        }
        /* Brilho nos olhos */
        desenhar_circulo(img, base_x - 20, base_y - 10, 8, 0x80FF80);
        desenhar_circulo(img, base_x + 20, base_y - 10, 8, 0x80FF80);
    }
    
    return img;
}

/* Gera textura de parede procedural */
Imagem* gerar_textura_parede(int tipo) {
    Imagem* img = imagem_criar(64, 64);
    if (!img) return NULL;
    
    switch (tipo) {
        case 1: /* Pedra medieval */
            for (int y = 0; y < 64; y++) {
                for (int x = 0; x < 64; x++) {
                    int variacao = rand() % 30;
                    uint8_t r = 100 + variacao;
                    uint8_t g = 90 + variacao;
                    uint8_t b = 80 + variacao;
                    /* Linhas de argamassa */
                    if (y % 16 < 2 || x % 32 < 2) {
                        r -= 30; g -= 30; b -= 30;
                    }
                    imagem_set_pixel(img, x, y, (r << 16) | (g << 8) | b);
                }
            }
            break;
            
        case 2: /* Tijolo vermelho */
            for (int y = 0; y < 64; y++) {
                for (int x = 0; x < 64; x++) {
                    int variacao = rand() % 20;
                    int row = y / 8;
                    int col = (x + (row % 2) * 16) / 32;
                    uint8_t r = 140 + variacao + (col * 10) % 30;
                    uint8_t g = 50 + variacao;
                    uint8_t b = 40 + variacao;
                    /* Argamassa */
                    if (y % 8 < 1 || (x + (row % 2) * 16) % 32 < 2) {
                        r = 80; g = 80; b = 70;
                    }
                    imagem_set_pixel(img, x, y, (r << 16) | (g << 8) | b);
                }
            }
            break;
            
        case 3: /* Madeira Escura */
            for (int y = 0; y < 64; y++) {
                for (int x = 0; x < 64; x++) {
                    float grao = sinf(y * 0.5f + x * 0.1f) * 20;
                    int variacao = rand() % 15;
                    uint8_t r = (uint8_t)(80 + grao + variacao);
                    uint8_t g = (uint8_t)(50 + grao/2 + variacao);
                    uint8_t b = (uint8_t)(20 + variacao);
                    if ((x % 16) == 0) { r-=20; g-=20; b-=20; } // Tabuas
                    imagem_set_pixel(img, x, y, (r << 16) | (g << 8) | b);
                }
            }
            break;

        case 4: /* Metal Tecnologico */
            for (int y = 0; y < 64; y++) {
                for (int x = 0; x < 64; x++) {
                     uint8_t c = 100 + rand()%20;
                     if (x < 4 || x > 60 || y < 4 || y > 60) c = 160; // Borda
                     if ((x+y)%16 < 2) c = 200; // Listras
                     imagem_set_pixel(img, x, y, (c << 16) | (c << 8) | c);
                }
            }
            break;

        case 5: /* Slime/Acido (borda de piscina) */
             for (int y = 0; y < 64; y++) {
                for (int x = 0; x < 64; x++) {
                     uint8_t r = 20;
                     uint8_t g = 100 + rand()%50;
                     uint8_t b = 20;
                     // Textura liquida
                     float onda = sinf(x*0.2f + y*0.2f)*0.5f + 0.5f;
                     g = (uint8_t)(g * (0.8f + onda*0.2f));
                     imagem_set_pixel(img, x, y, (r << 16) | (g << 8) | b);
                }
            }
            break;
            
        case 6: /* Porta (Metal Riscado) */
             for (int y = 0; y < 64; y++) {
                for (int x = 0; x < 64; x++) {
                     uint8_t c = 140;
                     if (abs(x-32) < 2) c = 80; // Fenda no meio
                     if (x < 2 || x > 62 || y < 2 || y > 62) c = 100; // Moldura
                     imagem_set_pixel(img, x, y, (c << 16) | (c << 8) | c);
                }
            }
            break;
            
        case 7: /* Parede Carne/Infernal */
            for (int y = 0; y < 64; y++) {
                for (int x = 0; x < 64; x++) {
                     int v = rand()%40;
                     uint8_t r = 160 + v;
                     uint8_t g = 20 + v/2;
                     uint8_t b = 20 + v/2;
                     if ((x*y)%23 < 5) { r=100; g=0; b=0; } // Poros
                     imagem_set_pixel(img, x, y, (r << 16) | (g << 8) | b);
                }
            }
            break;
            
        case 8: /* Parede Ouro/Rico */
            for (int y = 0; y < 64; y++) {
                for (int x = 0; x < 64; x++) {
                     int v = rand()%30;
                     uint8_t r = 200 + v;
                     uint8_t g = 180 + v;
                     uint8_t b = 50 + v;
                     if (x%16 < 2 || y%16 < 2) { r=255; g=255; b=100; } // Detalhes dourados
                     imagem_set_pixel(img, x, y, (r << 16) | (g << 8) | b);
                }
            }
            break;

        default: /* Padrão cinza */
            for (int y = 0; y < 64; y++) {
                for (int x = 0; x < 64; x++) {
                    int val = 80 + rand() % 40;
                    imagem_set_pixel(img, x, y, (val << 16) | (val << 8) | val);
                }
            }
    }

    
    return img;
}

/* Gera sprite de esqueleto (branco, com armadura) */
Imagem* gerar_sprite_esqueleto(int frame, EstadoEntidade estado) {
    (void)frame; (void)estado;
    static Imagem* img_skel = NULL;
    if (!img_skel) {
        img_skel = imagem_carregar_png("sprites/enemy_skeleton.png");
        if (!img_skel) {
            // Fallback: Circulo Branco com borda cinza
            img_skel = imagem_criar(64, 64);
            uint32_t TRANSPARENTE = 0xFF00FF;
            for(int i=0; i<64*64; i++) img_skel->pixels[i] = TRANSPARENTE;
            desenhar_circulo(img_skel, 32, 32, 15, 0xE0E0E0); // Cabeca
            desenhar_circulo(img_skel, 25, 25, 3, 0x000000); // Olho E
            desenhar_circulo(img_skel, 39, 25, 3, 0x000000); // Olho D
            
            // Corpo (Esqueleto simples)
            for(int y=47; y<60; y++) {
                imagem_set_pixel(img_skel, 32, y, 0xE0E0E0);
                if(y%4==0) { // Costelas
                    for(int x=28; x<=36; x++) imagem_set_pixel(img_skel, x, y, 0xE0E0E0);
                }
            }
        }
    }
    return img_skel;
}

/* Gera sprite de zumbi (verde, decomposto) */
Imagem* gerar_sprite_zumbi(int frame, EstadoEntidade estado) {
    (void)frame; (void)estado;
    static Imagem* img_zombie = NULL;
    if (!img_zombie) {
        img_zombie = imagem_carregar_png("sprites/enemy_zombie.png");
        if (!img_zombie) {
             // Fallback: Zumbi verde
             img_zombie = imagem_criar(64, 64);
             uint32_t TRANSPARENTE = 0xFF00FF;
             for(int i=0; i<64*64; i++) img_zombie->pixels[i] = TRANSPARENTE;
             
             desenhar_circulo(img_zombie, 32, 20, 12, 0x55aa55); // Cabeca verde
             desenhar_elipse(img_zombie, 32, 45, 10, 15, 0x448844); // Corpo
             desenhar_circulo(img_zombie, 28, 18, 2, 0xFF0000); // Olho vermelho
             desenhar_circulo(img_zombie, 36, 18, 2, 0xFF0000);
        }
    }
    return img_zombie; 
}

/* Gera sprite de demônio (vermelho, grande, ameaçador) */
Imagem* gerar_sprite_demonio(int frame, EstadoEntidade estado) {
    (void)frame; (void)estado;
    static Imagem* img_demon = NULL;
    if (!img_demon) {
        img_demon = imagem_carregar_png("sprites/enemy_demon.png");
        if (!img_demon) {
             // Fallback: Demonio vermelhozao
             img_demon = imagem_criar(128, 128); 
             uint32_t TRANSPARENTE = 0xFF00FF;
             for(int i=0; i<128*128; i++) img_demon->pixels[i] = TRANSPARENTE;
             
             desenhar_circulo(img_demon, 64, 50, 30, 0xAA0000); // Cabeca
             desenhar_elipse(img_demon, 64, 90, 25, 30, 0x880000); // Corpo
             
             // Chifres
             desenhar_circulo(img_demon, 45, 30, 5, 0xFFCC00);
             desenhar_circulo(img_demon, 83, 30, 5, 0xFFCC00);
             
             // Olhos
             desenhar_circulo(img_demon, 55, 50, 5, 0x00FF00);
             desenhar_circulo(img_demon, 73, 50, 5, 0x00FF00);
        }
    }
    return img_demon;
}

/* Gera sprite de mago (roxa, místico) */
Imagem* gerar_sprite_mago(int frame, EstadoEntidade estado) {
    (void)frame; (void)estado;
    static Imagem* img_ghost = NULL;
    if (!img_ghost) {
        img_ghost = imagem_carregar_png("sprites/enemy_ghost.png");
        if (!img_ghost) {
             // Fallback: Ghost/Mago azul
             img_ghost = imagem_criar(64, 64);
             uint32_t TRANSPARENTE = 0xFF00FF;
             for(int i=0; i<64*64; i++) img_ghost->pixels[i] = TRANSPARENTE;
             
             // Robe flutuante
             desenhar_elipse(img_ghost, 32, 32, 12, 18, 0x400080);
             desenhar_circulo(img_ghost, 32, 20, 8, 0x000000); // Capuz escuro
             desenhar_circulo(img_ghost, 29, 20, 2, 0xFFFF00); // Olhos brilham
             desenhar_circulo(img_ghost, 35, 20, 2, 0xFFFF00);
        }
    }
    return img_ghost;
}


/* Gera sprite estático para tipo de inimigo (fallback simples) */
Imagem* gerar_sprite_inimigo(TipoInimigo tipo) {
    switch (tipo) {
        case INIMIGO_ESQUELETO:
            return gerar_sprite_esqueleto(0, ENTIDADE_IDLE);
        case INIMIGO_ZUMBI:
            return gerar_sprite_zumbi(0, ENTIDADE_IDLE);
        case INIMIGO_DEMONIO:
            return gerar_sprite_demonio(0, ENTIDADE_IDLE);
        case INIMIGO_MAGO:
            return gerar_sprite_mago(0, ENTIDADE_IDLE);
        case INIMIGO_MEDICO:
            return gerar_sprite_medico(0);
        case INIMIGO_ENFERMEIRA:
            return gerar_sprite_enfermeira(0);
        case INIMIGO_GOLEM:
            return gerar_sprite_demonio(0, ENTIDADE_IDLE); /* Fallback to Demon visual */
        case INIMIGO_FANTASMA:
            return gerar_sprite_mago(0, ENTIDADE_IDLE); /* Fallback to Mage/Ghost visual */
        case INIMIGO_CHEFE:
            return gerar_sprite_demonio(0, ENTIDADE_IDLE); /* Fallback to Demon visual */
        default:
            return gerar_sprite_esqueleto(0, ENTIDADE_IDLE);
    }
}

/* Gera sprite de médico monstro (jaleco branco manchado de sangue) */
Imagem* gerar_sprite_medico(int frame) {
    Imagem* img = imagem_criar(64, 64);
    if (!img) return NULL;
    
    uint32_t COR_JALECO = 0xE0E0E0;       /* Jaleco branco */
    uint32_t COR_SANGUE = 0x8B0000;       /* Sangue */
    uint32_t COR_PELE_MORTA = 0x6B7355;   /* Pele pálida morta */
    uint32_t COR_OLHOS = 0xFF0000;        /* Olhos vermelhos */
    uint32_t COR_CABELO = 0x2B2B2B;       /* Cabelo escuro */
    uint32_t TRANSPARENTE = 0xFF00FF;
    
    /* Preencher com transparente */
    for (int y = 0; y < 64; y++) {
        for (int x = 0; x < 64; x++) {
            imagem_set_pixel(img, x, y, TRANSPARENTE);
        }
    }
    
    int offset = (int)(sinf(frame * 0.4f) * 2);
    
    /* Jaleco (corpo) */
    for (int y = 22; y < 58; y++) {
        int largura = 10 + (y - 22) / 4;
        for (int x = 32 - largura; x < 32 + largura; x++) {
            if (x >= 5 && x < 59) {
                imagem_set_pixel(img, x, y, COR_JALECO);
            }
        }
    }
    
    /* Manchas de sangue no jaleco */
    desenhar_circulo(img, 25, 35, 5, COR_SANGUE);
    desenhar_circulo(img, 38, 45, 4, COR_SANGUE);
    desenhar_circulo(img, 30, 50, 3, COR_SANGUE);
    
    /* Cabeça */
    desenhar_elipse(img, 32 + offset, 12, 9, 10, COR_PELE_MORTA);
    
    /* Cabelo */
    desenhar_elipse(img, 32 + offset, 6, 10, 5, COR_CABELO);
    
    /* Olhos brilhantes vermelhos */
    desenhar_circulo(img, 28 + offset, 11, 3, COR_OLHOS);
    desenhar_circulo(img, 36 + offset, 11, 3, COR_OLHOS);
    
    /* Boca aberta */
    desenhar_elipse(img, 32 + offset, 18, 4, 2, 0x000000);
    
    /* Estetoscópio */
    for (int x = 28; x < 36; x++) {
        imagem_set_pixel(img, x, 24, 0x404040);
    }
    desenhar_circulo(img, 32, 28, 3, 0x606060);
    
    /* Braços */
    for (int y = 25; y < 42; y++) {
        imagem_set_pixel(img, 18 + offset/2, y, COR_PELE_MORTA);
        imagem_set_pixel(img, 19 + offset/2, y, COR_JALECO);
        imagem_set_pixel(img, 45 - offset/2, y, COR_PELE_MORTA);
        imagem_set_pixel(img, 44 - offset/2, y, COR_JALECO);
    }
    
    /* Seringa na mão (arma) */
    for (int i = 0; i < 12; i++) {
        imagem_set_pixel(img, 16 - i, 42 + i/3, 0x80C0FF);
    }
    
    return img;
}

/* Gera sprite de enfermeira monstro (uniforme rasgado, assustador) */
Imagem* gerar_sprite_enfermeira(int frame) {
    Imagem* img = imagem_criar(64, 64);
    if (!img) return NULL;
    
    uint32_t COR_UNIFORME = 0xFFB6C1;     /* Rosa claro */
    uint32_t COR_SANGUE = 0x8B0000;       /* Sangue */
    uint32_t COR_PELE = 0xCDAA90;         /* Pele pálida */
    uint32_t COR_OLHOS = 0x000000;        /* Olhos vazios */
    uint32_t COR_CABELO = 0x1A1A1A;       /* Cabelo preto */
    uint32_t COR_TOUCA = 0xFFFFFF;        /* Touca branca */
    uint32_t TRANSPARENTE = 0xFF00FF;
    
    /* Preencher com transparente */
    for (int y = 0; y < 64; y++) {
        for (int x = 0; x < 64; x++) {
            imagem_set_pixel(img, x, y, TRANSPARENTE);
        }
    }
    
    int offset = (int)(sinf(frame * 0.5f) * 2);
    
    /* Cabelo longo */
    for (int y = 8; y < 35; y++) {
        for (int x = 22; x < 26; x++) {
            imagem_set_pixel(img, x + offset, y, COR_CABELO);
        }
        for (int x = 38; x < 42; x++) {
            imagem_set_pixel(img, x + offset, y, COR_CABELO);
        }
    }
    
    /* Uniforme (vestido) */
    for (int y = 22; y < 58; y++) {
        int largura = 8 + (y - 22) / 3;
        for (int x = 32 - largura; x < 32 + largura; x++) {
            if (x >= 5 && x < 59) {
                imagem_set_pixel(img, x, y, COR_UNIFORME);
            }
        }
    }
    
    /* Manchas de sangue */
    desenhar_circulo(img, 28, 32, 4, COR_SANGUE);
    desenhar_circulo(img, 36, 48, 5, COR_SANGUE);
    
    /* Cabeça */
    desenhar_elipse(img, 32 + offset, 12, 8, 9, COR_PELE);
    
    /* Touca de enfermeira */
    for (int x = 24; x < 40; x++) {
        for (int y = 2; y < 7; y++) {
            imagem_set_pixel(img, x + offset, y, COR_TOUCA);
        }
    }
    /* Cruz vermelha na touca */
    for (int i = -2; i <= 2; i++) {
        imagem_set_pixel(img, 32 + offset, 4 + i, 0xFF0000);
        imagem_set_pixel(img, 32 + i + offset, 4, 0xFF0000);
    }
    
    /* Olhos vazios/assustadores */
    desenhar_circulo(img, 28 + offset, 11, 3, 0xFFFFFF);
    desenhar_circulo(img, 36 + offset, 11, 3, 0xFFFFFF);
    imagem_set_pixel(img, 28 + offset, 11, COR_OLHOS);
    imagem_set_pixel(img, 36 + offset, 11, COR_OLHOS);
    
    /* Sorriso sinistro */
    for (int x = 28; x < 36; x++) {
        imagem_set_pixel(img, x + offset, 17, 0x400000);
    }
    
    /* Braços com luvas */
    for (int y = 25; y < 40; y++) {
        imagem_set_pixel(img, 20 + offset/2, y, COR_PELE);
        imagem_set_pixel(img, 21 + offset/2, y, COR_UNIFORME);
        imagem_set_pixel(img, 43 - offset/2, y, COR_PELE);
        imagem_set_pixel(img, 42 - offset/2, y, COR_UNIFORME);
    }
    
    return img;
}

/* Gera sprite de explosão mágica */
Imagem* gerar_sprite_explosao(int frame) {
    Imagem* img = imagem_criar(64, 64);
    if (!img) return NULL;
    
    uint32_t TRANSPARENTE = 0xFF00FF;
    
    /* Preencher com transparente */
    for (int y = 0; y < 64; y++) {
        for (int x = 0; x < 64; x++) {
            imagem_set_pixel(img, x, y, TRANSPARENTE);
        }
    }
    
    /* Animação de expansão */
    float progresso = (float)frame / 10.0f;
    int raio_max = (int)(30 * progresso);
    
    /* Camadas de explosão */
    for (int y = 0; y < 64; y++) {
        for (int x = 0; x < 64; x++) {
            int dx = x - 32;
            int dy = y - 32;
            float dist = sqrtf(dx*dx + dy*dy);
            
            if (dist < raio_max) {
                float intensidade = 1.0f - (dist / raio_max);
                /* Cor roxa para branco no centro */
                uint8_t r = (uint8_t)(200 + 55 * intensidade);
                uint8_t g = (uint8_t)(50 + 100 * intensidade);
                uint8_t b = (uint8_t)(255);
                imagem_set_pixel(img, x, y, (r << 16) | (g << 8) | b);
            }
        }
    }
    
    /* Partículas */
    for (int i = 0; i < 12; i++) {
        float angulo = i * (3.14159f / 6);
        int px = 32 + (int)(cosf(angulo) * raio_max * 0.8f);
        int py = 32 + (int)(sinf(angulo) * raio_max * 0.8f);
        if (px >= 0 && px < 64 && py >= 0 && py < 64) {
            desenhar_circulo(img, px, py, 3, 0xFFFFFF);
        }
    }
    
    return img;
}

