#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include "defines.h"
#include <stdint.h>
#include <math.h>
#include <string>
#include <iostream>

typedef struct color{
  uint8_t r;
  uint8_t g;
  uint8_t b;
  uint8_t a;
}color;

typedef struct rectangle{
  float x;
  float y;
  float w;
  float h;
}rectangle;

typedef struct circle{
  float cx;
  float cy;
  float radius;
}circle;

SDL_Window *window;
SDL_Renderer *renderer;
TTF_TextEngine* textEngine;
bool running = false;

color bgColor = (color){0,0,0,255};

bool sdl_init(const char *name, int w, int h) {
  if (!SDL_Init(SDL_INIT_VIDEO)) {
    SDL_LogError(SDL_LOG_CATEGORY_ERROR, "SDL_Init(SDL_INIT_VIDEO) has returned false | error from SDL : %s", SDL_GetError());
    return false;
  }
  window = SDL_CreateWindow(name,w,h,0);
  if (!window || window == NULL) {
    SDL_LogError(SDL_LOG_CATEGORY_ERROR, "SDL_CreateWindow has returned false or NULL | error from SDL : %s", SDL_GetError());
    SDL_Quit();
    return false;
  }
  renderer = SDL_CreateRenderer(window, NULL);
  if (!renderer || renderer == NULL) {
    SDL_LogError(SDL_LOG_CATEGORY_ERROR, "SDL_CreateRenderer has returned false or NULL | error from SDL : %s", SDL_GetError());
    SDL_DestroyWindow(window);
    SDL_Quit();
    return false;
  }
  if (!SDL_SetRenderVSync(renderer, 1)) {
    SDL_LogError(SDL_LOG_CATEGORY_ERROR,"SDL_SetRenderVSync(renderer, 1) has returned false | error from SDL : %s", SDL_GetError());
    SDL_DestroyWindow(window);
    SDL_DestroyRenderer(renderer);
    SDL_Quit();
    return false;
  } 
  TTF_Init();
  textEngine = TTF_CreateRendererTextEngine(renderer);
  //TTF_Font* font = TTF_OpenFont("assets/font.ttf", 32.0f);
  running = true;
  return true;
}

void toggleResizableWindow(void) {
  bool isResizable = (SDL_GetWindowFlags(window) & SDL_WINDOW_RESIZABLE) != 0;
  SDL_SetWindowResizable(window, !isResizable);
  if (isResizable) {
    SDL_SetWindowSize(window, wW, wH);
  }
}

void sdl_exit() {
  TTF_DestroyRendererTextEngine(textEngine);
  TTF_Quit();
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();
}

void setBackgroundColor(color c) {
  bgColor = c;
}

void drawRectangle(int x, int y, int w, int h, color c) {
  SDL_FRect rec = {(float)x,(float)y,(float)w,(float)h};
  SDL_SetRenderDrawColor(renderer, c.r, c.g, c.b, c.a);
  SDL_RenderFillRect(renderer, &rec);
}

void drawRectangleRec(rectangle rec, color c) {
  SDL_FRect frec = {rec.x, rec.y, rec.w, rec.h};
  SDL_SetRenderDrawColor(renderer, c.r, c.g, c.b, c.a);
  SDL_RenderFillRect(renderer, &frec);
}

void drawCircle(circle circ, color c) {
    const int segments = 48;
    SDL_Vertex vertices[segments+1];
    int indices[segments * 3];

    SDL_FColor fcol = { c.r / 255.0f, c.g / 255.0f, c.b / 255.0f, c.a / 255.0f };

    vertices[0] = (SDL_Vertex){ { circ.cx, circ.cy }, fcol, { 0.0f, 0.0f } };

    for (int i = 0; i < segments; i++) {
        float angle = (2.0f * (float)M_PI * i) / segments;
        vertices[i + 1] = (SDL_Vertex){
            { circ.cx + cosf(angle) * circ.radius, circ.cy + sinf(angle) * circ.radius },
            fcol,
            { 0.0f, 0.0f }
        };

        indices[i * 3 + 0] = 0;
        indices[i * 3 + 1] = i + 1;
        indices[i * 3 + 2] = (i + 1 == segments) ? 1 : (i + 2);
    }
    SDL_RenderGeometry(renderer, NULL, vertices, segments + 1, indices, segments * 3);
}

void drawText(TTF_Font* font, const std::string& str, float x, float y, color c) {
  if (!font) return;
  TTF_Text* textObj = TTF_CreateText(textEngine, font, str.c_str(), 0);
  if (!textObj) return;
  TTF_SetTextColor(textObj, c.r, c.g, c.b, c.a);
  TTF_DrawRendererText(textObj, x, y);
  TTF_DestroyText(textObj); 
}

void drawTextCentered(TTF_Font* font, const std::string& str, float centerX, float y, color c) {
  if (!font) return;
  TTF_Text* textObj = TTF_CreateText(textEngine, font, str.c_str(), 0);
  if (!textObj) return;

  int textW = 0, textH = 0;
  TTF_GetTextSize(textObj, &textW, &textH);

  TTF_SetTextColor(textObj, c.r, c.g, c.b, c.a);
  TTF_DrawRendererText(textObj, floorf(centerX - textW / 2.0f), floorf(y));
  TTF_DestroyText(textObj);
}


bool isKeyDown(SDL_Scancode key) {
    const bool *state = SDL_GetKeyboardState(NULL);
    return state[key];
}

TTF_Font* openFont(const std::string& path, float size) {
  TTF_Font* font = TTF_OpenFont(path.c_str(),size);
  if (!font) {
    SDL_LogError(SDL_LOG_CATEGORY_ERROR, "TTF_OpenFont has returned false | error from SDL : %s", SDL_GetError());
    return NULL;
  }
  return font;
}

