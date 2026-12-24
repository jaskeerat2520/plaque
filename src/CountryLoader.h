//
// Created by jaskeerat on 2026-12-23.
//

#ifndef PLAQUE_COUNTRYLOADER_H
#define PLAQUE_COUNTRYLOADER_H


#include <map>
#include <string>
#include "Country.h"

std::map<int, Country> LoadCountries(const std::string& path);


#endif //PLAQUE_COUNTRYLOADER_H
