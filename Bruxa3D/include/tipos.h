/*
 * BRUXA 3D - Jogo FPS Estilo Heretic
 * Autor: Luiz Tiago Wilcke
 * 
 * Tipos e constantes globais do jogo
 * Variáveis em português
 */

#ifndef TIPOS_H
#define TIPOS_H

#include <stdint.h>
#include <stdbool.h>

/* ========== Constantes do Jogo ========== */

#define LARGURA_TELA 800
#define ALTURA_TELA 600
#define TITULO_JOGO "Bruxa 3D (Luna) - Luiz Tiago Wilcke"

#define TAM_TILE 64
#define MAPA_LARGURA 64
#define MAPA_ALTURA 64

#define FOV 1.0472f          /* 60 graus em radianos */
#define METADE_FOV 0.5236f   /* 30 graus */
#define DISTANCIA_MAXIMA 30.0f

#define VELOCIDADE_MOVIMENTO 3.0f
#define VELOCIDADE_ROTACAO 2.5f
#define VELOCIDADE_PROJETIL 8.0f

#define VIDA_MAXIMA 100
#define MANA_MAXIMA 100
#define DANO_BOLA_ENERGIA 25

#define MAX_INIMIGOS 100
#define MAX_PROJETEIS 100
#define MAX_SPRITES 200
#define MAX_PORTAS 32
#define MAX_SWITCHES 16

/* Constantes de animação */
#define FRAMES_ANIMACAO_IDLE 4
#define FRAMES_ANIMACAO_ANDAR 8
#define FRAMES_ANIMACAO_ATACAR 4
#define FRAMES_ANIMACAO_MORRER 6
#define TEMPO_FRAME_ANIMACAO 0.1f

/* ========== Cores RGB ========== */

typedef struct {
    uint8_t r, g, b;
} Cor;

#define COR_PRETO    (Cor){0, 0, 0}
#define COR_BRANCO   (Cor){255, 255, 255}
#define COR_VERMELHO (Cor){255, 0, 0}
#define COR_VERDE    (Cor){0, 255, 0}
#define COR_AZUL     (Cor){0, 0, 255}
#define COR_ROXO     (Cor){128, 0, 255}
#define COR_MARROM   (Cor){139, 90, 43}
#define COR_CINZA    (Cor){128, 128, 128}

/* ========== Estruturas Matemáticas ========== */

typedef struct {
    float x, y;
} Vetor2D;

typedef struct {
    float x, y, z;
} Vetor3D;

/* ========== Estados do Jogo ========== */

typedef enum {
    ESTADO_MENU,
    ESTADO_JOGANDO,
    ESTADO_PAUSADO,
    ESTADO_MORTO,
    ESTADO_VITORIA
} EstadoJogo;

/* ========== Estados de Entidade ========== */

typedef enum {
    ENTIDADE_IDLE,
    ENTIDADE_ANDANDO,
    ENTIDADE_ATACANDO,
    ENTIDADE_DANO,
    ENTIDADE_MORRENDO,
    ENTIDADE_MORTO
} EstadoEntidade;

/* ========== Estados de Porta ========== */

typedef enum {
    PORTA_FECHADA,
    PORTA_ABRINDO,
    PORTA_ABERTA,
    PORTA_FECHANDO
} EstadoPorta;

/* ========== Estados de Switch ========== */

typedef enum {
    SWITCH_OFF,
    SWITCH_ON
} EstadoSwitch;

/* ========== Tipos de Inimigo ========== */

typedef enum {
    INIMIGO_ESQUELETO,
    INIMIGO_ZUMBI,
    INIMIGO_DEMONIO,
    INIMIGO_MAGO,
    INIMIGO_MEDICO,
    INIMIGO_ENFERMEIRA,
    INIMIGO_GOLEM,
    INIMIGO_FANTASMA,
    INIMIGO_CHEFE,
    NUM_TIPOS_INIMIGOS
} TipoInimigo;

