//
// Created by jaskeerat on 2026-12-23.
//

#ifndef PLAQUE_SIMULATION_H
#define PLAQUE_SIMULATION_H
#include <map>
#include "Country.h"
#include "Sensitivity.h"
class Simulation {
    public:
    void tick(std::map<int, Country>& countries);
private:
    Sensitivity sensitivity;
    void spreadInside(Country& country);
};
#endif //PLAQUE_SIMULATION_H
