#ifndef SW_ENEMY_H
#define SW_ENEMY_H

#include "game_types.h"
#include "engine_build.h"

void sw_enemy_update(GameState* state, build_map_t* map, float delta_time);
void sw_enemy_spawn_gibs(GameState* state, fixed_t x, fixed_t y, fixed_t z);

#endif /* SW_ENEMY_H */
