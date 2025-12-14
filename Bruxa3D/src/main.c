/*
 * BRUXA 3D - Ponto de Entrada
 * Autor: Luiz Tiago Wilcke
 * 
 * Jogo FPS estilo Heretic - A bruxa Larissa
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

#include "../include/tipos.h"
#include "../include/matematica.h"
#include "../include/raycasting.h"
#include "../include/sprites.h"
#include "../include/abertura.h"
#include "../include/mapa_clinica.h"
#include "../include/estadoia.h"
#include "mapa.h"
#include "../include/armas.h"
#include "../include/items.h"
#include "../include/portas.h"
#include "../include/switches.h"
#include "../include/particulas.h"
#include "../include/iluminacao.h"
#include "../include/magias.h"
#include "../include/inventario.h"
#include "../include/audio.h"
#include "../include/savegame.h"
#include "../include/inimigos_avancados.h"
#include "../include/niveis.h"
#include "../include/niveis.h"
#include "../include/dados_mapas.h"

/* Variáveis Globais */
static SDL_Window* janela = NULL;
static SDL_Renderer* renderizador = NULL;
static SDL_Texture* textura_tela = NULL;
static uint32_t* buffer_pixels = NULL;
static Jogo jogo;
static TextoRolante* abertura = NULL;
static bool jogo_rodando = true;
static Imagem* sprite_arma = NULL;
Imagem* sprite_staff = NULL;     /* Tornado global (não static) para debug/acesso fácil */
Imagem* sprite_crossbow = NULL;
static Imagem* retrato_larissa = NULL;
static float timer_disparo = 0.0f;
static bool disparando = false;
static SistemaArmas sistema_armas;
static SistemaItems sistema_items;
static SistemaParticulas sistema_particulas;
SistemaIluminacao sistema_iluminacao;
static SistemaMagias sistema_magias;
static Inventario inventario;
static SistemaAudio sistema_audio;
static SistemaAudio sistema_audio;
static SistemaSave sistema_save;
static SistemaNiveis sistema_niveis;





/* Caminhos dos sprites */
#define SPRITE_ARMA_PATH "sprites/weapon_maos_femininas.png"
#define SPRITE_LARISSA_PATH "sprites/sprite_bruxa_1765653622110.png"

/* Inicialização SDL */
bool inicializar_sdl(void) {
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS) < 0) {
        printf("Erro SDL: %s\n", SDL_GetError());
        return false;
    }
    
    /* Inicializar SDL_image para carregar PNGs */
    if (!(IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG)) {
        printf("Aviso: SDL_image nao inicializado (%s), usando sprites procedurais\n", IMG_GetError());
    }
    
    janela = SDL_CreateWindow(TITULO_JOGO, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                              LARGURA_TELA, ALTURA_TELA, SDL_WINDOW_SHOWN);
    if (!janela) return false;
    
    renderizador = SDL_CreateRenderer(janela, -1, SDL_RENDERER_ACCELERATED);
    if (!renderizador) return false;
    
    textura_tela = SDL_CreateTexture(renderizador, SDL_PIXELFORMAT_RGB888,
                                     SDL_TEXTUREACCESS_STREAMING, LARGURA_TELA, ALTURA_TELA);
    if (!textura_tela) return false;
    
    buffer_pixels = (uint32_t*)malloc(LARGURA_TELA * ALTURA_TELA * sizeof(uint32_t));
    if (!buffer_pixels) return false;
    
    SDL_ShowCursor(SDL_DISABLE);
    SDL_SetRelativeMouseMode(SDL_TRUE);
    
    return true;
}

void finalizar_sdl(void) {
    if (buffer_pixels) free(buffer_pixels);
    if (textura_tela) SDL_DestroyTexture(textura_tela);
    if (renderizador) SDL_DestroyRenderer(renderizador);
    if (janela) SDL_DestroyWindow(janela);
    SDL_Quit();
}

