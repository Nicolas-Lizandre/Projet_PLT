#include <boost/test/unit_test.hpp>
#include "../../src/shared/state/Board.h"
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include "../../src/shared/state/L.h"

using namespace state;

BOOST_AUTO_TEST_CASE(Test_Board_Initializes_All_Tiles)
{
    Board board;
    const auto& playground = board.getPlayground();

    for (int i = 0; i < 7; ++i) {
        for (int j = 0; j < 7; ++j) {
            BOOST_CHECK_MESSAGE(
                playground[i][j] != nullptr,
                "Tuile manquante en (" << i << ", " << j << ")"
            );
        }
    }
}

BOOST_AUTO_TEST_CASE(Test_Board_Insertion_Positions)
{
    Board board;

    for (int i = 1; i <= 5; i += 2) {
        BOOST_CHECK(board.insertPlate(0, i));  // Top edge
        BOOST_CHECK(board.insertPlate(i, 0));  // Left edge
        BOOST_CHECK(board.insertPlate(6, i));  // Bottom edge
        BOOST_CHECK(board.insertPlate(i, 6));  // Right edge
    }
}

BOOST_AUTO_TEST_CASE(Test_Board_Insert_From_Top)
{
    Board board;
    auto& playground = board.getPlayground();

    playground[0][1]->setTreasure(Treasure::DRAGON);  // Top of the column
    playground[1][1]->setTreasure(Treasure::NONE);    // Just below
    playground[6][1]->setTreasure(Treasure::GHOST);   // Bottom of the column

    BOOST_CHECK(board.insertPlate(0, 1));

    BOOST_CHECK(board.hasTreasureAt(1, 1, Treasure::DRAGON));
    BOOST_CHECK(!board.hasTreasureAt(0, 1, Treasure::DRAGON));
    BOOST_CHECK(board.getMasterplate().hasTreasure(Treasure::GHOST));
}

BOOST_AUTO_TEST_CASE(Test_Board_Insert_From_Bottom)
{
    Board board;
    auto& playground = board.getPlayground();

    playground[6][3]->setTreasure(Treasure::DRAGON);
    playground[5][3]->setTreasure(Treasure::NONE);
    playground[0][3]->setTreasure(Treasure::GHOST);

    BOOST_CHECK(board.insertPlate(6, 3));

    BOOST_CHECK(board.hasTreasureAt(5, 3, Treasure::DRAGON));
    BOOST_CHECK(!board.hasTreasureAt(6, 3, Treasure::DRAGON));
    BOOST_CHECK(board.getMasterplate().hasTreasure(Treasure::GHOST));
}

BOOST_AUTO_TEST_CASE(Test_Board_Insert_From_Left)
{
    Board board;
    auto& playground = board.getPlayground();

    playground[3][0]->setTreasure(Treasure::DRAGON);
    playground[3][1]->setTreasure(Treasure::NONE);
    playground[3][6]->setTreasure(Treasure::GHOST);

    BOOST_CHECK(board.insertPlate(3, 0));

    BOOST_CHECK(board.hasTreasureAt(3, 1, Treasure::DRAGON));
    BOOST_CHECK(!board.hasTreasureAt(3, 0, Treasure::DRAGON));
    BOOST_CHECK(board.getMasterplate().hasTreasure(Treasure::GHOST));
}

BOOST_AUTO_TEST_CASE(Test_Board_Insert_From_Right)
{
    Board board;
    auto& playground = board.getPlayground();

    playground[3][6]->setTreasure(Treasure::DRAGON);
    playground[3][5]->setTreasure(Treasure::NONE);
    playground[3][0]->setTreasure(Treasure::GHOST);

    BOOST_CHECK(board.insertPlate(3, 6));

    BOOST_CHECK(board.hasTreasureAt(3, 5, Treasure::DRAGON));
    BOOST_CHECK(!board.hasTreasureAt(3, 6, Treasure::DRAGON));
    BOOST_CHECK(board.getMasterplate().hasTreasure(Treasure::GHOST));
}

