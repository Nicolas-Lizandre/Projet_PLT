//
// Created by tompi on 08/10/2026.
//

#include "Board.h"
#include "L.h"
#include "T.h"
#include "I.h"

#include <iostream>
#include <memory>
#include <queue>
#include <array>
#include <algorithm>
#include <utility>
#include <ctime>
#include <fstream>
#include <json/json.h>
#include <random>

using namespace state;

#define BOARD_SIZE 7
#define FIRST_COLUMN 0
#define FIRST_LINE 0
#define SECOND_LINE 1
#define SECOND_COLUMN 1
#define THIRD_LINE 2
#define THIRD_COLUMN 2
#define FOURTH_LINE 3
#define FOURTH_COLUMN 3
#define FIFTH_LINE 4
#define FIFTH_COLUMN 4
#define SIXTH_LINE 5
#define SIXTH_COLUMN 5
#define LAST_COLUMN 6
#define LAST_LINE 6

Board::Board(): playground{}, masterplate{} {
    this->shuffle();
}


bool Board::verifyInsertValidity(int i, int j) {
     int legal_inserts[12][2] = {
        {FIRST_LINE, SECOND_COLUMN}, {FIRST_LINE, FOURTH_COLUMN}, {FIRST_LINE, SIXTH_COLUMN},
        {LAST_LINE, SECOND_COLUMN}, {LAST_LINE, FOURTH_COLUMN}, {LAST_LINE, SIXTH_COLUMN},
        {SECOND_LINE, FIRST_COLUMN}, {FOURTH_LINE, FIRST_COLUMN}, {SIXTH_LINE, FIRST_COLUMN},
        {SECOND_LINE, LAST_COLUMN}, {FOURTH_LINE, LAST_COLUMN}, {SIXTH_LINE, LAST_COLUMN}
    };
    for ( auto& pos : legal_inserts) {
        if (pos[0] == i && pos[1] == j) {
            return true;
        }
    }
    return false;
}

bool Board::insertPlate(int i, int j) {
    auto tempPlate = std::move(masterplate);
    switch (i) {
        case FIRST_LINE:
            masterplate = std::move(playground[LAST_LINE][j]);
            for (int l = FIRST_LINE; l < LAST_LINE; l++) {
                playground[LAST_LINE-l][j] = std::move(playground[LAST_LINE-(l+1)][j]);
            }
            playground[FIRST_LINE][j] = std::move(tempPlate);
            return true;

        case LAST_LINE:
            masterplate = std::move(playground[0][j]);
            for (int l = FIRST_LINE;  l< LAST_LINE ; l++) {
                playground[l][j] = std::move(playground[l + 1][j]);
            }
            playground[LAST_LINE][j]=std::move(tempPlate);
            return true;
    }

    switch (j) {
        case FIRST_COLUMN:
            masterplate = std::move(playground[i][LAST_COLUMN]);
            for (int l = FIRST_COLUMN;  l<LAST_COLUMN ; l++) {
                playground[i][LAST_COLUMN-l] = std::move(playground[i][LAST_COLUMN-(l+1)]);
            }
            playground[i][FIRST_COLUMN]=std::move(tempPlate);
            return true;

        case LAST_COLUMN:
            masterplate = std::move(playground[i][FIRST_COLUMN]);
            for (int l = FIRST_COLUMN;  l<LAST_COLUMN ; l++) {
                playground[i][l] = std::move(playground[i][l+1]);
            }
            playground[i][LAST_COLUMN]=std::move(tempPlate);
            return true;
        }
    return false;
}

void Board::turnMasterplate(){
    masterplate->turnPlate();
}


void Board::displayMasterplate() {
    masterplate->display();
}

