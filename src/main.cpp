#include "raylib.h"
#include <iostream>
#include <vector>

using namespace std;

class Bubble{
private:
    float x;
    float y;
    float r;
    bool alive;
    Color c;
public:
    Bubble(){
        x = GetRandomValue(0, 800);
        y = GetRandomValue(200, 450);
        r = 40;
        alive = true;
        Color color[6] = {RED, ORANGE, GREEN, BLUE, PURPLE, PINK};
        int coloridx = GetRandomValue(0, 5);
        c = color[coloridx];
    }
    void Draw(){
        if(alive == true){
            DrawCircle(x, y, r, c);
        }
    }
    bool click(Vector2 point){
        Vector2 center = {x, y};
        if(CheckCollisionPointCircle(point, center, r)){
            alive = false;
            return true;
        }
        return false;
    }
    bool update(){
        if(alive == true){
            y -= 2;
            if(y < -40){
                alive = false;
                return true;
            }
        }
        return false;
    }
};

int main() {

    InitWindow(800, 450, "Raylib OOP");
    SetTargetFPS(60);

    vector<Bubble> bubble;
    int score = 0;
    int timer = 60;
    int chance = 3;
    bool gameover = false;

    while (!WindowShouldClose()) {
        if(gameover == false){

            timer--;

            if(timer <= 0){
                bubble.push_back(Bubble());
                timer = 60;
            }

            if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT) == true){
                Vector2 mospo = GetMousePosition();

                for(int i = 0; i < bubble.size(); i++){
                    if(bubble[i].click(mospo) == true){
                        score += 10;
                    }
                }
            }

            for(int i = 0; i < bubble.size(); i++){
                if(bubble[i].update() == true){
                    chance--;

                    if(chance == 0){
                        gameover = true;
                    }
                }
            }
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);

        for(int i = 0; i < bubble.size(); i++){
            bubble[i].Draw();
        }

        DrawText(TextFormat("score: %d", score), 20, 20, 40, DARKGRAY);
        DrawText(TextFormat("Chance: %d", chance), 20, 60, 40, RED);
        if(gameover == true){
            DrawText("GAME OVER!", 250, 200, 50, MAROON);
        }
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
