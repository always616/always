#include <SDL3/SDL.h>
#include <iostream>
#include <cmath>

const int SCREEN_WIDTH = 800;
const int SCREEN_HEIGHT = 600;
const int BOX_SIZE = 50;
const float MOVE_SPEED = 0.1f; // 移动速度因子

int main(int argc, char* argv[]) {
    // 閸掓繂顫愰崠鏈L
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::cerr << "SDL閸掓繂顫愰崠鏍с亼鐠愶拷: " << SDL_GetError() << std::endl;
        return 1;
    }

    // 閸掓稑缂撶粣妤€褰�
    SDL_Window* window = SDL_CreateWindow("閺傜懓娼＄粔璇插З濠曟梻銇� - SDL3",
                                         SCREEN_WIDTH, SCREEN_HEIGHT,
                                         SDL_WINDOW_RESIZABLE);
    if (!window) {
        std::cerr << "缁愭褰涢崚娑樼紦婢惰精瑙�: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return 1;
    }

    // 閸掓稑缂撳〒鍙夌厠閸ｏ拷
    SDL_Renderer* renderer = SDL_CreateRenderer(window, NULL);
    if (!renderer) {
        std::cerr << "濞撳弶鐓嬮崳銊ュ灡瀵ゅ搫銇戠拹锟�: " << SDL_GetError() << std::endl;
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    // 閺傜懓娼￠崚婵嗩潗娴ｅ秶鐤�
    SDL_FRect box = {SCREEN_WIDTH / 2.0f - BOX_SIZE / 2.0f, 
                     SCREEN_HEIGHT / 2.0f - BOX_SIZE / 2.0f, 
                     BOX_SIZE, BOX_SIZE};
    
    // 閻╊喗鐖ｆ担宥囩枂
    float targetX = box.x;
    float targetY = box.y;
    
    // 娑撹鎯婇悳顖涚垼韫囷拷
    bool quit = false;
    SDL_Event e;
    
    // 娑撹鎯婇悳锟�
    while (!quit) {
        // 婢跺嫮鎮婃禍瀣╂
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_EVENT_QUIT) {
                quit = true;
            }
            // 婢跺嫮鎮婃Η鐘崇垼閻愮懓鍤�
            else if (e.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
                if (e.button.button == SDL_BUTTON_LEFT) {
                    targetX = e.button.x - BOX_SIZE / 2.0f;
                    targetY = e.button.y - BOX_SIZE / 2.0f;
                }
            }
            // 婢跺嫮鎮婄粣妤€褰涙禍瀣╂
            else if (e.type == SDL_EVENT_WINDOW_RESIZED) {
                // 婵″倹鐏夐棁鈧憰渚婄礉閸欘垯浜掗崷銊ㄧ箹闁插苯顦╅悶鍡欑崶閸欙絽銇囩亸蹇撳綁閸栵拷
            }
        }
        
        // 楠炶櫕绮︾粔璇插З閺傜懓娼￠崚鎵窗閺嶅洣缍呯純锟�
        if (box.x != targetX || box.y != targetY) {
            // 鐠侊紕鐣昏ぐ鎾冲娴ｅ秶鐤嗘稉搴ｆ窗閺嶅洣缍呯純顔炬畱鐠烘繄顬�
            float dx = targetX - box.x;
            float dy = targetY - box.y;
            
            // 婵″倹鐏夌捄婵堫瀲瀵板牆鐨敍宀€娲块幒銉啎缂冾喖鍩岄惄顔界垼娴ｅ秶鐤�
            if (std::abs(dx) < 0.5f && std::abs(dy) < 0.5f) {
                box.x = targetX;
                box.y = targetY;
            } else {
                // 娴ｈ法鏁ょ痪鎸庘偓褎褰冮崐鐓庨挬濠婃垹些閸旓拷
                box.x += dx * MOVE_SPEED;
                box.y += dy * MOVE_SPEED;
            }
        }
        
        // 濞撳懎鐫�
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        
        // 缂佹ê鍩楅弬鐟版健
        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
        SDL_RenderFillRect(renderer, &box);
        
        // 閺囧瓨鏌婄仦蹇撶
        SDL_RenderPresent(renderer);
        
        // 缁嬪秴浜曞鎯扮箿娴犮儲甯堕崚璺烘姎閻滐拷
        SDL_Delay(16); // 缁撅拷60FPS
    }
    
    // 濞撳懐鎮婄挧鍕爱
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    
    return 0;
}