BOOST_AUTO_TEST_CASE(Test_Board_Verify_Valid_Insertion)
{
    Board board;

    for (int i = 1; i <= 5; i += 2) {
        BOOST_CHECK(board.verifyInsertValidity(0, i));  // Top edge
        BOOST_CHECK(board.verifyInsertValidity(i, 0));  // Left edge
        BOOST_CHECK(board.verifyInsertValidity(6, i));  // Bottom edge
        BOOST_CHECK(board.verifyInsertValidity(i, 6));  // Right edge
    }
}

BOOST_AUTO_TEST_CASE(Test_Board_Verify_Invalid_Insertion)
{
    Board board;

    BOOST_CHECK(!board.verifyInsertValidity(0, 0));   // Corner
    BOOST_CHECK(!board.verifyInsertValidity(0, 2));   // Even index on the top edge
    BOOST_CHECK(!board.verifyInsertValidity(3, 3));   // Center of the board
    BOOST_CHECK(!board.verifyInsertValidity(-1, 3));  // Row outside the grid
    BOOST_CHECK(!board.verifyInsertValidity(3, 7));   // Column outside the grid
}



BOOST_AUTO_TEST_CASE(Test_Board_Turn_MasterPlate)
{
    Board board;
    auto& playground = board.getPlayground();

    // Inserting from the top ejects the L plate placed at the bottom.
    playground[6][1] = std::make_unique<L>();
    BOOST_REQUIRE(board.insertPlate(0, 1));

    board.turnMasterplate();
    const Plate sparePlate = board.getMasterplate();

    BOOST_CHECK(!sparePlate.getNorth());
    BOOST_CHECK(sparePlate.getEast());
    BOOST_CHECK(sparePlate.getSouth());
    BOOST_CHECK(!sparePlate.getWest());
}

BOOST_AUTO_TEST_CASE(Test_Board_SearchPath_Invalid_Start)
{
    Board board;

    BOOST_CHECK(board.searchPath(-1, 3).empty());
    BOOST_CHECK(board.searchPath(7, 3).empty());
    BOOST_CHECK(board.searchPath(3, -1).empty());
    BOOST_CHECK(board.searchPath(3, 7).empty());

    BOOST_CHECK(!board.searchPath(6, 6).empty());

    board.getPlayground()[6][6].reset();
    BOOST_CHECK(board.searchPath(6, 6).empty());
}

BOOST_AUTO_TEST_CASE(Test_Board_HasTreasureAt)
{
    Board board;
    auto& playground = board.getPlayground();

    playground[2][3]->setTreasure(Treasure::DRAGON);
    BOOST_CHECK(board.hasTreasureAt(2, 3, Treasure::DRAGON));
    BOOST_CHECK(!board.hasTreasureAt(2, 3, Treasure::GHOST));

    playground[2][3]->setTreasure(Treasure::NONE);
    BOOST_CHECK(!board.hasTreasureAt(2, 3, Treasure::DRAGON));
    BOOST_CHECK(!board.hasTreasureAt(2, 3, Treasure::NONE));

    playground[2][3].reset();
    BOOST_CHECK(!board.hasTreasureAt(2, 3, Treasure::DRAGON));

    BOOST_CHECK(!board.hasTreasureAt(-1, 3, Treasure::DRAGON));
    BOOST_CHECK(!board.hasTreasureAt(2, 7, Treasure::DRAGON));
}

BOOST_AUTO_TEST_CASE(Test_Board_Each_Treasure_Appears_Once)
{
    Board board;

    for (int id = static_cast<int>(Treasure::BAT);
         id <= static_cast<int>(Treasure::UNICORN); ++id) {
        const Treasure treasure = static_cast<Treasure>(id);
        int occurrences = 0;

        for (int row = 0; row < 7; ++row) {
            for (int column = 0; column < 7; ++column) {
                if (board.hasTreasureAt(row, column, treasure)) {
                    ++occurrences;
                }
            }
        }

        BOOST_CHECK_MESSAGE(occurrences == 1,
            "Le tresor " << id << " apparait " << occurrences << " fois");
    }
}

