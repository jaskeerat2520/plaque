//
// Created by jaskeerat on 2026-12-23.
//

#ifndef PLAQUE_COUNTRY_H
#define PLAQUE_COUNTRY_H
#include <string>

class Country {
private:
    std::string name;
    int id;
   long long population = 0;
    long long area =0;
    long long infected =0;
    double dead= 0;
    int healthy =0;
    double travel =0;
    bool bordersClosed =false;

public:

    Country() = default;
    long long getPopulation() const;

    long long getArea() const;


    double getTravel() const;



    void setName(std::string name);

    void addInfected(long long newInfected);

    void setPopulation(long long population);


    void setArea(long long area);
    void setTravel(double newTravel);


    long long getInfected() const;

    std::string getName() const;

    int getId() const;

    void setId(int id);
};
#endif //PLAQUE_COUNTRY_H
