#include "../include/sw_physics.h"
#include <stdio.h>

/* Simulação de gravidade e física de rebote para granadas/gibs */
void sw_physics_update(GameState* state, build_map_t* map, float delta_time) {
    fixed_t gravity_force = INT2FIX((int)(9.8 * 10)); /* Exagerado para 16.16 */
    
    for (int i = 0; i < state->num_entities; i++) {
        GameEntity* ent = &state->entities[i];
        
        /* Só aplica física em projéteis ou gibs */
        if (!ent->is_projectile && ent->ai_state != AI_GIBBED) continue;
        
        /* Aplicar gravidade */
        /* Nota: Delta time deve ser convertido para fixed ou usado em float antes */
        /* Simplificando updates */
        ent->vel_z -= fix_mul(gravity_force, FLOAT2FIX(delta_time));
        
        /* Atualizar Posição (Assumindo que GameEntity tem x,y,z mapeado para engine sprite) */
        /* Por enquanto, structs separadas. Vamos assumir integração futura. */
        
        /* Simulação de Quique no Chão */
        /* Se altura < chão */
        /* ent->vel_z = -ent->vel_z * bounce_factor */
        
        if (ent->is_projectile && ent->dmg_type == DT_EXPLOSIVE) {
            /* Debug visual no console */
            // printf("Granada caindo... VelZ: %d\n", ent->vel_z);
        }
    }
}