void Board::display(
    const std::vector<std::array<int, 2>>& reachable,
    const std::vector<std::array<int, 2>>& playerPositions, Treasure expected) {
        const char* reset = "\033[0m";
        const char* reachableColor = "\033[1;33m";
        const char* treasureColor = "\033[1;30;105m";
        const std::array<const char*, 4> playerColors = {
            "\033[1;37;42m", "\033[1;37;41m",
            "\033[1;37;44m", "\033[1;37;46m"
    };

    std::cout << "\n     ";
    for (int j = 0; j <= LAST_COLUMN; ++j) {
        std::cout << j << "   ";
    }
    std::cout << '\n';

    for (int i = 0; i <= LAST_LINE; ++i) {
        std::cout << " " << i << "  ";
        for (int j = 0; j <= LAST_COLUMN; ++j) {
            const std::array<int, 2> position = {i, j};
            Plate* plate = playground[i][j].get();
            const bool isReachable =
                std::find(reachable.begin(), reachable.end(), position) !=
                reachable.end();
            const bool isObjective =
                expected != NONE && plate &&
                plate->hasTreasure(expected);
            const char* color = isObjective ? treasureColor :
                (isReachable ? reachableColor : reset);

            for (std::size_t k = 0;
                 k < playerPositions.size() && k < playerColors.size(); ++k) {
                if (playerPositions[k] == position) {
                    color = playerColors[k];
                    break;
                }
                 }

            std::cout << color;
            if (plate) {
                plate->display();
            } else {
                std::cout << '?';
            }
            if (isObjective) {
                const int id = static_cast<int>(expected);
                std::cout << treasureColor << (id < 10 ? "0" : "") << id;
            } else {
                std::cout << "  ";
            }
            std::cout << reset << ' ';
        }
        std::cout << '\n';
    }

    std::cout << reachableColor << " Case atteignable " << reset << '\n';
}


std::vector<std::array<int, 2>> Board::searchPath(int i, int j){
    std::vector<std::array<int, 2>> reachable;

    if (i < FIRST_LINE || i > LAST_LINE || j < FIRST_COLUMN || j > LAST_COLUMN) return reachable;

    if (!playground[i][j]) return reachable;

    const int di[4] = { -1, 0, 1, 0 };
    const int dj[4] = { 0, 1, 0, -1 };

    auto isOpen = [this](int a, int b, int dir) {
        const std::unique_ptr<Plate>& plate = playground[a][b];
        if (!plate) return false;
        switch (dir) {
        case 0:  return plate->getNorth();
        case 1:  return plate->getEast();
        case 2:  return plate->getSouth();
        case 3:  return plate->getWest();
        default: return false;
        }
    };

    bool visited[BOARD_SIZE][BOARD_SIZE] = {};
    std::queue<std::array<int, 2>> file;

    visited[i][j] = true;
    file.push({ i, j });

    while (!file.empty()) {
        std::array<int, 2> courante = file.front();
        file.pop();
        reachable.push_back(courante);

        for (int dir = 0; dir < 4; ++dir) {
            int ni = courante[0] + di[dir];
            int nj = courante[1] + dj[dir];

            if (ni < FIRST_LINE || ni > LAST_LINE || nj < FIRST_COLUMN || nj > LAST_COLUMN) continue;
            if (visited[ni][nj]) continue;

            if (isOpen(courante[0], courante[1], dir) &&
                isOpen(ni, nj, (dir + 2) % 4)) {
                visited[ni][nj] = true;
                file.push({ ni, nj });
            }
        }
    }
    return reachable;
}

bool Board::hasTreasureAt(int i, int j, Treasure expected) const{
    if (i < FIRST_LINE || i > LAST_LINE || j < FIRST_COLUMN || j > LAST_COLUMN || !playground[i][j]) {
        return false;
    }
    return playground[i][j]->hasTreasure(expected);
}
// Helpers :

std::string defaultFilename(const std::string& prefix = "SavedGame") {
    std::time_t t = std::time(nullptr);
    char time_in_char[32];
    std::strftime(time_in_char, sizeof(time_in_char), "%Y-%m-%d_%H-%M-%S", std::localtime(&t));
    return prefix + "_" + time_in_char + ".json";
}

static Json::Value toJson(const Plate& plate) {
    Json::Value value;
    value["north"] = plate.getNorth();
    value["south"] = plate.getSouth();
    value["east"] = plate.getEast();
    value["west"] = plate.getWest();
    return value;
}

static std::unique_ptr<Plate> fromJson(const Json::Value& SavedPlate) {
    std::unique_ptr<Plate> plate;
    auto nb_access = SavedPlate["north"].asBool() + SavedPlate["south"].asBool() + SavedPlate["east"].asBool() + SavedPlate["west"].asBool();
    if(nb_access == 3) {
        plate = std::make_unique<T>();

    } else if (nb_access == 2 && ((SavedPlate["north"].asBool() && SavedPlate["south"].asBool()) || (SavedPlate["east"].asBool() && SavedPlate["west"].asBool()))) {
        plate = std::make_unique<I>();
    } else  if(nb_access == 2) {
        plate = std::make_unique<L>();
    }else{
        std::cerr << "Invalid plate configuration in JSON." << std::endl;
        return nullptr;
    }

    for (int k =0; k < 4 && (plate->getNorth() != SavedPlate["north"].asBool() || plate->getEast() != SavedPlate["east"].asBool() || plate->getSouth() != SavedPlate["south"].asBool() || plate->getWest() != SavedPlate["west"].asBool()); k++) {
            plate->turnPlate();
        }
    return plate;
}

