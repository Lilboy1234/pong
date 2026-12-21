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
rectangle rect;
circle circ;
TTF_Font* roboto = NULL;

void init() {
  //toggleResizableWindow();
  color bg = (color){5,5,5,255};
  setBackgroundColor(bg);
  rect = (rectangle){100,wH-100,100,100};
  circ = (circle){300,100,50};
  roboto = openFont("src/fonts/font.ttf", 20.0f);
  if (roboto == NULL) {
    SDL_LogError(SDL_LOG_CATEGORY_ERROR, "openFont has returned NULL | error from SDL : %s", SDL_GetError());
  }
  //butno.printString();
}

int jumpcount = 0;

float sxRect = 0;
float syRect = 10;
float sxCirc = 0;
float syCirc = 0;

void jump() {
  if (rect.y >= wH-rect.h) {
    syRect = -15.0f;
    jumpcount++;
  }
}

void update(float dt) {
  float step = dt*60.0f;
  if (isKeyDown(SDL_SCANCODE_S)) { syRect += step; }
  if (isKeyDown(SDL_SCANCODE_A)) { sxRect -= 2.0f*step; }
  if (isKeyDown(SDL_SCANCODE_D)) { sxRect += 2.0f*step; }
  if (isKeyDown(SDL_SCANCODE_UP)) { syCirc -= step; }
  if (isKeyDown(SDL_SCANCODE_DOWN)) { syCirc += step; }
  if (isKeyDown(SDL_SCANCODE_LEFT)) { sxCirc -= step; }
  if (isKeyDown(SDL_SCANCODE_RIGHT)) { sxCirc += step; }
  float fric = powf(0.9f, step);
  if (rect.y < wH-rect.h) {
    syRect += step/4.0f;
  }
  sxRect *= fric;
  syCirc *= fric;
  sxCirc *= fric;
  rect.x += sxRect * step;
  rect.y += syRect * step;
  circ.cx += sxCirc * step;
  circ.cy += syCirc * step;
  if (rect.x < 0) {
    rect.x = 0;
  }else if (rect.x+rect.w > wW) {
    rect.x = wW-rect.w;
  }
  if (rect.y < 0) {
    rect.y = 0;
    if (syRect < 0) { syRect = 0; }
  }else if (rect.y+rect.h > wH) {
    rect.y = wH-rect.h;
    syRect = 0;
  }
  if (circ.cx < circ.radius) {
    circ.cx = circ.radius;
  }else if (circ.cx+circ.radius > wW) {
    circ.cx = wW-circ.radius;
  }
  if (circ.cy < circ.radius) {
    circ.cy = circ.radius;
  }else if (circ.cy+circ.radius > wH) {
    circ.cy = wH-circ.radius;
  }
}

void draw(float dt) {
  color rectColor = (color){255,255,255,255};
  drawRectangleRec(rect, rectColor);
  drawCircle(circ, rectColor);
  drawText(roboto,std::to_string(jumpcount),wW-100,10,rectColor);
  //butno.flip();
  //drawText(roboto,std::to_string(butno.getValue()),200,100,rectColor);
  float fps = 1.0f/dt;
  drawText(roboto,"fps : " + std::to_string(fps),0,0,rectColor);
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
      if (event.type == SDL_EVENT_KEY_DOWN && !event.key.repeat) {
        if (event.key.scancode == SDL_SCANCODE_SPACE) {
            jump();
        }
      }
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

