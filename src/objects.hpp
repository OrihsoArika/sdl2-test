#ifndef OBJECTS_H
#define OBJECTS_H

#include "imgui/backends/imgui_impl_sdl2.h"
#include "mathfu/glsl_mappings.h"

#include <SDL2/SDL.h>
#include <SDL_rect.h>
#include <SDL_render.h>
#include <memory>
#include <string>
#include <vector>

using mathfu::mat3;
using mathfu::vec2;
using mathfu::vec3;

class SelectArea {
  public:
    float select_area;

    SelectArea(float select_area)
        : select_area(select_area), position(0.f, 0.f, 0.f) {
            rect->x = 0.f;
            rect->y = 0.f;
            rect->w = select_area;
            rect->h = select_area;
        };

    void draw(SDL_Renderer *renderer);
    void set_position(const vec3 pos) {
        position = pos;
        rect->x = position.x;
        rect->y = position.y;
    };

  private:
    vec3 position;
    SDL_FRect* rect;
};
class SelectableVertex {
  public:
    SelectableVertex(float select_area_size = 5.f)
        : select_area(select_area_size) {
        position = vec3(0.0f, 0.0f, 1.0f);
        select_area.set_position(position);
    };
    vec3 position;
    SelectArea select_area;
};

class Object {
  public:
    std::string name;
    vec3 position;

    Object(const Uint8 param_ID, std::vector<SelectableVertex> vertecies,
           std::string name = "no_name")
        : ID(param_ID), name(name), vertecies(vertecies) {};
    virtual ~Object() = default;
    virtual void draw(SDL_Renderer *renderer);

    std::vector<SelectableVertex> vertecies;

  private:
    Uint8 ID;
};

class Selectable : public Object {
  public:
    Selectable(const Uint8 param_ID, std::vector<SelectableVertex> vertecies,
               double select_area = 5.f, std::string name = "no_name")
        : Object(param_ID, vertecies, name) {}

    virtual void draw(SDL_Renderer *renderer);
    virtual ~Selectable() = default;
};

class Game {
  public:
    std::vector<std::unique_ptr<Object>> objs;
    float main_scale;
    SDL_Event event;
    SDL_Window *window;
    SDL_Renderer *renderer;
};
#endif // !OBJECTS_H