void Board::save(std::string name) {
    if (name.empty()) {
        name = defaultFilename();
    }
    Json::Value root;
    for (int i = FIRST_LINE; i <= LAST_LINE; ++i) {
        for (int j = FIRST_COLUMN; j <= LAST_COLUMN; ++j) {
            if (playground[i][j]) {
                root["playground"][i][j] = toJson(*playground[i][j]);
            }
        }

    }

    if (masterplate) {
        root["masterplate"] = toJson(*masterplate);
    }

    std::ofstream file(name);
    if (!file.is_open()) {
        std::cerr << "Could not open file for saving: " << name << std::endl;
        return;
    }
    file << root.toStyledString();
}

void Board::load(std::string path) {
    // Implementation for loading the board from a file
    std::ifstream file(path);
    if (!file.is_open()) {
        std::cerr << "Could not open file for loading: " << path << std::endl;
        return;
    }
    Json::Value LoadedBoard;
    Json::CharReaderBuilder reader;
    std::string errors;
    if (!Json::parseFromStream(reader, file, &LoadedBoard, &errors)) {
        std::cerr << "Error parsing JSON from file: " << errors << std::endl;
        return;
    }
    for(int i = FIRST_LINE; i <= LAST_LINE; ++i) {
        for(int j = FIRST_COLUMN; j <= LAST_COLUMN; ++j) {
            if (LoadedBoard["playground"][i][j].isObject()) {
                playground[i][j] = fromJson(LoadedBoard["playground"][i][j]);
            }
            else {
                playground[i][j] = nullptr;
            }
        }
    }
    if(LoadedBoard["masterplate"].isObject()) {
            masterplate = fromJson(LoadedBoard["masterplate"]);
    } else {
        masterplate = nullptr;
    }
}