/* Alias para compatibilidade */
#define INIMIGO_ZOMBIE INIMIGO_ZUMBI

/* ========== Estrutura de Sprite Animado ========== */

typedef struct {
    uint32_t* pixels;   /* Dados da imagem */
    int largura;
    int altura;
} Imagem;

typedef struct {
    Imagem* frames;     /* Array de frames */
    int num_frames;
    int frame_atual;
    float tempo_frame;
    float timer;
    bool em_loop;
} Animacao;

typedef struct {
    Animacao* animacoes[6];  /* idle, andar, atacar, dano, morrer, especial */
    int animacao_atual;
} SpriteAnimado;

/* ========== Estruturas de Entidades ========== */

typedef struct {
    Vetor2D posicao;
    float angulo;
    int vida;
    int mana;
    bool vivo;
    EstadoEntidade estado;
    SpriteAnimado* sprite;
    
    /* Head bob */
    float distancia_percorrida;
    float amplitude_bob;
    float frequencia_bob;
} Jogador;

typedef struct {
    Vetor2D posicao;
    float angulo;
    int vida;
    bool vivo;
    bool ativo;
    EstadoEntidade estado;
    TipoInimigo tipo;
    SpriteAnimado* sprite;
    
    /* IA */
    float tempo_ultimo_ataque;
    float distancia_alerta;
    float distancia_ataque;
    int dano;
    
    /* IA Heretic */
    int movedir;           /* Direção atual (0-8) */
    int movecount;         /* Contador de movimento */
    int reactiontime;      /* Tempo de reação antes de atacar */
    int threshold;         /* Limite para trocar de alvo */
    float velocidade;      /* Velocidade individual */
    int flags;             /* Flags de comportamento (MF_FLOAT, etc.) */
} Inimigo;

typedef struct {
    Vetor2D posicao;
    Vetor2D direcao;
    float velocidade;
    int dano;
    bool ativo;
    bool do_jogador;  /* true = do jogador, false = do inimigo */
    int tipo;         /* Tipo de projétil (0=normal, 1=magia, 2=boss, 3=fogo, 4=gelo) */
    SpriteAnimado* sprite;
} Projetil;

/* ========== Estrutura de Mapa ========== */

typedef struct {
    int tiles[MAPA_ALTURA][MAPA_LARGURA];
    Vetor2D spawn_jogador;
    float angulo_inicial;
    int num_inimigos;
    Inimigo* inimigos;
    
    /* Portas */
    struct Porta* portas;
    int num_portas;
    
    /* Switches */
    struct Switch* switches;
    int num_switches;
} Mapa;

typedef struct Porta {
    int x;
    int y;
    EstadoPorta estado;
    float timer;      /* Tempo restante no estado atual */
    float aberto_pct; /* 0.0 (fechada) a 1.0 (aberta) */
    bool vertical;    /* true se a porta é NS, false se EW */
    int tag;          /* Tag para associação com switches (0 = sem tag) */
    bool trancada;    /* Se precisa de switch/chave */
} Porta;

typedef struct Switch {
    int x;
    int y;
    EstadoSwitch estado;
    int target_tag;   /* Tag do alvo (porta) */
    float timer_anim;
} Switch;


/* ========== Estrutura do Jogo ========== */

typedef struct {
    EstadoJogo estado;
    Jogador jogador;
    Mapa* mapa_atual;
    
    Inimigo inimigos[MAX_INIMIGOS];
    int num_inimigos;
    
    Projetil projeteis[MAX_PROJETEIS];
    int num_projeteis;
    
    /* Z-Buffer para renderização */
    float z_buffer[LARGURA_TELA];
    
    /* Texturas carregadas */
    Imagem* texturas[16];
    
    /* Tempo */
    float delta_time;
    float tempo_total;
    
    /* Pontuação */
    int pontuacao;
    int inimigos_mortos;
} Jogo;

#endif /* TIPOS_H */