/* Inicialização do Jogo */
void inicializar_jogo(void) {
    memset(&jogo, 0, sizeof(Jogo));
    
    jogo.estado = ESTADO_MENU;
    jogo.jogador.vida = VIDA_MAXIMA;
    jogo.jogador.mana = MANA_MAXIMA;
    jogo.jogador.vivo = true;
    jogo.jogador.amplitude_bob = 0.03f;
    jogo.jogador.frequencia_bob = 8.0f;
    
    /* Sistema de Niveis */
    niveis_inicializar(&sistema_niveis);
    niveis_carregar(&sistema_niveis, &jogo, NIVEL_CLINICA); // FASE 1
    
    /* Gerar sprite da arma (cabeça de demônio) - tentar carregar de arquivo */
    sprite_arma = imagem_carregar_png(SPRITE_ARMA_PATH);
    if (!sprite_arma) {
        printf("Usando sprite procedural para arma\n");
        sprite_arma = gerar_sprite_arma_cabeca_demonio(false);
    }

    /* Carregar sprites das novas armas */
    // Declarar como variáveis globais no topo do arquivo seria melhor, mas para manter o patch simples:
    extern Imagem* sprite_staff;
    extern Imagem* sprite_crossbow;
    
    sprite_staff = imagem_carregar_png("sprites/weapon_staff.png");
    if (sprite_staff) printf("Sprite Staff carregado com sucesso!\n");
    else printf("FALHA ao carregar Sprite Staff: %s\n", IMG_GetError());

    sprite_crossbow = imagem_carregar_png("sprites/weapon_crossbow.png");
    if (sprite_crossbow) printf("Sprite Crossbow carregado com sucesso!\n");
    else printf("FALHA ao carregar Sprite Crossbow: %s\n", IMG_GetError());
    
    /* Carregar retrato da Larissa */
    retrato_larissa = imagem_carregar_png(SPRITE_LARISSA_PATH);
    if (!retrato_larissa) {
        printf("Tentando carregar HUD Face novo...\n");
        retrato_larissa = imagem_carregar_png("sprites/hud_face.png");
    }
    
    /* Carregar sprites dos inimigos novos se existirem */
    // Note: A lógica atual em sprites.c usa funções geradoras. Vamos precisar
    // modificar sprites.c para aceitar sprites carregados ou carregar aqui e passar.
    // A melhor abordagem é atualizar sprites.c para carregar sob demanda ou carregar tudo aqui.
    // Pela estrutura atual, vamos apenas garantir que os arquivos existam.
    
    /* Inicializar sistemas Heretic */
    portas_inicializar(&jogo);
    switches_inicializar(&jogo);
    IA_Inicializar(&jogo);
    armas_inicializar(&sistema_armas);
    items_inicializar(&sistema_items);
    items_gerar_mapa(&sistema_items, jogo.mapa_atual);
    
    /* Inicializar novos sistemas */
    particulas_inicializar(&sistema_particulas);
    iluminacao_inicializar(&sistema_iluminacao);
    magias_inicializar(&sistema_magias);
    inventario_inicializar(&inventario);
    audio_inicializar(&sistema_audio);
    savegame_inicializar(&sistema_save);
    
    /* Criar tochas no mapa para iluminação */
    iluminacao_criar_tocha(&sistema_iluminacao, (Vetor2D){5.5f, 5.5f});
    iluminacao_criar_tocha(&sistema_iluminacao, (Vetor2D){15.5f, 5.5f});
    iluminacao_criar_tocha(&sistema_iluminacao, (Vetor2D){5.5f, 15.5f});
    iluminacao_criar_tocha(&sistema_iluminacao, (Vetor2D){15.5f, 15.5f});
    
    printf("Sistema de IA inicializado\n");
    printf("Sistema de armas inicializado: %s\n", armas_obter_nome(sistema_armas.arma_atual));
    printf("Sistema de items inicializado: %d items gerados\n", sistema_items.num_items);
    printf("Sistema de particulas inicializado\n");
    printf("Sistema de iluminacao inicializado: %d luzes\n", sistema_iluminacao.num_luzes_ativas);
    printf("Sistema de magias inicializado: %d magias\n", sistema_magias.num_magias);
    printf("Inventario inicializado\n");
    printf("Sistema de audio inicializado\n");
    printf("Sistema de save inicializado\n");
}