void Board::shuffle() {
    int num_I = 13;
    int num_T = 6;
    int num_L = 15;
    std::vector<int> available; //indicates which type of plates can be placed.

    //Alea
    std::random_device randomDevice; // seed
    std::mt19937 generator(randomDevice()); //Mersenne Twister

    int choice = 0;
    int rotation = 0;

    // Corners
    playground.at(FIRST_LINE).at(FIRST_COLUMN) = std::make_unique<L>();
    playground.at(FIRST_LINE).at(FIRST_COLUMN)->turnPlate();

    playground.at(FIRST_LINE).at(LAST_COLUMN) = std::make_unique<L>();
    playground.at(FIRST_LINE).at(LAST_COLUMN)->turnPlate();
    playground.at(FIRST_LINE).at(LAST_COLUMN)->turnPlate();

    playground.at(LAST_LINE).at(FIRST_COLUMN) = std::make_unique<L>();

    playground.at(LAST_LINE).at(LAST_COLUMN) = std::make_unique<L>();
    for (int k = 0; k < 3; ++k) {
        playground.at(LAST_LINE).at(LAST_COLUMN)->turnPlate();
    }
    // Top, bottom edges
    for (auto j : { 2, 4}) {
        playground.at(FIRST_LINE).at(j) = std::make_unique<T>();
        playground.at(LAST_LINE).at(j) = std::make_unique<T>();
        for(int k = 0; k < 2; ++k) {
            playground.at(LAST_LINE).at(j)->turnPlate();
        }
    }

    // Left and right edges
    for (auto i : {2, 4}) {
        playground.at(i).at(FIRST_COLUMN) = std::make_unique<T>();
        for(int k = 0; k < 3; ++k) {
            playground.at(i).at(FIRST_COLUMN)->turnPlate();
        }
        playground.at(i).at(LAST_COLUMN) = std::make_unique<T>();
        playground.at(i).at(LAST_COLUMN)->turnPlate();
    }

    //Center
    playground.at(THIRD_LINE).at(FIFTH_COLUMN) = std::make_unique<T>();
    playground.at(FIFTH_LINE).at(FIFTH_COLUMN) = std::make_unique<T>();
    playground.at(FIFTH_LINE).at(FIFTH_COLUMN)->turnPlate();
    playground.at(FIFTH_LINE).at(THIRD_COLUMN) = std::make_unique<T>();
    for(int k = 0; k < 2; ++k) {
        playground.at(FIFTH_LINE).at(THIRD_COLUMN)->turnPlate();
    }
    playground.at(THIRD_LINE).at(THIRD_COLUMN) = std::make_unique<T>();
    for(int k = 0; k < 3; ++k) {
        playground.at(THIRD_LINE).at(THIRD_COLUMN)->turnPlate();
    }


    for(int i = FIRST_LINE; i <= LAST_LINE; ++i) {
        for(int j = FIRST_COLUMN; j <= LAST_COLUMN; ++j) {
            if (!playground.at(i).at(j)) {
                std::uniform_int_distribution<int> rotationDistribution(0, 3); // uniform distribution for rotation
                rotation = rotationDistribution(generator);
                available.clear();
                if (num_I > 0) {available.push_back(0);}
                if (num_T > 0) {available.push_back(1);}
                if (num_L > 0) {available.push_back(2);}
                std::uniform_int_distribution<int> distribution(0, available.size()-1); // uniform distribution over available indices
                choice = available[distribution(generator)];
                switch (choice) {
                    case 0:
                        playground.at(i).at(j) = std::make_unique<I>();
                        for(int k = 0; k < rotation; ++k) {
                            playground.at(i).at(j)->turnPlate();
                        }
                        num_I--;
                        break;
                    case 1:
                        playground.at(i).at(j) = std::make_unique<T>();
                        for(int k = 0; k < rotation; ++k) {
                            playground.at(i).at(j)->turnPlate();
                        }
                        num_T--;
                        break;
                    case 2:
                        playground.at(i).at(j) = std::make_unique<L>();
                        for(int k = 0; k < rotation; ++k) {
                            playground.at(i).at(j)->turnPlate();
                        }
                        num_L--;
                        break;
                }
            }
        }
    }
    //It supposed to be one plate left.
    if (num_I > 0) {
            masterplate = std::make_unique<I>();
    } else if (num_T > 0) {
            masterplate = std::make_unique<T>();
    } else if (num_L > 0) {
            masterplate = std::make_unique<L>();
    }

    std::vector<std::array<int, 2>> treasurePositions;

    for (int i = FIRST_LINE; i <= LAST_LINE; ++i) {
        for (int j = FIRST_COLUMN; j <= LAST_COLUMN; ++j) {
            playground.at(i).at(j)->setTreasure(NONE);

            const bool isCorner =
                (i == FIRST_LINE || i == LAST_LINE) && (j == FIRST_COLUMN || j == LAST_COLUMN);

            if (!isCorner) {
                treasurePositions.push_back({i, j});
            }
        }
    }

    masterplate->setTreasure(NONE);

    // Place each treasure exactly once
    std::shuffle(
        treasurePositions.begin(),
        treasurePositions.end(),
        generator
    );

    for (int id = 1; id <= static_cast<int>(UNICORN); ++id) {
        const auto& position = treasurePositions[id - 1];
        playground.at(position[0]).at(position[1])->setTreasure(
            static_cast<Treasure>(id)
        );
    }
}


std::array<std::array<std::unique_ptr<Plate>, 7>, 7> &Board::getPlayground() {
    return playground;
}

Plate Board::getMasterplate() {
    return *masterplate;
}

std::array<int, 2> Board::findTreasure(Treasure treasure) {
    if (masterplate->hasTreasure(treasure)) {
        return {-1,-1};
    }
    for (int i = FIRST_LINE; i <= LAST_LINE; ++i) {
        for (int j = FIRST_COLUMN; j <= LAST_COLUMN; ++j) {
            if (playground[i][j]->hasTreasure(treasure)) {
                return {i,j};
            }
        }
    }
}

Board::Board(Board& other) {
    for (int i = FIRST_LINE; i <= LAST_LINE; i++) {
        for (int j = FIRST_COLUMN; j <= LAST_COLUMN; j++) {
            playground[i][j] = std::make_unique<Plate>(*other.playground[i][j]);

        }
    }
    masterplate = std::make_unique<Plate>(*other.masterplate);
}