/*                  */
/* actual code here */
/*     vvv          */

/*class butnojake{
private:
  bool butnojakevalue = true;
  std::string string = "but noooo jake";
public:
  bool flip() { butnojakevalue = !butnojakevalue; return butnojakevalue; }
  bool getValue() { return butnojakevalue; }
  bool conor() { butnojakevalue = true; return butnojakevalue; }
  std::string getString() { return string; }
  void printString() { std::cout << string << "\n"; }
};*/

// put global variables here for every function
//butnojake butno;
rectangle player1;
rectangle player2;
circle pong;
uint8_t state = 1; // 1 : ^> 2: V> 3: <V 4: <^
TTF_Font* roboto = NULL;
unsigned int player1score = 0;
unsigned int player2score = 0;

void init() {
  //toggleResizableWindow();
  color bg = (color){5,5,5,255};
  setBackgroundColor(bg);
  player1 = (rectangle){20,wH/2-50,20,100};
  player2 = (rectangle){wW-40,wH/2-50,20,100};
  pong = (circle){wW/2,wH/2,25};
  roboto = openFont("src/fonts/font.ttf", 20.0f);
  if (roboto == NULL) {
    SDL_LogError(SDL_LOG_CATEGORY_ERROR, "openFont has returned NULL | error from SDL : %s", SDL_GetError());
  }
  //butno.printString();
}

void update(float dt) {
  float step = dt*60.0f;
  float speed = 7.0f;
  if (isKeyDown(SDL_SCANCODE_W)) { player1.y -= speed * step; }
  if (isKeyDown(SDL_SCANCODE_S)) { player1.y += speed * step; }
  if (isKeyDown(SDL_SCANCODE_UP)) { player2.y -= speed * step; }
  if (isKeyDown(SDL_SCANCODE_DOWN)) { player2.y += speed * step; }
  if (player1.y < 0) {
    player1.y = 0;
  }else if (player1.y > wH-player2.h) {
    player1.y = wH-player2.h;
  }
  if (player2.y < 0) {
    player2.y = 0;
  }else if (player2.y > wH-player2.h) {
    player2.y = wH-player2.h;
  }
  if (pong.cx < 0) {
    pong = (circle){wW/2,wH/2,25};
    state = 2;
    player2score++;
  }
  if (pong.cx > wW) {
    pong = (circle){wW/2,wH/2,25};
    state = 3;
    player1score++;
  }
  if (pong.cy < pong.radius) {
    switch (state) {
      case 1: state = 2; break;
      case 4: state = 3; break;
      default: state = 2; break; 
    }
  }
  if (pong.cy > wH-pong.radius) {
    switch (state) {
      case 2: state = 1; break;
      case 3: state = 4; break;
      default: state = 1; break;
    }
  }
  if (pong.cx-pong.radius < player1.x+player1.w && pong.cy+pong.radius >= player1.y && pong.cy-pong.radius <= player1.y+player1.h) {
    switch(state) {
      case 3: state = 2; break;
      case 4: state = 1; break;
      default: state = 2; break;
    }
  }
  if (pong.cx+pong.radius > player2.x && pong.cy+pong.radius >= player2.y && pong.cy-pong.radius <= player2.y+player2.h) {
    switch(state) {
      case 1: state = 4; break;
      case 2: state = 3; break;
      default: state = 4; break;
    }
  }
  // 1 : ^> 2: V> 3: <V 4: <^
  switch (state) {
    case 1: pong.cx += speed*step; pong.cy -= speed*step; break;
    case 2: pong.cx += speed*step; pong.cy += speed*step; break;
    case 3: pong.cx -= speed*step; pong.cy += speed*step; break;
    case 4: pong.cx -= speed*step; pong.cy -= speed*step; break;
    default: pong.cx += speed*step; pong.cy -= speed*step; break;
  } 
}

void draw(float dt) {
  color rectColor = (color){255,255,255,255};
  drawRectangleRec(player1, rectColor);
  drawRectangleRec(player2, rectColor);
  drawCircle(pong, rectColor);
  //butno.flip();
  //drawText(roboto,std::to_string(butno.getValue()),200,100,rectColor);
  float fps = 1.0f/dt;
  drawText(roboto,"fps : " + std::to_string((int)fps),10,10,rectColor);
  std::string str = std::to_string(player1score)+":"+std::to_string(player2score);
  drawText(roboto,str,wW/2-(int)(strlen(str.c_str())*7.5),10,rectColor);
}

/*        ^^^       */
/* actual code here */
/*                  */

float dt = 0.0f;

int main(void) {
  bool success = sdl_init(wT, wW, wH);
  if (!success) { return 1; }
  init();

  Uint64 lastTime = SDL_GetTicksNS();

  while (running) {
    Uint64 now = SDL_GetTicksNS();
    dt = (float)(now - lastTime) / 1000000000.0f;
    lastTime = now;

    if (dt > 0.05f) dt = 0.05f;

    SDL_Event event;
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_EVENT_QUIT) {
        running = false;
      }
      /*if (event.type == SDL_EVENT_KEY_DOWN && !event.key.repeat) {
        if (event.key.scancode == SDL_SCANCODE_SPACE) {
            jump();
        }
      }*/
    }
    update(dt);
    SDL_SetRenderDrawColor(renderer, bgColor.r, bgColor.g, bgColor.b, bgColor.a);
    SDL_RenderClear(renderer);
    draw(dt);
    SDL_RenderPresent(renderer);
  }
  sdl_exit();
  return 0;
}