/* Processar Eventos */
void processar_eventos(void) {
    SDL_Event evento;
    
    while (SDL_PollEvent(&evento)) {
        if (evento.type == SDL_QUIT) jogo_rodando = false;
        
        if (evento.type == SDL_KEYDOWN) {
            if (jogo.estado == ESTADO_MENU) {
                /* ENTER ou SPACE: entra no jogo imediatamente */
                if (evento.key.keysym.sym == SDLK_RETURN || evento.key.keysym.sym == SDLK_SPACE) {
                    jogo.estado = ESTADO_JOGANDO;
                }
                if (evento.key.keysym.sym == SDLK_ESCAPE) jogo_rodando = false;
            }
            else if (jogo.estado == ESTADO_JOGANDO) {
                if (evento.key.keysym.sym == SDLK_ESCAPE) jogo.estado = ESTADO_PAUSADO;
                
                /* Sistema de armas Heretic - atirar com SPACE ou botão do mouse */
                if (evento.key.keysym.sym == SDLK_SPACE) {
                    armas_atirar(&sistema_armas, &jogo);
                    timer_disparo = 1.0f;
                    disparando = true;
                }
                
                /* Troca de armas com teclas 1-6 */
                if (evento.key.keysym.sym == SDLK_1) armas_trocar(&sistema_armas, WP_STAFF);
                if (evento.key.keysym.sym == SDLK_2) armas_trocar(&sistema_armas, WP_WAND);
                if (evento.key.keysym.sym == SDLK_3) armas_trocar(&sistema_armas, WP_CROSSBOW);
                if (evento.key.keysym.sym == SDLK_4) armas_trocar(&sistema_armas, WP_BLASTER);
                if (evento.key.keysym.sym == SDLK_5) armas_trocar(&sistema_armas, WP_PHOENIX);
                if (evento.key.keysym.sym == SDLK_6) armas_trocar(&sistema_armas, WP_MACHINEGUN);
                
                /* Interação com Portas e Switches */
                if (evento.key.keysym.sym == SDLK_e) {
                    if (!switches_tentar_interagir(&jogo)) {
                        portas_tentar_abrir(&jogo);
                    }
                }
            }
            else if (jogo.estado == ESTADO_PAUSADO) {
                if (evento.key.keysym.sym == SDLK_ESCAPE) jogo.estado = ESTADO_JOGANDO;
            }
        }
        
        /* Mouse com sensibilidade ajustada */
        if (evento.type == SDL_MOUSEMOTION && jogo.estado == ESTADO_JOGANDO) {
            float sensibilidade = 0.002f; /* Sensibilidade mais suave */
            jogo.jogador.angulo = normalizar_angulo(jogo.jogador.angulo + evento.motion.xrel * sensibilidade);
        }
    }
    
    /* Movimento contínuo */
    if (jogo.estado == ESTADO_JOGANDO) {
        const Uint8* teclas = SDL_GetKeyboardState(NULL);
        float vel = VELOCIDADE_MOVIMENTO * jogo.delta_time;
        float vel_rotacao = 2.5f * jogo.delta_time; /* Velocidade de rotação com setas */
        Vetor2D nova_pos = jogo.jogador.posicao;
        
        /* Rotação com setas esquerda/direita (alternativa ao mouse) */
        if (teclas[SDL_SCANCODE_LEFT]) {
            jogo.jogador.angulo = normalizar_angulo(jogo.jogador.angulo - vel_rotacao);
        }
        if (teclas[SDL_SCANCODE_RIGHT]) {
            jogo.jogador.angulo = normalizar_angulo(jogo.jogador.angulo + vel_rotacao);
        }
        
        /* Movimento WASD */
        if (teclas[SDL_SCANCODE_W] || teclas[SDL_SCANCODE_UP]) {
            nova_pos.x += cosf(jogo.jogador.angulo) * vel;
            nova_pos.y += sinf(jogo.jogador.angulo) * vel;
        }
        if (teclas[SDL_SCANCODE_S] || teclas[SDL_SCANCODE_DOWN]) {
            nova_pos.x -= cosf(jogo.jogador.angulo) * vel;
            nova_pos.y -= sinf(jogo.jogador.angulo) * vel;
        }
        if (teclas[SDL_SCANCODE_A]) {
            nova_pos.x += cosf(jogo.jogador.angulo - PI/2) * vel;
            nova_pos.y += sinf(jogo.jogador.angulo - PI/2) * vel;
        }
        if (teclas[SDL_SCANCODE_D]) {
            nova_pos.x += cosf(jogo.jogador.angulo + PI/2) * vel;
            nova_pos.y += sinf(jogo.jogador.angulo + PI/2) * vel;
        }
        
        if (!mapa_verificar_colisao(jogo.mapa_atual, nova_pos.x, nova_pos.y, 0.3f)) {
            jogo.jogador.distancia_percorrida += vetor2d_distancia(jogo.jogador.posicao, nova_pos);
            jogo.jogador.posicao = nova_pos;
        }
    }
}