BOOST_AUTO_TEST_CASE(Test_Board_Corners_And_Spare_Start_Without_Treasure)
{
    Board board;
    const Plate sparePlate = board.getMasterplate();

    for (int id = static_cast<int>(Treasure::BAT);
         id <= static_cast<int>(Treasure::UNICORN); ++id) {
        const Treasure treasure = static_cast<Treasure>(id);

        BOOST_CHECK(!board.hasTreasureAt(0, 0, treasure));
        BOOST_CHECK(!board.hasTreasureAt(0, 6, treasure));
        BOOST_CHECK(!board.hasTreasureAt(6, 0, treasure));
        BOOST_CHECK(!board.hasTreasureAt(6, 6, treasure));
        BOOST_CHECK(!sparePlate.hasTreasure(treasure));
    }
}

BOOST_AUTO_TEST_CASE(Test_Board_findTreasure)
{
    Board board;
    auto& playground = board.getPlayground();

    const auto position = board.findTreasure(Treasure::DRAGON);
    BOOST_CHECK(board.hasTreasureAt(position[0], position[1], Treasure::DRAGON));

    playground[6][1]->setTreasure(Treasure::GHOST);  // Bottom of the column
    BOOST_CHECK(board.insertPlate(0, 1));

    const auto offBoard = board.findTreasure(Treasure::GHOST);
    BOOST_CHECK(offBoard[0] == -1);
    BOOST_CHECK(offBoard[1] == -1);
}

BOOST_AUTO_TEST_CASE(Test_Board_Copy)
{
    Board board;
    board.getPlayground()[2][3]->setTreasure(Treasure::DRAGON);

    Board copy(board);
    auto& copyPlayground = copy.getPlayground();

    for (int i = 0; i < 7; ++i) {
        for (int j = 0; j < 7; ++j) {
            const auto& plate = board.getPlayground()[i][j];

            BOOST_CHECK(copyPlayground[i][j]->getNorth() == plate->getNorth());
            BOOST_CHECK(copyPlayground[i][j]->getEast() == plate->getEast());
            BOOST_CHECK(copyPlayground[i][j]->getSouth() == plate->getSouth());
            BOOST_CHECK(copyPlayground[i][j]->getWest() == plate->getWest());
            BOOST_CHECK(copyPlayground[i][j]->getTreasure() == plate->getTreasure());
        }
    }

    copyPlayground[2][3]->setTreasure(Treasure::GHOST);  // Only the copy changes

    BOOST_CHECK(copy.hasTreasureAt(2, 3, Treasure::GHOST));
    BOOST_CHECK(board.hasTreasureAt(2, 3, Treasure::DRAGON));
}

BOOST_AUTO_TEST_CASE(Test_Board_Save_And_Load)
{
    const char* file = "test_board_save.json";
    Board board;
    Board loaded;

    board.save(file);
    loaded.load(file);
    std::remove(file);

    for (int i = 0; i < 7; ++i) {
        for (int j = 0; j < 7; ++j) {
            const auto& expected = board.getPlayground()[i][j];
            const auto& plate = loaded.getPlayground()[i][j];

            BOOST_REQUIRE(plate != nullptr);
            BOOST_CHECK(plate->getNorth() == expected->getNorth());
            BOOST_CHECK(plate->getEast() == expected->getEast());
            BOOST_CHECK(plate->getSouth() == expected->getSouth());
            BOOST_CHECK(plate->getWest() == expected->getWest());
        }
    }

    const Plate expectedSpare = board.getMasterplate();
    const Plate sparePlate = loaded.getMasterplate();

    BOOST_CHECK(sparePlate.getNorth() == expectedSpare.getNorth());
    BOOST_CHECK(sparePlate.getEast() == expectedSpare.getEast());
    BOOST_CHECK(sparePlate.getSouth() == expectedSpare.getSouth());
    BOOST_CHECK(sparePlate.getWest() == expectedSpare.getWest());
}

