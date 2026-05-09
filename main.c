#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef enum { START_SCREEN, ADD_PLAYER, LIST_ALL, MATCHMAKING } AppState;

typedef struct Player {
    char name[32];
    int skill;
    bool isMatched;
    struct Player* next;
} Player;

Player* head = NULL;
AppState currentState = START_SCREEN;
bool isStarted = false;

char inputText[32] = "";
char inputSkill[10] = "";
bool enteringName = true;
bool skillError = false;
float scrollY = 0;
int winW = 0, winH = 0;

bool isNumber(const char* s) {
    if (s == NULL || *s == '\0') return false;
    int i = 0;
    if (s[0] == '-') i = 1;
    if (s[i] == '\0') return false;
    for (; s[i] != '\0'; i++) {
        if (!isdigit(s[i])) return false;
    }
    return true;
}

void addPlayer(const char* name, int skill) {
    Player* newPlayer = (Player*)malloc(sizeof(Player));
    strcpy(newPlayer->name, name);
    newPlayer->skill = skill;
    newPlayer->isMatched = false;
    newPlayer->next = NULL;
    if (head == NULL) head = newPlayer;
    else {
        Player* temp = head;
        while (temp->next != NULL) temp = temp->next;
        temp->next = newPlayer;
    }
}

Player* getSortedCopy() {
    if (!head) return NULL;
    Player* copyHead = NULL;
    Player* temp = head;
    while (temp) {
        Player* newNode = (Player*)malloc(sizeof(Player));
        strcpy(newNode->name, temp->name);
        newNode->skill = temp->skill;
        newNode->isMatched = false;
        newNode->next = copyHead;
        copyHead = newNode;
        temp = temp->next;
    }
    bool swapped;
    Player *ptr1;
    do {
        swapped = false;
        ptr1 = copyHead;
        while (ptr1 && ptr1->next != NULL) {
            if (ptr1->skill < ptr1->next->skill) {
                int ts = ptr1->skill; char tn[32];
                strcpy(tn, ptr1->name);
                ptr1->skill = ptr1->next->skill; strcpy(ptr1->name, ptr1->next->name);
                ptr1->next->skill = ts; strcpy(ptr1->next->name, tn);
                swapped = true;
            }
            ptr1 = ptr1->next;
        }
    } while (swapped);
    return copyHead;
}

void renderTextCentered(SDL_Renderer* renderer, TTF_Font* font, const char* text, float y, SDL_Color color) {
    if (!font || !text || strlen(text) == 0) return;
    SDL_Surface* surf = TTF_RenderText_Blended(font, text, 0, color);
    if (surf) {
        SDL_Texture* tex = SDL_CreateTextureFromSurface(renderer, surf);
        SDL_FRect rect = { (winW - (float)surf->w) / 2.0f, y, (float)surf->w, (float)surf->h };
        SDL_RenderTexture(renderer, tex, NULL, &rect);
        SDL_DestroyTexture(tex);
        SDL_DestroySurface(surf);
    }
}

void renderTextInViewportCentered(SDL_Renderer* renderer, TTF_Font* font, const char* text, float y, float viewW, SDL_Color color) {
    if (!font || !text || strlen(text) == 0) return;
    SDL_Surface* surf = TTF_RenderText_Blended(font, text, 0, color);
    if (surf) {
        SDL_Texture* tex = SDL_CreateTextureFromSurface(renderer, surf);
        SDL_FRect rect = { (viewW - (float)surf->w) / 2.0f, y, (float)surf->w, (float)surf->h };
        SDL_RenderTexture(renderer, tex, NULL, &rect);
        SDL_DestroyTexture(tex);
        SDL_DestroySurface(surf);
    }
}

void renderText(SDL_Renderer* renderer, TTF_Font* font, const char* text, float x, float y, SDL_Color color) {
    if (!font || !text || strlen(text) == 0) return;
    SDL_Surface* surf = TTF_RenderText_Blended(font, text, 0, color);
    if (surf) {
        SDL_Texture* tex = SDL_CreateTextureFromSurface(renderer, surf);
        SDL_FRect rect = { x, y, (float)surf->w, (float)surf->h };
        SDL_RenderTexture(renderer, tex, NULL, &rect);
        SDL_DestroyTexture(tex);
        SDL_DestroySurface(surf);
    }
}