/* Atualizar Lógica */
void atualizar_jogo(float delta_time) {
    jogo.delta_time = delta_time;
    jogo.tempo_total += delta_time;
    
    if (jogo.estado == ESTADO_MENU && abertura)
        texto_rolante_atualizar(abertura, delta_time);
    
    if (jogo.estado == ESTADO_JOGANDO) {
        /* Regenerar mana */
        if (jogo.jogador.mana < MANA_MAXIMA)
            jogo.jogador.mana += (int)(10 * delta_time);
        
        /* IA dos inimigos - Sistema Heretic */
        for (int i = 0; i < jogo.num_inimigos; i++) {
            Inimigo* ini = &jogo.inimigos[i];
            if (!ini->vivo) continue;
            
            /* Usar sistema de IA do Heretic */
            IA_Atualizar(ini, &jogo, delta_time);
        }
        
        /* Atualizar portas */
        portas_atualizar(&jogo, delta_time);
        switches_atualizar(&jogo, delta_time);
        
        /* Atualizar sistema de armas */
        armas_atualizar(&sistema_armas, &jogo, delta_time);
        
        /* Atualizar sistema de items */
        items_atualizar(&sistema_items, &jogo, &sistema_armas, delta_time);
        
        /* Atualizar novos sistemas */
        particulas_atualizar(&sistema_particulas, delta_time);
        iluminacao_atualizar(&sistema_iluminacao, delta_time);
        magias_atualizar(&sistema_magias, &jogo, delta_time);
        magias_atualizar(&sistema_magias, &jogo, delta_time);
        savegame_atualizar(&sistema_save, delta_time);
        niveis_atualizar(&sistema_niveis, &jogo, delta_time);
        
        /* Projéteis */
        for (int i = 0; i < jogo.num_projeteis; i++) {
            Projetil* p = &jogo.projeteis[i];
            if (!p->ativo) continue;
            
            p->posicao.x += p->direcao.x * p->velocidade * delta_time;
            p->posicao.y += p->direcao.y * p->velocidade * delta_time;
            
            if (mapa_e_parede(jogo.mapa_atual, (int)p->posicao.x, (int)p->posicao.y)) {
                p->ativo = false;
                continue;
            }
            
            if (p->do_jogador) {
                for (int j = 0; j < jogo.num_inimigos; j++) {
                    Inimigo* ini = &jogo.inimigos[j];
                    if (!ini->vivo) continue;
                    if (vetor2d_distancia(p->posicao, ini->posicao) < 0.5f) {
                        ini->vida -= p->dano;
                        p->ativo = false;
                        if (ini->vida <= 0) {
                            ini->vivo = false;
                            jogo.inimigos_mortos++;
                            jogo.pontuacao += 100;
                        }
                        break;
                    }
                }
            } else {
                /* Projétil do inimigo acertando jogador */
                if (vetor2d_distancia(p->posicao, jogo.jogador.posicao) < 0.5f) {
                    /* GOD MODE: Dano desativado */
                    /*
                    jogo.jogador.vida -= p->dano;
                    if (jogo.jogador.vida <= 0) {
                        jogo.jogador.vivo = false;
                        jogo.estado = ESTADO_MORTO;
                    }
                    */
                    p->ativo = false; /* Projétil some ao acertar */
                }
            }
        }
        
        if (jogo.inimigos_mortos >= jogo.num_inimigos) jogo.estado = ESTADO_VITORIA;
    }
}

