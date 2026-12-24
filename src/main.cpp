#include "raylib.h"
#include <fstream>
#include <map>
#include <sstream>
#include <algorithm>
#include <cmath>
#include <string>
#include <vector>
#include "Plane.h"
#include "Country.h"
#include "CountryLoader.h"
#include "Sensitivity.h"
#include "Simulation.h"

struct Plane;
const Color OCEAN = { 20, 40, 70, 255 };  // same blue as world.png
const int SIDEBAR_W = 300;



// 1234567 -> "1,234,567"
std::string WithCommas(long long n) {
    std::string s = std::to_string(n);
    for (int i = (int)s.size() - 3; i > 0; i -= 3) s.insert(i, ",");
    return s;
}

// Draws a button and returns true on the frame it is clicked
bool Button(Rectangle r, const char* text) {
    bool hover = CheckCollisionPointRec(GetMousePosition(), r);
    DrawRectangleRounded(r, 0.3f, 8, hover ? RED : MAROON);
    int textW = MeasureText(text, 20);
    DrawText(text, (int)(r.x + (r.width - textW) / 2), (int)(r.y + (r.height - 20) / 2), 20, WHITE);
    return hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

// selected is nullptr when no country is picked
void DrawSidebar(Country* selected) {
    const int left = GetScreenWidth() - SIDEBAR_W;  // always on the right edge
    const int x = left + 20;                        // left edge of the text
    const int w = SIDEBAR_W - 40;                   // usable width

    DrawRectangle(left, 0, SIDEBAR_W, GetScreenHeight(), { 25, 28, 36, 255 });

    if (selected == nullptr) {
        DrawText("Click a country", x, 24, 24, GRAY);
        return;
    }

    // Shrink long names until they fit
    int size = 30;
    while (size > 10 && MeasureText(selected->getName().c_str(), size) > w) size--;
    DrawText(selected->getName().c_str(), x, 24, size, WHITE);

    DrawText("Population", x, 80, 18, GRAY);
    DrawText(WithCommas(selected->getPopulation()).c_str(), x, 102, 24, WHITE);

    DrawText("Infected", x, 150, 18, GRAY);
    DrawText(WithCommas(static_cast<long long>(selected->getInfected())).c_str(), x, 172, 24, RED);

    // Infection bar
    float percent = 0.0f;
    if (selected->getPopulation() > 0)
        percent = (float)selected->getInfected() / (float)selected->getPopulation();
    DrawRectangle(x, 212, w, 16, DARKGRAY);
    DrawRectangle(x, 212, (int)(w * percent), 16, RED);
    DrawText(TextFormat("%.1f%%", percent * 100.0f), x, 236, 18, GRAY);

    DrawText(TextFormat("Travel: %.2f", selected->getTravel()), x, 280, 18, GRAY);
    DrawText(TextFormat("Sensitivity: %.2f", Sensitivity::getSensitivity(*selected)), x, 306, 18, GRAY);

    if (Button({ (float)x, 350, (float)w, 44 }, "Infect 10 people")) {
        selected->addInfected(10);
    }
}

// The biggest rectangle that fits left of the sidebar without stretching the map
Rectangle GetMapArea(Texture2D map) {
    float spaceW = (float)(GetScreenWidth() - SIDEBAR_W);
    float spaceH = (float)GetScreenHeight();
    float scale = std::min(spaceW / map.width, spaceH / map.height);
    float w = map.width * scale;
    float h = map.height * scale;
    return { (spaceW - w) / 2, (spaceH - h) / 2, w, h };  // centred
}



int main() {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(1500, 600, "Plaque");
    SetWindowMinSize(800, 450);
    ChangeDirectory(GetApplicationDirectory());
    SetTargetFPS(60);

    Texture2D planeTex = LoadTexture("assets/plane_fixed.png");
    GenTextureMipmaps(&planeTex);
    SetTextureFilter(planeTex, TEXTURE_FILTER_TRILINEAR);


    Texture2D map = LoadTexture("assets/world.png");
    GenTextureMipmaps(&map);
    SetTextureFilter(map, TEXTURE_FILTER_TRILINEAR);
    Image ids = LoadImage("assets/country_ids.png");  // never drawn
    auto countries = LoadCountries("assets/countries.txt");
    int selected = 0;
    Simulation simulation;
    float timer = 0.0f;

std::vector<Plane> planes;
    while (!WindowShouldClose()) {
        Rectangle mapArea = GetMapArea(map);


        Vector2 mouse = GetMousePosition();
        if (IsKeyPressed(KEY_SPACE)) {
            planes.push_back(MakeRandomPlane(5));
        }
        // Only pick a country when the click is on the map, not the sidebar
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
            CheckCollisionPointRec(mouse, mapArea)) {
            int x = (int)((mouse.x - mapArea.x) / mapArea.width * ids.width);
            int y = (int)((mouse.y - mapArea.y) / mapArea.height * ids.height);
            Color c = GetImageColor(ids, x, y);
            selected = c.r + c.g * 256;  // 0 = ocean
        }

        auto it = countries.find(selected);
        Country* current = (it != countries.end()) ? &it->second : nullptr;

        timer += GetFrameTime();
        if (timer >= 0.5f) {
            simulation.tick(countries);
            timer -= 0.5f;
        }
        for (Plane& p : planes) {
            p.progress += GetFrameTime() / 3.0f;
            if (p.progress >= 1.0f) {
                countries.at(p.toId).addInfected(p.infected);
            }
        }
        std::erase_if(planes, [](const Plane& p) { return p.progress >= 1.0f; });
        BeginDrawing();
        ClearBackground(OCEAN);
        DrawTexturePro(map,
            { 0, 0, (float)map.width, (float)map.height },
            mapArea, { 0, 0 }, 0.0f, WHITE);
        for (const Plane& p : planes) DrawPlane(p, planeTex, mapArea);
        DrawSidebar(current);
        EndDrawing();
    }

    UnloadImage(ids);
    UnloadTexture(map);
    UnloadTexture(planeTex);
    CloseWindow();
}