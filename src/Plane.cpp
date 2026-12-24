//
// Created by jaskeerat on 2026-12-23.
//
#include "Plane.h"

#include <cmath>
#include "Plane.h"
#include <cmath>
#include <iterator>

#include <map>


const std::map<int, Vector2> POSITIONS = {
    { 17,  { 0.228f, 0.283f } },   // United States
    { 32,  { 0.495f, 0.200f } },   // United Kingdom
    { 91,  { 0.522f, 0.447f } },   // Nigeria
    { 136, { 0.883f, 0.297f } },   // Japan
    { 145, { 0.719f, 0.378f } },   // India
    { 196, { 0.789f, 0.306f } },   // China
    { 203, { 0.220f, 0.190f } },   // Canada
    { 211, { 0.356f, 0.556f } },   // Brazil
    { 221, { 0.750f, 0.367f } },   // Bangladesh
    { 226, { 0.872f, 0.639f } },   // Australia
};


Plane MakePlane(int fromId, int toId, double infected) {
    Plane p;
    p.fromId = fromId;
    p.toId = toId;
    p.start = POSITIONS.at(fromId);
    p.end = POSITIONS.at(toId);
    p.infected = infected;
    return p;
}

// keep your DrawPlane function here, unchanged
void DrawPlane(const Plane& p, Texture2D tex, Rectangle mapArea) {
    Vector2 a = { mapArea.x + p.end.y * mapArea.width, mapArea.y + p.start.y * mapArea.height };
    Vector2 b = { mapArea.x + p.end.x * mapArea.width,   mapArea.y + p.end.y * mapArea.height };
    float x = a.x + (b.x - a.x) * p.progress;
    float y = a.y + (b.y - a.y) * p.progress;
    float angle = std::atan2(b.y - a.y, b.x - a.x) * RAD2DEG + 90;

    float w = 32;
    float h = w * tex.height / tex.width;
    DrawTexturePro(tex, { 0, 0, (float)tex.width, (float)tex.height },
                   { x, y, w, h }, { w / 2, h / 2 }, angle, WHITE);
}
int RandomCountryId(){
    int n = GetRandomValue(0, (int)POSITIONS.size() - 1 );
    return std::next(POSITIONS.begin(), n)->first;
}
Plane MakeRandomPlane(double infected) {
    int from = RandomCountryId();
    int to = RandomCountryId();
    while (to == from) {
        to = RandomCountryId();   // pick again if it's the same country
    }
    return MakePlane(from, to, infected);
}