/* Renderizar */
void renderizar(void) {
    if (jogo.estado == ESTADO_MENU && abertura) {
        texto_rolante_renderizar(abertura, buffer_pixels, LARGURA_TELA, ALTURA_TELA);
    } else {
        renderizar_piso_teto(&jogo, buffer_pixels);
        renderizar_paredes(&jogo, buffer_pixels);
        items_renderizar(&sistema_items, &jogo, buffer_pixels);
        renderizar_sprites(&jogo, buffer_pixels);
        
        /* Renderizar arma */
        if (jogo.estado == ESTADO_JOGANDO) {
            Imagem* sprite_atual = sprite_arma;
            
            // Selecionar sprite da arma atual
            if (sistema_armas.arma_atual == WP_STAFF) {
                if (sprite_staff) sprite_atual = sprite_staff;
            } else if (sistema_armas.arma_atual == WP_CROSSBOW) {
                if (sprite_crossbow) sprite_atual = sprite_crossbow;
            }
            
            if (sprite_atual) {
                int arma_largura = 512; // Aumentar para ter mais presença
                int arma_altura = 512;
                
                // Posicionar na direita (destro) e na parte inferior
                int arma_x = LARGURA_TELA / 2 - arma_largura / 2 + 150;
                int arma_y = ALTURA_TELA - arma_altura + 100; // Esconder a base do sprite 
                
                float bob = sinf(jogo.jogador.distancia_percorrida * 6.0f) * 5.0f;
                arma_x += (int)(cosf(jogo.jogador.distancia_percorrida * 6.0f) * 3.0f);
                arma_y += (int)bob;
                
                if (timer_disparo > 0) {
                    arma_y += (int)(timer_disparo * 20); // Recuo
                    timer_disparo -= jogo.delta_time * 5;
                    if (timer_disparo < 0) timer_disparo = 0;
                }
                
                for (int y = 0; y < arma_altura; y++) {
                    for (int x = 0; x < arma_largura; x++) {
                        int px = arma_x + x;
                        int py = arma_y + y;
                        if (px >= 0 && px < LARGURA_TELA && py >= 0 && py < ALTURA_TELA) {
                            int src_x = x * sprite_atual->largura / arma_largura;
                            int src_y = y * sprite_atual->altura / arma_altura;
                            if (src_x >= 0 && src_x < sprite_atual->largura &&
                                src_y >= 0 && src_y < sprite_atual->altura) {
                                uint32_t cor = sprite_atual->pixels[src_y * sprite_atual->largura + src_x];
                                // Transparência (0 ou magenta)
                                if (cor != 0 && cor != 0xFF00FF && cor != 0x00FF00FF) {
                                    buffer_pixels[py * LARGURA_TELA + px] = cor;
                                }
                            }
                        }
                    }
                }
            }
        }
        
        /* HUD - Retrato da Larissa */
        if (retrato_larissa && jogo.estado == ESTADO_JOGANDO) {
            int ret_tamanho = 64;
            int ret_x = 10;
            int ret_y = ALTURA_TELA - ret_tamanho - 10;
            
            for (int y = -2; y < ret_tamanho + 2; y++) {
                for (int x = -2; x < ret_tamanho + 2; x++) {
                    int px = ret_x + x;
                    int py = ret_y + y;
                    if (px >= 0 && px < LARGURA_TELA && py >= 0 && py < ALTURA_TELA) {
                        if (x < 0 || x >= ret_tamanho || y < 0 || y >= ret_tamanho) {
                            buffer_pixels[py * LARGURA_TELA + px] = 0x806000;
                        }
                    }
                }
            }
            
            for (int y = 0; y < ret_tamanho && y < retrato_larissa->altura; y++) {
                for (int x = 0; x < ret_tamanho && x < retrato_larissa->largura; x++) {
                    int src_x = x * retrato_larissa->largura / ret_tamanho;
                    int src_y = y * retrato_larissa->altura / ret_tamanho;
                    int px = ret_x + x;
                    int py = ret_y + y;
                    if (px >= 0 && px < LARGURA_TELA && py >= 0 && py < ALTURA_TELA) {
                        uint32_t cor = retrato_larissa->pixels[src_y * retrato_larissa->largura + src_x];
                        /* Verificar Alpha (0 = transparente) e Magenta */
                        if (cor != 0xFF00FF && cor != 0x00FF00FF) {
                            buffer_pixels[py * LARGURA_TELA + px] = cor;
                        }
                    }
                }
            }
            
            /* Barras de vida e mana */
            int barra_x = ret_x + ret_tamanho + 10;
            int barra_y = ALTURA_TELA - 50;
            int barra_largura = 150;
            int barra_altura = 15;
            float vida_pct = (float)jogo.jogador.vida / VIDA_MAXIMA;
            
            for (int y = 0; y < barra_altura; y++) {
                for (int x = 0; x < barra_largura; x++) {
                    buffer_pixels[(barra_y + y) * LARGURA_TELA + barra_x + x] = 0x400000;
                }
            }
            for (int y = 0; y < barra_altura; y++) {
                for (int x = 0; x < (int)(barra_largura * vida_pct); x++) {
                    buffer_pixels[(barra_y + y) * LARGURA_TELA + barra_x + x] = 0xFF0000;
                }
            }
            
            barra_y += barra_altura + 5;
            float mana_pct = (float)jogo.jogador.mana / MANA_MAXIMA;
            
            for (int y = 0; y < barra_altura; y++) {
                for (int x = 0; x < barra_largura; x++) {
                    buffer_pixels[(barra_y + y) * LARGURA_TELA + barra_x + x] = 0x000040;
                }
            }
            for (int y = 0; y < barra_altura; y++) {
                for (int x = 0; x < (int)(barra_largura * mana_pct); x++) {
                    buffer_pixels[(barra_y + y) * LARGURA_TELA + barra_x + x] = 0x8000FF;
                }
            }
        }
        
        /* HUD - Texto */
        char hud[64];
        sprintf(hud, "VIDA:%d MANA:%d PONTOS:%d", jogo.jogador.vida, jogo.jogador.mana, jogo.pontuacao);
        renderizar_texto(buffer_pixels, LARGURA_TELA, ALTURA_TELA, 10, 10, hud, 0xFFFFFF);
        
        if (jogo.estado == ESTADO_PAUSADO)
            renderizar_texto(buffer_pixels, LARGURA_TELA, ALTURA_TELA, 350, 290, "PAUSADO", 0xFFFF00);
        else if (jogo.estado == ESTADO_MORTO)
            renderizar_texto(buffer_pixels, LARGURA_TELA, ALTURA_TELA, 320, 290, "VOCE MORREU", 0xFF0000);
        else if (jogo.estado == ESTADO_VITORIA)
            renderizar_texto(buffer_pixels, LARGURA_TELA, ALTURA_TELA, 340, 290, "VITORIA!", 0x00FF00);
    }
    
    SDL_UpdateTexture(textura_tela, NULL, buffer_pixels, LARGURA_TELA * sizeof(uint32_t));
    SDL_RenderClear(renderizador);
    SDL_RenderCopy(renderizador, textura_tela, NULL, NULL);
    SDL_RenderPresent(renderizador);
}

