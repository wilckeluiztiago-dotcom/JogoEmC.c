#include "../include/sw_weapons.h"
#include <stdio.h>
#include <stdlib.h>

void sw_weapons_init(GameState* state) {
    if (!state) return;
    
    /* Inicializar Fists */
    state->weapons[WEAPON_FISTS].has_weapon = true;
    state->weapons[WEAPON_FISTS].ammo = -1; /* Infinito */
    state->weapons[WEAPON_FISTS].is_dual_wield = false;
    
    /* Inicializar Katana (Começa com ela) */
    state->weapons[WEAPON_KATANA].has_weapon = true;
    state->weapons[WEAPON_KATANA].ammo = -1;
    state->weapons[WEAPON_KATANA].is_dual_wield = false;
    
    /* Uzi */
    state->weapons[WEAPON_UZI].has_weapon = true; /* Debug: dar todas armas */
    state->weapons[WEAPON_UZI].ammo = 50;
    state->weapons[WEAPON_UZI].max_ammo = 200;
    
    state->current_weapon = WEAPON_KATANA;
}

void sw_weapons_update(GameState* state, float delta_time) {
    PlayerWeapon* curr = &state->weapons[state->current_weapon];
    
    if (curr->cooldown > 0) {
        curr->cooldown -= delta_time;
        if (curr->cooldown < 0) curr->cooldown = 0;
    }
}

void spawn_projectile(GameState* state, build_map_t* map, WeaponType type) {
    /* Lógica simplificada de spawn de projetil */
    (void)map; /* Será usado para posição */
    
    /* Encontrar slot livre */
    if (state->num_entities >= MAX_SPRITES) return;
    GameEntity* ent = &state->entities[state->num_entities++];
    
    ent->is_projectile = true;
    ent->owner_id = -1; /* Player */
    ent->gravity = INT2FIX(1); /* Padrão */
    
    if (type == WEAPON_GRENADE_LAUNCHER) {
        ent->bounce_factor = 0.7f; /* Quica bastante */
        ent->dmg_type = DT_EXPLOSIVE;
        printf("Granada lançada! (Physics active)\n");
    } else if (type == WEAPON_UZI) {
        /* Hitscan ou projetil rapido? Vamos fazer hitscan simulado */
        printf("Pew pew! (Uzi fired)\n");
        state->num_entities--; /* Não cria entidade real */
    }
}

void sw_weapons_fire_primary(GameState* state, build_map_t* map) {
    PlayerWeapon* curr = &state->weapons[state->current_weapon];
    
    if (curr->cooldown > 0) return;
    
    switch (state->current_weapon) {
        case WEAPON_KATANA:
            printf("Slash! (Standard Attack)\n");
            /* Range check melee */
            curr->cooldown = 0.5f;
            break;
            
        case WEAPON_UZI:
            if (curr->ammo > 0) {
                spawn_projectile(state, map, WEAPON_UZI);
                curr->ammo--;
                curr->cooldown = 0.1f;
                if (curr->is_dual_wield) curr->cooldown = 0.05f; /* Dobro da velocidade */
            }
            break;
            
        case WEAPON_GRENADE_LAUNCHER:
            spawn_projectile(state, map, WEAPON_GRENADE_LAUNCHER);
            curr->cooldown = 0.8f;
            break;
        
        default: break;
    }
}

void sw_weapons_fire_secondary(GameState* state, build_map_t* map) {
    PlayerWeapon* curr = &state->weapons[state->current_weapon];
    
    /* Mecânica estilo Shadow Warrior: Alt Fire */
    
    switch (state->current_weapon) {
        case WEAPON_KATANA:
            /* Ataque especial carregado ou corte horizontal */
            printf("Power Slash! (Alt Attack)\n");
            curr->cooldown = 1.0f;
            break;
            
        case WEAPON_UZI:
            /* Toggle Dual Wield se tiver 2 */
            /* Aqui simulamos o toggle */
            curr->is_dual_wield = !curr->is_dual_wield;
            printf("Dual Wield: %s\n", curr->is_dual_wield ? "ON" : "OFF");
            break;
            
        case WEAPON_GRENADE_LAUNCHER:
            /* Sticky bomb mode? */
            printf("Sticky Bomb Mode!\n");
            break;
            
        default: break;
    }
}

void sw_weapons_switch(GameState* state, WeaponType new_weapon) {
    if (new_weapon >= 0 && new_weapon < NUM_WEAPONS) {
        if (state->weapons[new_weapon].has_weapon) {
            state->current_weapon = new_weapon;
            printf("Arma trocada para: %d\n", new_weapon);
        }
    }
}
