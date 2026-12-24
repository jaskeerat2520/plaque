//
// Created by jaskeerat on 2026-12-23.
//
#include "Simulation.h"
#include "Settings.h"

void Simulation::tick(std::map<int, Country>& countries) {
    for (auto& [id, country] : countries) {
        spreadInside(country);
    }
}
void Simulation::spreadInside(Country& country) {
    long long population = country.getPopulation();
   const long long infected = country.getInfected();

    double sensitivityValue = Sensitivity::getSensitivity(country);
    const double healthy = population -infected;
    double healthyShare = healthy / population;

    double newCases = infected * 0.2 * sensitivityValue * healthyShare;
    country.addInfected(newCases);
}