/* Main */
int main(int argc, char* argv[]) {
    (void)argc; (void)argv;
    
    printf("========================================\n");
    printf("  BRUXA 3D - A Bruxa da Clinica\n");
    printf("  Protagonista: Luna\n");
    printf("  Autor: Luiz Tiago Wilcke\n");
    printf("========================================\n\n");
    printf("Controles: WASD=Mover, Mouse=Olhar, ESPACO=Atirar, E=Interagir, ESC=Pausar\n\n");
    
    srand((unsigned)time(NULL));
    
    if (!inicializar_sdl()) { printf("Erro ao inicializar SDL\n"); return 1; }
    
    inicializar_jogo();
    abertura = texto_rolante_criar();
    
    Uint32 ultimo_tempo = SDL_GetTicks();
    
    while (jogo_rodando) {
        Uint32 tempo_atual = SDL_GetTicks();
        float delta_time = (tempo_atual - ultimo_tempo) / 1000.0f;
        if (delta_time > 0.1f) delta_time = 0.1f;
        ultimo_tempo = tempo_atual;
        
        processar_eventos();
        atualizar_jogo(delta_time);
        renderizar();
        
        SDL_Delay(16);
    }
    
    if (abertura) texto_rolante_destruir(abertura);
    mapa_destruir(jogo.mapa_atual);
    for (int i = 0; i < 16; i++) if (jogo.texturas[i]) imagem_destruir(jogo.texturas[i]);
    finalizar_sdl();
    
    printf("\nObrigado por jogar! Pontuacao: %d\n", jogo.pontuacao);
    return 0;
}
