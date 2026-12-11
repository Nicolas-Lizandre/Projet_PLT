//
// Created by tompi on 08/10/2026.
//

#include "Plate.h"
#include <iostream>
state::Plate::Plate(bool n, bool e, bool s, bool w): North(n), East(e), South(s), West(w) {

}

void state::Plate::turnPlate() {
    bool temp= North;
    North= West;
    West= South;
    South= East;
    East= temp;
    rotation= (rotation+1)%4;
};

bool state::Plate::getNorth() const {
    return North;
}

bool state::Plate::getSouth() const {
    return South;
}

bool state::Plate::getEast() const {
    return East;
}

bool state::Plate::getWest() const {
    return West;
}

bool state::Plate::hasTreasure(Treasure expected) const {
    return expected != NONE && treasure == expected;
}

void state::Plate::setTreasure(Treasure value) {
    treasure = value;
}


void state::Plate::display()
{
    const char* symbol = " ";

    if (North && East && West && South) {
    }
    else if (North && South && East) {
        symbol = "├";
    }
    else if (North && South && West) {
        symbol = "┤";
    }
    else if (East && South && West) {
        symbol = "┬";
    }
    else if (North && East && West) {
        symbol = "┴";
    }
    else if (North && East) {
        symbol = "└";
    }
    else if (North && West) {
        symbol = "┘";
    }
    else if (South && East) {
        symbol = "┌";
    }
    else if (South && West) {
        symbol = "┐";
    }
    else if (North && South) {
        symbol = "|";
    }
    else if (East && West) {
        symbol = "─";
    }

    std::cout << symbol;
}

state::Treasure state::Plate::getTreasure() const {
    return treasure;
}