BOOST_AUTO_TEST_CASE(Test_Board_SearchPath_Follows_Openings)
{
    Board board;
    auto& playground = board.getPlayground();

    for (auto& row : playground) {
        for (auto& plate : row) {
            plate.reset();
        }
    }

    // Openings: north, east, south, west
    playground[3][2] = std::make_unique<Plate>(false, true, false, false);
    playground[3][3] = std::make_unique<Plate>(false, true, true, true);
    playground[4][3] = std::make_unique<Plate>(true, false, false, false);
    playground[3][4] = std::make_unique<Plate>(true, false, true, false);  // Closed to the west

    const auto path = board.searchPath(3, 2);

    BOOST_REQUIRE(path.size() == 3);
    BOOST_CHECK((path[0] == std::array<int, 2>{3, 2}));
    BOOST_CHECK((path[1] == std::array<int, 2>{3, 3}));
    BOOST_CHECK((path[2] == std::array<int, 2>{4, 3}));

    BOOST_CHECK(board.searchPath(3, 4).size() == 1);  // Isolated plate
}


BOOST_AUTO_TEST_CASE(Test_Board_Fixed_Plates_Orientation)
{
    Board board;
    const auto& playground = board.getPlayground();

    auto checkPlate = [&playground](int i, int j, bool north, bool east, bool south, bool west) {
        const auto& plate = playground[i][j];
        BOOST_CHECK_MESSAGE(
            plate->getNorth() == north && plate->getEast() == east &&
            plate->getSouth() == south && plate->getWest() == west,
            "Mauvaise orientation en (" << i << ", " << j << ")"
        );
    };

    // Corners: open towards the inside of the board
    checkPlate(0, 0, false, true, true, false);
    checkPlate(0, 6, false, false, true, true);
    checkPlate(6, 0, true, true, false, false);
    checkPlate(6, 6, true, false, false, true);

    // Edges: closed towards the outside of the board
    for (int k : {2, 4}) {
        checkPlate(0, k, false, true, true, true);
        checkPlate(6, k, true, true, false, true);
        checkPlate(k, 0, true, true, true, false);
        checkPlate(k, 6, true, false, true, true);
    }

    // Center: a different orientation for each plate
    checkPlate(2, 2, true, true, true, false);
    checkPlate(2, 4, false, true, true, true);
    checkPlate(4, 2, true, true, false, true);
    checkPlate(4, 4, true, false, true, true);
}

BOOST_AUTO_TEST_CASE(Test_Board_Load_Missing_File)
{
    Board board;
    auto& playground = board.getPlayground();

    playground[6][1]->setTreasure(Treasure::GHOST);
    BOOST_REQUIRE(board.insertPlate(0, 1));  // The ghost is on the spare plate

    const Plate* before[7][7];
    for (int i = 0; i < 7; ++i) {
        for (int j = 0; j < 7; ++j) {
            before[i][j] = playground[i][j].get();
        }
    }

    board.load("fichier_inexistant.json");

    for (int i = 0; i < 7; ++i) {
        for (int j = 0; j < 7; ++j) {
            BOOST_CHECK(playground[i][j].get() == before[i][j]);
        }
    }
    BOOST_CHECK(board.getMasterplate().hasTreasure(Treasure::GHOST));
}

BOOST_AUTO_TEST_CASE(Test_Board_Display_Masterplate)
{
    Board board;
    auto& playground = board.getPlayground();

    playground[6][1] = std::make_unique<L>();
    BOOST_REQUIRE(board.insertPlate(0, 1));  // The L plate becomes the spare plate

    std::ostringstream output;
    auto* previous = std::cout.rdbuf(output.rdbuf());
    board.displayMasterplate();
    std::cout.rdbuf(previous);

    BOOST_CHECK(output.str() == "└");
}

