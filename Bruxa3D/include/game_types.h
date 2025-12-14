#ifndef GAME_TYPES_H
#define GAME_TYPES_H

#include "build_types.h"
#include <stdbool.h>

/* ============ Tipos de Dano ============ */
typedef enum {
    DT_GENERIC,
    DT_CUT,        /* Katana (pode causar desmembramento) */
    DT_BULLET,     /* Uzi */
    DT_EXPLOSIVE,  /* Granadas/Mísseis (Gibs garantidos) */
    DT_MAGIC,      /* Cabeça de demônio etc */
    DT_FIRE        /* Efeitos de fogo */
} DamageType;

/* ============ Estados de IA ============ */
typedef enum {
    AI_IDLE,
    AI_PATROL,
    AI_CHASE,
    AI_ATTACK_PREP, /* Carregando ataque */
    AI_ATTACKING,
    AI_PAIN,        /* Atordoado */
    AI_DYING,       /* Animação normal de morte */
    AI_GIBBED       /* Explodindo em pedaços */
} AIState;

/* ============ Entidade Estendida ============ */
/* Estende a sprite_t do motor com lógica de jogo */
typedef struct {
    /* Referência ao sprite do motor gráfico */
    int sprite_id; /* Índice no array global de sprites do engine */
    
    /* Gameplay Stats */
    int health;
    int max_health;
    bool is_enemy;
    bool is_projectile;
    bool is_player;
    
    /* IA */
    AIState ai_state;
    float state_timer;
    int target_id; /* ID da entidade alvo (geralmente jogador) */
    int alert_status; /* 0=Calm, 1=Suspicious, 2=Combat */
    
    /* Física */
    vec2_t velocity; /* Velocidade X,Y */
    fixed_t vel_z;   /* Velocidade Vertical */
    fixed_t gravity; 
    bool on_ground;
    float bounce_factor; /* 0.0 a 1.0 (para granadas) */
    
    /* Projectile Info */
    DamageType dmg_type;
    int damage_amount;
    int owner_id; /* Quem disparou */
    
} GameEntity;

/* ============ Armas ============ */
typedef enum {
    WEAPON_FISTS,
    WEAPON_KATANA,
    WEAPON_UZI,
    WEAPON_ROCKET,
    WEAPON_GRENADE_LAUNCHER,
    WEAPON_STICKY_BOMB,
    WEAPON_RAILGUN, /* Railgun estilo SW */
    WEAPON_DEMON_HEAD, /* Herança do Heretic mode hehe */
    NUM_WEAPONS
} WeaponType;

typedef struct {
    WeaponType type;
    bool has_weapon;
    int ammo;
    int max_ammo;
    
    /* Estado da arma */
    bool is_dual_wield; /* Dual Uzi mode? */
    float cooldown;
    float reload_timer;
    
    /* Animação */
    int current_frame;
    int bob_amount;
} PlayerWeapon;

typedef struct {
    GameEntity entities[MAX_SPRITES];
    int num_entities;
    
    PlayerWeapon weapons[NUM_WEAPONS];
    WeaponType current_weapon;
    
    /* Player Game State */
    fixed_t player_vel_x, player_vel_y, player_vel_z;
    bool player_swimming;
    int player_air; /* Respiração */
    
    /* Cheat Codes */
    bool god_mode;
    bool noclip;
} GameState;

#endif /* GAME_TYPES_H */
