#include <SDL2/SDL.h>
#include <SDL2/SDL_events.h>
#include <SDL2/SDL_mouse.h>
#include <SDL2/SDL_rect.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_stdinc.h>
#include <algorithm>
#include <iostream>
#include <memory>
#include <vector>
#ifdef _WIN32
#include <windows.h> // for `SetProcessDPIAware()`
#endif

#include "imgui/backends/imgui_impl_sdl2.h"
#include "imgui/backends/imgui_impl_sdlrenderer2.h"
#include "imgui/imgui.h"

// My stuff
#include "objects.hpp"

#if !SDL_VERSION_ATLEAST(2, 0, 17)
#error This backend requires SDL 2.0.17+ because of SDL_RenderGeometry() function
#endif

using namespace std;

void cleanup(Game& game);
void draw(ImGuiIO imgui_io, Game& game);

Game game;

int main(int, char **) {
    // Setup SDL
#ifdef _WIN32
    ::SetProcessDPIAware();
#endif
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER | SDL_INIT_GAMECONTROLLER) !=
        0) {
        printf("Error: %s\n", SDL_GetError());
        return 1;
    }
    // From 2.0.18: Enable native IME.
#ifdef SDL_HINT_IME_SHOW_UI
    SDL_SetHint(SDL_HINT_IME_SHOW_UI, "1");
#endif

    // Create window with SDL_Renderer graphics context
    game.main_scale = ImGui_ImplSDL2_GetContentScaleForDisplay(0);

    SDL_WindowFlags window_flags =
        (SDL_WindowFlags)(SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI); game.window = SDL_CreateWindow( "Dear ImGui SDL2+SDL_Renderer example", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        (int)(960 * game.main_scale), (int)(540 * game.main_scale),
        window_flags
    );

    if (game.window == nullptr) {
        printf("Error: SDL_CreateWindow(): %s\n", SDL_GetError());
        return 1;
    }
    game.renderer = SDL_CreateRenderer(
        game.window, -1, SDL_RENDERER_PRESENTVSYNC | SDL_RENDERER_ACCELERATED);
    if (game.renderer == nullptr) {
        SDL_Log("Error creating SDL_Renderer!");
        return 1;
    }
    // SDL_RendererInfo info;
    // SDL_GetRendererInfo(renderer, &info);
    // SDL_Log("Current SDL_Renderer: %s", info.name);

    // Setup Dear ImGui context

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    ImGuiIO &io = ImGui::GetIO();
    (void)io;
    io.ConfigFlags |=
        ImGuiConfigFlags_NavEnableKeyboard; // Enable Keyboard Controls
    io.ConfigFlags |=
        ImGuiConfigFlags_NavEnableGamepad; // Enable Gamepad Controls

    ImGui::StyleColorsLight();

    // Setup scaling
    ImGuiStyle &style = ImGui::GetStyle();
    style.ScaleAllSizes(game.main_scale);

    style.FontScaleDpi = game.main_scale;

    ImGui_ImplSDL2_InitForSDLRenderer(game.window, game.renderer);
    ImGui_ImplSDLRenderer2_Init(game.renderer);

    vector<SelectableVertex> selectable_vertecies;
    selectable_vertecies.push_back(SelectableVertex(10.f));
    selectable_vertecies.push_back(SelectableVertex(10.f));
    selectable_vertecies.push_back(SelectableVertex(10.f));
    selectable_vertecies.push_back(SelectableVertex(10.f));

    selectable_vertecies[0].position.x = 50.0f;
    selectable_vertecies[0].position.y = 50.0f;

    selectable_vertecies[1].position.x = 50.0f;
    selectable_vertecies[1].position.y = 50.0f * 2;

    selectable_vertecies[2].position.x = 50.0f * 2;
    selectable_vertecies[2].position.y = 50.0f * 2;

    selectable_vertecies[3].position.x = 50.0f;
    selectable_vertecies[3].position.y = 50.0f;

    std::unique_ptr<Selectable> selectable = std::make_unique<Selectable>((Uint8)4, selectable_vertecies);

    game.objs.push_back(std::move(selectable));

    int mouse_x, mouse_y;
    Uint32 mouse_button;
    bool done = false;
    while (!done) {
        SDL_Event event = game.event;
        while (SDL_PollEvent(&event)) {
            ImGui_ImplSDL2_ProcessEvent(&event);
            if (event.type == SDL_QUIT)
                done = true;
            if (event.type == SDL_WINDOWEVENT &&
                event.window.event == SDL_WINDOWEVENT_CLOSE &&
                event.window.windowID == SDL_GetWindowID(game.window))
                done = true;
            if (event.type == SDL_MOUSEMOTION   ||
                event.type == SDL_MOUSEBUTTONUP ||
                event.type == SDL_MOUSEBUTTONDOWN)
            {
                cout << "mouse:" << endl;
                mouse_button = SDL_GetMouseState(&mouse_x, &mouse_y);

                cout << "  "
                     << "x: " << mouse_x << ", "
                     << "y: " << mouse_y << endl
                     << "  "
                     << "button: " << mouse_button << endl
                     << endl;
            }
        }
        if (SDL_GetWindowFlags(game.window) & SDL_WINDOW_MINIMIZED) {
            SDL_Delay(10);
            continue;
        }
        draw(io, game);
    }
    cleanup(game);
    return 0;
}

void draw(ImGuiIO imgui_io, Game& game) {
    // Start the Dear ImGui frame
    ImGui_ImplSDLRenderer2_NewFrame();
    ImGui_ImplSDL2_NewFrame();
    ImGui::NewFrame();

    //////////////////////////////////////////////
    // In order for me to show a ImGUI window,  //
    // I need to draw the UI stuff affter       //
    // calling `ImGui::NewFrame();`, and before //
    // calling `ImGUI::Render();`               //
    //////////////////////////////////////////////

    ImGui::Render();

    // This is for the game viewport
    SDL_RenderSetScale(game.renderer, imgui_io.DisplayFramebufferScale.x,
                       imgui_io.DisplayFramebufferScale.y);
    SDL_SetRenderDrawColor(game.renderer, (Uint8)(0.6f * 255),
                           (Uint8)(0.3f * 255), (Uint8)(0.6f * 255),
                           (Uint8)(1.f * 255));
    SDL_RenderClear(game.renderer);

    game.objs[0]->draw(game.renderer);
    game.objs[0]->vertecies[0].select_area.draw(game.renderer);

    ImGui_ImplSDLRenderer2_RenderDrawData(ImGui::GetDrawData(), game.renderer);
    SDL_RenderPresent(game.renderer);
}

void cleanup(Game& game) {
    cout << "cleaning stuff" << endl;

    ImGui_ImplSDLRenderer2_Shutdown();
    ImGui_ImplSDL2_Shutdown();
    ImGui::DestroyContext();

    SDL_DestroyRenderer(game.renderer);
    SDL_DestroyWindow(game.window);
    SDL_Quit();
}