BOOST_AUTO_TEST_CASE(Test_Board_Display)
{
    Board board;
    auto& playground = board.getPlayground();

    for (auto& row : playground) {
        for (auto& plate : row) {
            plate.reset();
        }
    }
    playground[0][0] = std::make_unique<L>();  // Player
    playground[0][1] = std::make_unique<L>();  // Reachable plate
    playground[0][2] = std::make_unique<L>();  // Objective
    playground[0][2]->setTreasure(Treasure::BAT);

    std::ostringstream output;
    auto* previous = std::cout.rdbuf(output.rdbuf());
    board.display({{0, 0}, {0, 1}}, {{0, 0}}, Treasure::BAT);
    std::cout.rdbuf(previous);
    const std::string text = output.str();

    BOOST_CHECK(text.find("\033[1;37;42m└") != std::string::npos);    // Player
    BOOST_CHECK(text.find("\033[1;33m└") != std::string::npos);       // Reachable plate
    BOOST_CHECK(text.find("\033[1;30;105m└") != std::string::npos);   // Objective
    BOOST_CHECK(text.find("\033[1;30;105m01") != std::string::npos);  // Treasure number
    BOOST_CHECK(text.find("\033[0m?") != std::string::npos);          // Missing plate
}

BOOST_AUTO_TEST_CASE(Test_Board_Save_Default_Filename)
{
    namespace fs = std::filesystem;
    const fs::path previous = fs::current_path();
    const fs::path directory = fs::temp_directory_path() / "test_board_save_default";
    Board board;

    // Empty temporary directory, so that real saves are not touched
    fs::remove_all(directory);
    fs::create_directory(directory);
    fs::current_path(directory);
    board.save("");
    fs::current_path(previous);

    int fileCount = 0;
    for (const auto& file : fs::directory_iterator(directory)) {
        BOOST_CHECK(file.path().filename().string().rfind("SavedGame_", 0) == 0);
        BOOST_CHECK(file.path().extension() == ".json");
        ++fileCount;
    }
    fs::remove_all(directory);

    BOOST_CHECK(fileCount == 1);
}

BOOST_AUTO_TEST_CASE(Test_Board_Save_Invalid_Path)
{
    Board board;

    board.save("dossier_inexistant/partie.json");

    BOOST_CHECK(!std::ifstream("dossier_inexistant/partie.json").is_open());
}

BOOST_AUTO_TEST_CASE(Test_Board_Load_Invalid_Json)
{
    const char* file = "test_board_invalide.json";
    Board board;
    const Plate* before = board.getPlayground()[3][3].get();

    std::ofstream(file) << "{ ceci n'est pas du JSON";
    board.load(file);
    std::remove(file);

    BOOST_CHECK(board.getPlayground()[3][3].get() == before);
}

BOOST_AUTO_TEST_CASE(Test_Board_Load_Missing_Plates)
{
    const char* file = "test_board_incomplet.json";
    Board board;
    auto& playground = board.getPlayground();

    // (0, 0) has no opening, the other plates and the spare plate are missing
    std::ofstream(file) << R"({"playground": [[{"north": false, "east": false,
                                                   "south": false, "west": false}]]})";
    board.load(file);
    std::remove(file);

    for (int i = 0; i < 7; ++i) {
        for (int j = 0; j < 7; ++j) {
            BOOST_CHECK(playground[i][j] == nullptr);
        }
    }

    // The inserted plate is the spare plate: it must be empty too
    playground[0][1] = std::make_unique<L>();
    BOOST_REQUIRE(board.insertPlate(0, 1));
    BOOST_CHECK(playground[0][1] == nullptr);
}

BOOST_AUTO_TEST_CASE(Test_Board_Masterplate_Can_Be_Any_Type)
{
    bool seenI = false;
    bool seenT = false;
    bool seenL = false;

    // The spare plate is random and rarely a T: boards are created
    // until all three types have been seen.
    for (int attempt = 0; attempt < 100000 && !(seenI && seenT && seenL); ++attempt) {
        Board board;
        const Plate plate = board.getMasterplate();
        const int openings = plate.getNorth() + plate.getEast() +
                               plate.getSouth() + plate.getWest();

        if (openings == 3) {
            seenT = true;
        } else if (plate.getNorth() == plate.getSouth()) {
            seenI = true;
        } else {
            seenL = true;
        }
    }

    BOOST_CHECK(seenI);
    BOOST_CHECK(seenT);
    BOOST_CHECK(seenL);
}
