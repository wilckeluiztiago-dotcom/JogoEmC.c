#ifndef SW_WEAPONS_H
#define SW_WEAPONS_H

#include "game_types.h"
#include "engine_build.h"

void sw_weapons_init(GameState* state);
void sw_weapons_update(GameState* state, float delta_time);
void sw_weapons_fire_primary(GameState* state, build_map_t* map);
void sw_weapons_fire_secondary(GameState* state, build_map_t* map);
void sw_weapons_switch(GameState* state, WeaponType new_weapon);

#endif /* SW_WEAPONS_H */
