#include "Game.h"
#include <iostream>

Game::Game() 
    : window(nullptr), renderer(nullptr), background(nullptr), 
      character(nullptr), font(nullptr), isRunning(false), 
      currentDialogueIndex(0) {
}

Game::~Game() {
    Cleanup();
}

bool Game::Initialize() {
    // 初始化SDL
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::cerr << "SDL初始化失败: " << SDL_GetError() << std::endl;
        return false;
    }
    
    // 创建窗口
    window = SDL_CreateWindow("Galgame Demo", 1280, 720, SDL_WINDOW_RESIZABLE);
    if (!window) {
        std::cerr << "窗口创建失败: " << SDL_GetError() << std::endl;
        return false;
    }
    
    // 创建渲染器
    renderer = SDL_CreateRenderer(window, nullptr);
    if (!renderer) {
        std::cerr << "渲染器创建失败: " << SDL_GetError() << std::endl;
        return false;
    }
    
    // // 初始化SDL_image
    // if (IMG_Init(IMG_INIT_PNG) == 0) {
    //     std::cerr << "SDL_image初始化失败: " << IMG_GetError() << std::endl;
    //     return false;
    // }
    
    // 初始化SDL_ttf
    if (!TTF_Init()) {
        std::cerr << "SDL_ttf初始化失败: " << std::endl;
        return false;
    }
    
    LoadResources();
    isRunning = true;
    
    return true;
}

void Game::LoadResources() {
    // 加载背景图片
    background = IMG_LoadTexture(renderer, "assets/backgrounds/school.jpeg");
    if (!background) {
        std::cerr << "无法加载背景图片: " << std::endl;
    }
    
    // 加载角色立绘
    character = IMG_LoadTexture(renderer, "assets/characters/heroine.png");
    if (!character) {
        std::cerr << "无法加载角色图片: "  << std::endl;
    }
    
    // 加载字体
    font = TTF_OpenFont("assets/fonts/simhei.ttf", 24);
    if (!font) {
        std::cerr << "无法加载字体: " << std::endl;
    }
    
    // 初始化对话
    dialogues = {
        "你好，我是这个学校的新生。",
        "很高兴认识你！",
        "今天天气真好啊，要不要一起去散步？",
        "当然可以！我很乐意。"
    };
    
    characterNames = {
        "主角",
        "女主角",
        "主角", 
        "女主角"
    };
}

void Game::Run() {
    while (isRunning) {
        ProcessEvents();
        Update();
        Render();
        SDL_Delay(16); // 约60FPS
    }
}

void Game::ProcessEvents() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        switch (event.type) {
            case SDL_EVENT_QUIT:
                isRunning = false;
                break;
                
            case SDL_EVENT_KEY_DOWN:
                if (event.key.key == SDLK_ESCAPE) {
                    isRunning = false;
                } else if (event.key.key == SDLK_SPACE || 
                          event.key.key == SDLK_RETURN) {
                    // 空格或回车键推进对话
                    currentDialogueIndex++;
                    if (currentDialogueIndex >= dialogues.size()) {
                        currentDialogueIndex = 0; // 循环对话
                    }
                }
                break;
                
            case SDL_EVENT_MOUSE_BUTTON_DOWN:
                // 鼠标点击推进对话
                currentDialogueIndex++;
                if (currentDialogueIndex >= dialogues.size()) {
                    currentDialogueIndex = 0;
                }
                break;
        }
    }
}

void Game::Update() {
    // 更新游戏逻辑
}

void Game::Render() {
    // 清除屏幕
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);
    
    // 渲染背景
    if (background) {
        SDL_RenderTexture(renderer, background, nullptr, nullptr);
    }
    
    // 渲染角色立绘
    if (character) {
        SDL_FRect charRect = {400, 100, 480, 720};
        SDL_RenderTexture(renderer, character, nullptr, &charRect);
    }
    
    // 渲染对话框
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 200);
    SDL_FRect dialogRect = {50, 450, 1180, 200};
    SDL_RenderFillRect(renderer, &dialogRect);
    
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderRect(renderer, &dialogRect);
    
    // 渲染角色名称
    if (font && currentDialogueIndex < characterNames.size()) {
        SDL_Color textColor = {255, 255, 255, 255};
        SDL_Surface* nameSurface = TTF_RenderText_Solid(
            font, characterNames[currentDialogueIndex].c_str(), characterNames[currentDialogueIndex].length(),textColor);
        
        if (nameSurface) {
            SDL_Texture* nameTexture = SDL_CreateTextureFromSurface(renderer, nameSurface);
            SDL_FRect nameRect = {80, 420, static_cast<float>(nameSurface->w), static_cast<float>(nameSurface->h)};
            SDL_RenderTexture(renderer, nameTexture, nullptr, &nameRect);
            
            SDL_DestroySurface(nameSurface);
            SDL_DestroyTexture(nameTexture);
        }
    }
    
    // 渲染对话文本
    if (font && currentDialogueIndex < dialogues.size()) {
        SDL_Color textColor = {255, 255, 255, 255};
        SDL_Surface* textSurface = TTF_RenderText_Blended_Wrapped(
            font, dialogues[currentDialogueIndex].c_str(), dialogues[currentDialogueIndex].length(),textColor, 1100);
        
        if (textSurface) {
            SDL_Texture* textTexture = SDL_CreateTextureFromSurface(renderer, textSurface);
            SDL_FRect textRect = {80, 480, static_cast<float>(textSurface->w), static_cast<float>(textSurface->h)};
            SDL_RenderTexture(renderer, textTexture, nullptr, &textRect);
            
            SDL_DestroySurface(textSurface);
            SDL_DestroyTexture(textTexture);
        }
    }
    
    // 显示渲染结果
    SDL_RenderPresent(renderer);
}

void Game::Cleanup() {
    if (character) SDL_DestroyTexture(character);
    if (background) SDL_DestroyTexture(background);
    if (font) TTF_CloseFont(font);
    if (renderer) SDL_DestroyRenderer(renderer);
    if (window) SDL_DestroyWindow(window);
    
    TTF_Quit();
    // IMG_Quit();
    SDL_Quit();
}