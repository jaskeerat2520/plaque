//
// Created by jaskeerat on 2026-12-23.
//

#include "Country.h"

#include <utility>

std::string Country::getName() const {
    return name;
}
int Country::getId() const {
    return id;
}
void  Country::setId(int newId) {
    id = newId;
}
long long Country::getPopulation() const {
    return population;
}

long long Country::getArea() const {
    return area;
}
void Country::setName(std::string newName) {
   name = std::move(newName);
}

void Country::addInfected(long long newInfected) {
    infected = infected+newInfected;
}


long long Country::getInfected() const {
    return infected;
}

void Country::setPopulation(long long newPopulation) {
    population = newPopulation;
}

double Country::getTravel() const {
    return travel;
}
void Country::setArea(long long newArea) {
    area = newArea;
}

void Country::setTravel(double newTravel) {
    travel = newTravel;
}

