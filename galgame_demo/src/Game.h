#pragma once
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <string>
#include <vector>

class Game {
public:
    Game();
    ~Game();
    
    bool Initialize();
    void Run();
    void Cleanup();

private:
    void ProcessEvents();
    void Update();
    void Render();
    void LoadResources();
    
    SDL_Window* window;
    SDL_Renderer* renderer;
    
    // ÓÎÏ·×ÊÔ´
    SDL_Texture* background;
    SDL_Texture* character;
    TTF_Font* font;
    
    bool isRunning;
    int currentDialogueIndex;
    
    std::vector<std::string> dialogues;
    std::vector<std::string> characterNames;
};