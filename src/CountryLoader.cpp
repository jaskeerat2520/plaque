#include "CountryLoader.h"
#include <fstream>
#include <iostream>
#include <sstream>

std::map<int, Country> LoadCountries(const std::string& path) {
    std::map<int, Country> countries;
    std::ifstream file(path);

    // TODO 1: if the file didn't open, print an error with std::cerr
    //         and return the empty map
    if (!file) {
        std::cerr << "Could not open " << path << std::endl;
        return countries;
    }

    std::string line;
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string id, name, pop, area, travel;
        std::getline(ss, id, '|');
        std::getline(ss, name, '|');
        std::getline(ss, pop, '|');
        std::getline(ss, area, '|');
        std::getline(ss, travel, '|');
        // TODO 2: read area and travel the same way
        Country c;
        // Skip broken lines
        if (id.empty() || pop.empty()) continue;

        c.setName(name);
        c.setId(std::stoi(id));

        c.setPopulation(std::stoll(pop));
        if (!area.empty()) {
            c.setArea(std::stoll(area));
        }else {
            continue;
        }
        if (!travel.empty()) {
            c.setTravel(std::stod(travel));
        }else {
            continue;
        }


        // TODO 3: if area isn't empty, convert it and store it in c
        // TODO 4: do the same for travel
        countries[std::stoi(id)] = c;
    }
    return countries;
}