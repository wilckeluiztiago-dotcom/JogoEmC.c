#include "../include/sw_enemy.h"
#include <stdio.h>
#include <stdlib.h>

void sw_enemy_spawn_gibs(GameState* state, fixed_t x, fixed_t y, fixed_t z) {
    /* Spawnar pedaços de carne (Gibs) com física */
    if (state->num_entities + 3 >= MAX_SPRITES) return;
    
    for (int i = 0; i < 3; i++) {
        GameEntity* gib = &state->entities[state->num_entities++];
        gib->ai_state = AI_GIBBED;
        gib->bounce_factor = 0.5f;
        gib->gravity = INT2FIX(1);
        gib->vel_z = INT2FIX(2 + (rand() % 3)); /* Voa pra cima espalhando */
        /* Setar posição para x,y,z */
    }
    printf("SPLAT!! Enemy gibbed at position.\n");
}

void sw_enemy_update(GameState* state, build_map_t* map, float delta_time) {
    (void)map;
    (void)delta_time;
    
    for (int i = 0; i < state->num_entities; i++) {
        GameEntity* ent = &state->entities[i];
        
        if (!ent->is_enemy) continue;
        if (ent->ai_state == AI_GIBBED || ent->health <= 0) continue;
        
        /* State Machine Simples */
        switch (ent->ai_state) {
            case AI_IDLE:
                /* Look for player */
                /* Se ver jogador -> CHASE */
                /* Se ouvir barulho (alert_status > 0) -> LOOK around */
                break;
                
            case AI_CHASE:
                /* Move towards target */
                break;
                
            case AI_PAIN:
                ent->state_timer -= delta_time;
                if (ent->state_timer <= 0) ent->ai_state = AI_CHASE;
                break;
                
            default: break;
        }
        
        /* Checar Morte / Gibs */
        if (ent->health <= 0) {
            if (ent->health < -50 || ent->dmg_type == DT_EXPLOSIVE) {
                sw_enemy_spawn_gibs(state, 0, 0, 0); /* Assumir coords da entidade */
                ent->ai_state = AI_GIBBED;
            } else {
                ent->ai_state = AI_DYING;
                printf("Enemy died.\n");
            }
        }
    }
}
