#include "imgui/backends/imgui_impl_sdl2.h"
#include "imgui/backends/imgui_impl_sdlrenderer2.h"
#include "imgui/imgui.h"
#include "mathfu/glsl_mappings.h"
#include "objects.hpp"

#include <SDL2/SDL.h>
#include <SDL2/SDL_events.h>
#include <SDL2/SDL_mouse.h>
#include <SDL2/SDL_rect.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_stdinc.h>
#include <iostream>
#include <vector>

using mathfu::mat3;
using mathfu::vec3;

void SelectArea::draw(SDL_Renderer* renderer) {
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 128);
    SDL_RenderDrawRectF(renderer, rect);
}
void Object::draw(SDL_Renderer* renderer) {
    std::cerr << "This is a template object, so, calling this function is useless.\nExiting with error code 1" << std::endl;
}

void Selectable::draw(SDL_Renderer* renderer) {
    std::cout << vertecies.size() - 1 << std::endl;
    for (unsigned int i = 0; i <= vertecies.size() - 2; i++) {
        SDL_SetRenderDrawColor(
                renderer,
                ((Uint8) (i / (vertecies.size() - 2)) * 255), 
                0, 
                0, 
                255);
        SDL_RenderDrawLineF(
                renderer,
                vertecies[i].position.x, vertecies[i].position.y,
                vertecies[i + 1].position.y, vertecies[i + 1].position.y);
    }
}
