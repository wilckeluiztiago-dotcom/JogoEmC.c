#ifndef ENGINE_BUILD_H
#define ENGINE_BUILD_H

#include "build_types.h"
#include <SDL2/SDL.h>

/* Setup e Carga */
void build_init(void);
void build_load_map_test(build_map_t* map);

/* Renderização */
void build_render(SDL_Renderer* renderer, build_map_t* map, vec2_t cam_pos, fixed_t cam_ang, fixed_t cam_z);

#endif /* ENGINE_BUILD_H */
