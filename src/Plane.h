//
// Created by jaskeerat on 2026-12-23.
//

#ifndef PLAQUE_PLANE_H
#define PLAQUE_PLANE_H

#include "raylib.h"

struct Plane {
    int fromId = 0;
    int toId = 0;
    Vector2 start = { 0, 0 };   // map positions, 0 to 1
    Vector2 end = { 0, 0 };
    double infected = 0.0;
    float progress = 0.0f;      // 0 = took off, 1 = landed
};

Plane MakePlane(int fromId, int toId, double infected);
Plane MakeRandomPlane(double infected);
void DrawPlane(const Plane& p, Texture2D tex, Rectangle mapArea);

#endif //PLAQUE_PLANE_H