#include "recall/StudyDatabase.hpp"

#include <SDL.h>
#include <imgui.h>
#include <backends/imgui_impl_sdl2.h>
#include <backends/imgui_impl_sdlrenderer2.h>

#include <exception>
#include <iostream>

int main(int, char**) {
  if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER) != 0) {
    std::cerr << "Could not initialize SDL: " << SDL_GetError() << '\n';
    return 1;
  }

  try {
    StudyDatabase database;

    SDL_Window* window = SDL_CreateWindow(
        "Recall", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 960, 640,
        SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI);
    if (window == nullptr) {
      throw std::runtime_error(std::string("Could not create window: ") + SDL_GetError());
    }

    SDL_Renderer* renderer =
        SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (renderer == nullptr) {
      const std::string message =
          std::string("Could not create renderer: ") + SDL_GetError();
      SDL_DestroyWindow(window);
      throw std::runtime_error(message);
    }

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::StyleColorsDark();

    if (!ImGui_ImplSDL2_InitForSDLRenderer(window, renderer)) {
      ImGui::DestroyContext();
      SDL_DestroyRenderer(renderer);
      SDL_DestroyWindow(window);
      throw std::runtime_error("Could not initialize ImGui's SDL platform backend");
    }
    if (!ImGui_ImplSDLRenderer2_Init(renderer)) {
      ImGui_ImplSDL2_Shutdown();
      ImGui::DestroyContext();
      SDL_DestroyRenderer(renderer);
      SDL_DestroyWindow(window);
      throw std::runtime_error("Could not initialize ImGui's SDL renderer backend");
    }

    bool running = true;
    while (running) {
      SDL_Event event;
      while (SDL_PollEvent(&event)) {
        ImGui_ImplSDL2_ProcessEvent(&event);
        if (event.type == SDL_QUIT) {
          running = false;
        }
      }

      ImGui_ImplSDLRenderer2_NewFrame();
      ImGui_ImplSDL2_NewFrame();
      ImGui::NewFrame();

      ImGui::SetNextWindowSize(ImVec2(440.0f, 180.0f), ImGuiCond_FirstUseEver);
      ImGui::Begin("Recall");
      ImGui::TextUnformatted("Your offline study companion");
      ImGui::Separator();
      ImGui::Text("Study decks: %d", database.GetDeckCount());
      ImGui::TextWrapped("Deck and flashcard management is the first milestone.");
      ImGui::End();

      ImGui::Render();
      SDL_SetRenderDrawColor(renderer, 24, 27, 35, 255);
      SDL_RenderClear(renderer);
      ImGui_ImplSDLRenderer2_RenderDrawData(ImGui::GetDrawData(), renderer);
      SDL_RenderPresent(renderer);
    }

    ImGui_ImplSDLRenderer2_Shutdown();
    ImGui_ImplSDL2_Shutdown();
    ImGui::DestroyContext();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
  } catch (const std::exception& error) {
    std::cerr << "Recall error: " << error.what() << '\n';
    SDL_Quit();
    return 1;
  }

  SDL_Quit();
  return 0;
}