int main(int argc, char* argv[]) {
    SDL_Init(SDL_INIT_VIDEO);
    TTF_Init();
    SDL_Window* window = SDL_CreateWindow("GLOCK GLAST v12.4", 1920, 1080, SDL_WINDOW_FULLSCREEN);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, NULL);
    SDL_GetWindowSize(window, &winW, &winH);
    TTF_Font* font = TTF_OpenFont("Minecrafter.Reg.ttf", 30);
    SDL_Color neonG = {0, 255, 0, 255}, white = {255, 255, 255, 255}, red = {255, 0, 0, 255};
    bool quit = false; SDL_Event e;

    while (!quit) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_EVENT_QUIT) quit = true;
            if (e.type == SDL_EVENT_MOUSE_WHEEL) { scrollY += e.wheel.y * 35; if (scrollY > 0) scrollY = 0; }

            if (e.type == SDL_EVENT_KEY_DOWN) {
                if (e.key.key == SDLK_ESCAPE) quit = true;

                // Numpad Desteği (Sağ taraftaki sayılar)
                if (currentState == ADD_PLAYER && !enteringName && strlen(inputSkill) < 3) {
                    if (e.key.key >= SDLK_KP_0 && e.key.key <= SDLK_KP_9) {
                        char digit[2] = { (char)('0' + (e.key.key - SDLK_KP_0)), '\0' };
                        strcat(inputSkill, digit);
                        if (atoi(inputSkill) > 150 || atoi(inputSkill) < 0) skillError = true; else skillError = false;
                    }
                }

                if (currentState == START_SCREEN && e.key.key == SDLK_RETURN) { currentState = ADD_PLAYER; isStarted = true; SDL_StartTextInput(window); }
                if (isStarted && currentState != ADD_PLAYER) {
                    if (e.key.key == SDLK_1) { currentState = ADD_PLAYER; scrollY = 0; skillError = false; SDL_StartTextInput(window); }
                    if (e.key.key == SDLK_2) { currentState = LIST_ALL; scrollY = 0; SDL_StopTextInput(window); }
                    if (e.key.key == SDLK_3) { currentState = MATCHMAKING; scrollY = 0; SDL_StopTextInput(window); }
                }

                if (currentState == ADD_PLAYER) {
                    if (e.key.key == SDLK_BACKSPACE) {
                        if (enteringName && strlen(inputText) > 0) inputText[strlen(inputText)-1] = '\0';
                        else if (!enteringName && strlen(inputSkill) > 0) {
                            inputSkill[strlen(inputSkill)-1] = '\0';
                            if (strlen(inputSkill) == 0 || (isNumber(inputSkill) && atoi(inputSkill) <= 150 && atoi(inputSkill) >= 0)) skillError = false;
                        }
                    }
                    if (e.key.key == SDLK_RETURN) {
                        if (enteringName && strlen(inputText) > 0) {
                            enteringName = false;
                        } else if (!enteringName && strlen(inputSkill) > 0) {
                            if (isNumber(inputSkill)) {
                                int sVal = atoi(inputSkill);
                                if (sVal > 150 || sVal < 0) skillError = true;
                                else {
                                    addPlayer(inputText, sVal);
                                    enteringName = true; skillError = false;
                                    strcpy(inputText, ""); strcpy(inputSkill, "");
                                    currentState = LIST_ALL; SDL_StopTextInput(window);
                                }
                            } else { skillError = true; }
                        }
                    }
                }
            }

            if (e.type == SDL_EVENT_TEXT_INPUT && currentState == ADD_PLAYER) {
                if (enteringName) strcat(inputText, e.text.text);
                else if (isdigit(e.text.text[0]) && strlen(inputSkill) < 3) {
                    strcat(inputSkill, e.text.text);
                    if (atoi(inputSkill) > 150 || atoi(inputSkill) < 0) skillError = true;
                    else skillError = false;
                } else if (!isdigit(e.text.text[0])) {
                    skillError = true; // Sayı dışında bir şey girilirse hata ver
                }
            }
        }

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255); SDL_RenderClear(renderer);
        SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
        SDL_FRect mainBorder = { winW*0.1f, winH*0.1f, winW*0.8f, winH*0.7f };
        SDL_RenderRect(renderer, &mainBorder);

        if (currentState == START_SCREEN) {
            renderTextCentered(renderer, font, "GLOCK GLAST'A HOSGELDINIZ", winH*0.35f, neonG);
            renderTextCentered(renderer, font, "[ ENTER'A BAS VE BASLA ]", winH*0.45f, white);
            renderTextCentered(renderer, font, "CIKMAK ICIN ESC'YE BASIN", winH*0.55f, red);
        } else {
            float btnY = winH * 0.85f;
            renderText(renderer, font, "1:EKLE", winW*0.2f, btnY+10, currentState==ADD_PLAYER?white:neonG);
            renderText(renderer, font, "2:LISTE", winW*0.45f, btnY+10, currentState==LIST_ALL?white:neonG);
            renderText(renderer, font, "3:ESLES", winW*0.7f, btnY+10, currentState==MATCHMAKING?white:neonG);

            SDL_Rect viewport = { (int)(winW*0.11f), (int)(winH*0.11f), (int)(winW*0.78f), (int)(winH*0.68f) };
            SDL_SetRenderViewport(renderer, &viewport);

            if (currentState == ADD_PLAYER) {
                renderTextInViewportCentered(renderer, font, "--- OYUNCU EKLEME ---", 20, (float)viewport.w, neonG);
                SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
                SDL_FRect nameBox = { (viewport.w - 600)/2.0f, 150, 600, 70 };
                SDL_RenderRect(renderer, &nameBox);
                renderText(renderer, font, "ISIM:", nameBox.x + 20, 165, neonG);
                renderText(renderer, font, inputText, nameBox.x + 150, 165, white);

                if (skillError) SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
                else SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);

                SDL_FRect skillBox = { (viewport.w - 600)/2.0f, 300, 600, 70 };
                SDL_RenderRect(renderer, &skillBox);
                renderText(renderer, font, "SKILL:", skillBox.x + 20, 315, skillError ? red : neonG);
                renderText(renderer, font, inputSkill, skillBox.x + 150, 315, white);

                if (skillError) {
                    renderTextInViewportCentered(renderer, font, "HATA: GECERSIZ GIRIS (0-150 ARASI SAYI GIRIN)!", 400, (float)viewport.w, red);
                }
            }
            else if (currentState == LIST_ALL) {
                renderTextInViewportCentered(renderer, font, "--- KAYITLI OYUNCULAR ---", 20 + scrollY, (float)viewport.w, neonG);
                Player* t = head; float y = 100 + scrollY;
                while (t) { char buf[64]; sprintf(buf, "> %s - SKILL: %d", t->name, t->skill); renderText(renderer, font, buf, 50, y, white); t = t->next; y += 55; }
            }
            else if (currentState == MATCHMAKING) {
                renderTextInViewportCentered(renderer, font, "--- ESLESEN OYUNCULAR ---", 20 + scrollY, (float)viewport.w, neonG);
                Player* sorted = getSortedCopy();
                float y = 100 + scrollY;
                for (int diffLimit = 0; diffLimit <= 10; diffLimit++) {
                    Player* p1 = sorted;
                    while (p1) {
                        if (!p1->isMatched) {
                            Player* p2 = p1->next;
                            while (p2) {
                                if (!p2->isMatched && abs(p1->skill - p2->skill) == diffLimit) {
                                    char buf[128];
                                    sprintf(buf, "%s (%d) VS %s (%d) [F:%d]", p1->name, p1->skill, p2->name, p2->skill, diffLimit);
                                    renderText(renderer, font, buf, 50, y, neonG);
                                    p1->isMatched = true; p2->isMatched = true;
                                    y += 60; break;
                                }
                                p2 = p2->next;
                            }
                        }
                        p1 = p1->next;
                    }
                }
                renderTextInViewportCentered(renderer, font, "--- ACIKTA KALANLAR ---", y + 30, (float)viewport.w, red);
                y += 100;
                Player* p = sorted;
                while (p) { if (!p->isMatched) { char buf[64]; sprintf(buf, "! %s (%d) - RAKIP YOK", p->name, p->skill); renderText(renderer, font, buf, 50, y, red); y += 55; } p = p->next; }
                while(sorted) { Player* tmp = sorted; sorted = sorted->next; free(tmp); }
            }
            SDL_SetRenderViewport(renderer, NULL);
        }
        SDL_RenderPresent(renderer);
    }
    TTF_CloseFont(font); TTF_Quit(); SDL_Quit(); return 0;
}