//
// Created by jaskeerat on 2026-12-23.
//

#include "Sensitivity.h"

#include <cmath>

#include "Country.h"

double Sensitivity::getSensitivity(const Country& c) {
    double density = c.getPopulation() / c.getArea();
    double densityAdd = log10(density /1) * 0.2;
    double final = (1.0+ densityAdd) * 0.4;
    return final;
}
