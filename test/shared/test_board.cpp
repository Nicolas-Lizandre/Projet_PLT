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
        BOOST_CHECK(board.insertPlate(0, i));  // Bord du haut
        BOOST_CHECK(board.insertPlate(i, 0));  // Bord de gauche
        BOOST_CHECK(board.insertPlate(6, i));  // Bord du bas
        BOOST_CHECK(board.insertPlate(i, 6));  // Bord de droite
    }
}

BOOST_AUTO_TEST_CASE(Test_Board_Insert_From_Top)
{
    Board board;
    auto& plateau = board.getPlayground();

    plateau[0][1]->setTreasure(Treasure::DRAGON);  // En haut de la colonne
    plateau[1][1]->setTreasure(Treasure::NONE);    // Juste en dessous
    plateau[6][1]->setTreasure(Treasure::GHOST);   // En bas de la colonne

    BOOST_CHECK(board.insertPlate(0, 1));

    BOOST_CHECK(board.hasTreasureAt(1, 1, Treasure::DRAGON));
    BOOST_CHECK(!board.hasTreasureAt(0, 1, Treasure::DRAGON));
    BOOST_CHECK(board.getMasterplate().hasTreasure(Treasure::GHOST));
}

BOOST_AUTO_TEST_CASE(Test_Board_Insert_From_Bottom)
{
    Board board;
    auto& plateau = board.getPlayground();

    plateau[6][3]->setTreasure(Treasure::DRAGON);
    plateau[5][3]->setTreasure(Treasure::NONE);
    plateau[0][3]->setTreasure(Treasure::GHOST);

    BOOST_CHECK(board.insertPlate(6, 3));

    BOOST_CHECK(board.hasTreasureAt(5, 3, Treasure::DRAGON));
    BOOST_CHECK(!board.hasTreasureAt(6, 3, Treasure::DRAGON));
    BOOST_CHECK(board.getMasterplate().hasTreasure(Treasure::GHOST));
}

BOOST_AUTO_TEST_CASE(Test_Board_Insert_From_Left)
{
    Board board;
    auto& plateau = board.getPlayground();

    plateau[3][0]->setTreasure(Treasure::DRAGON);
    plateau[3][1]->setTreasure(Treasure::NONE);
    plateau[3][6]->setTreasure(Treasure::GHOST);

    BOOST_CHECK(board.insertPlate(3, 0));

    BOOST_CHECK(board.hasTreasureAt(3, 1, Treasure::DRAGON));
    BOOST_CHECK(!board.hasTreasureAt(3, 0, Treasure::DRAGON));
    BOOST_CHECK(board.getMasterplate().hasTreasure(Treasure::GHOST));
}

BOOST_AUTO_TEST_CASE(Test_Board_Insert_From_Right)
{
    Board board;
    auto& plateau = board.getPlayground();

    plateau[3][6]->setTreasure(Treasure::DRAGON);
    plateau[3][5]->setTreasure(Treasure::NONE);
    plateau[3][0]->setTreasure(Treasure::GHOST);

    BOOST_CHECK(board.insertPlate(3, 6));

    BOOST_CHECK(board.hasTreasureAt(3, 5, Treasure::DRAGON));
    BOOST_CHECK(!board.hasTreasureAt(3, 6, Treasure::DRAGON));
    BOOST_CHECK(board.getMasterplate().hasTreasure(Treasure::GHOST));
}

BOOST_AUTO_TEST_CASE(Test_Board_Verify_Valid_Insertion)
{
    Board board;

    for (int i = 1; i <= 5; i += 2) {
        BOOST_CHECK(board.verifyInsertValidity(0, i));  // Bord du haut
        BOOST_CHECK(board.verifyInsertValidity(i, 0));  // Bord de gauche
        BOOST_CHECK(board.verifyInsertValidity(6, i));  // Bord du bas
        BOOST_CHECK(board.verifyInsertValidity(i, 6));  // Bord de droite
    }
}

BOOST_AUTO_TEST_CASE(Test_Board_Verify_Invalid_Insertion)
{
    Board board;

    BOOST_CHECK(!board.verifyInsertValidity(0, 0));   // Coin
    BOOST_CHECK(!board.verifyInsertValidity(0, 2));   // Indice pair sur le bord du haut
    BOOST_CHECK(!board.verifyInsertValidity(3, 3));   // Centre du plateau
    BOOST_CHECK(!board.verifyInsertValidity(-1, 3));  // Ligne hors de la grille
    BOOST_CHECK(!board.verifyInsertValidity(3, 7));   // Colonne hors de la grille
}



BOOST_AUTO_TEST_CASE(Test_Board_Turn_MasterPlate)
{
    Board board;
    auto& plateau = board.getPlayground();

    // L'insertion par le haut éjecte la tuile L placée en bas.
    plateau[6][1] = std::make_unique<L>();
    BOOST_REQUIRE(board.insertPlate(0, 1));

    board.turnMasterplate();
    const Plate tuileLibre = board.getMasterplate();

    BOOST_CHECK(!tuileLibre.getNorth());
    BOOST_CHECK(tuileLibre.getEast());
    BOOST_CHECK(tuileLibre.getSouth());
    BOOST_CHECK(!tuileLibre.getWest());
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
    auto& plateau = board.getPlayground();

    plateau[2][3]->setTreasure(Treasure::DRAGON);
    BOOST_CHECK(board.hasTreasureAt(2, 3, Treasure::DRAGON));
    BOOST_CHECK(!board.hasTreasureAt(2, 3, Treasure::GHOST));

    plateau[2][3]->setTreasure(Treasure::NONE);
    BOOST_CHECK(!board.hasTreasureAt(2, 3, Treasure::DRAGON));
    BOOST_CHECK(!board.hasTreasureAt(2, 3, Treasure::NONE));

    plateau[2][3].reset();
    BOOST_CHECK(!board.hasTreasureAt(2, 3, Treasure::DRAGON));

    BOOST_CHECK(!board.hasTreasureAt(-1, 3, Treasure::DRAGON));
    BOOST_CHECK(!board.hasTreasureAt(2, 7, Treasure::DRAGON));
}

BOOST_AUTO_TEST_CASE(Test_Board_Each_Treasure_Appears_Once)
{
    Board board;

    for (int id = static_cast<int>(Treasure::DRAGON);
         id <= static_cast<int>(Treasure::GEM); ++id) {
        const Treasure tresor = static_cast<Treasure>(id);
        int occurrences = 0;

        for (int ligne = 0; ligne < 7; ++ligne) {
            for (int colonne = 0; colonne < 7; ++colonne) {
                if (board.hasTreasureAt(ligne, colonne, tresor)) {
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
    const Plate tuileLibre = board.getMasterplate();

    for (int id = static_cast<int>(Treasure::DRAGON);
         id <= static_cast<int>(Treasure::GEM); ++id) {
        const Treasure tresor = static_cast<Treasure>(id);

        BOOST_CHECK(!board.hasTreasureAt(0, 0, tresor));
        BOOST_CHECK(!board.hasTreasureAt(0, 6, tresor));
        BOOST_CHECK(!board.hasTreasureAt(6, 0, tresor));
        BOOST_CHECK(!board.hasTreasureAt(6, 6, tresor));
        BOOST_CHECK(!tuileLibre.hasTreasure(tresor));
    }
}

BOOST_AUTO_TEST_CASE(Test_Board_findTreasure)
{
    Board board;
    auto& plateau = board.getPlayground();

    const auto position = board.findTreasure(Treasure::DRAGON);
    BOOST_CHECK(board.hasTreasureAt(position[0], position[1], Treasure::DRAGON));

    plateau[6][1]->setTreasure(Treasure::GHOST);  // En bas de la colonne
    BOOST_CHECK(board.insertPlate(0, 1));

    const auto horsPlateau = board.findTreasure(Treasure::GHOST);
    BOOST_CHECK(horsPlateau[0] == -1);
    BOOST_CHECK(horsPlateau[1] == -1);
}

BOOST_AUTO_TEST_CASE(Test_Board_Copy)
{
    Board board;
    board.getPlayground()[2][3]->setTreasure(Treasure::DRAGON);

    Board copie(board);
    auto& plateauCopie = copie.getPlayground();

    for (int i = 0; i < 7; ++i) {
        for (int j = 0; j < 7; ++j) {
            const auto& tuile = board.getPlayground()[i][j];

            BOOST_CHECK(plateauCopie[i][j]->getNorth() == tuile->getNorth());
            BOOST_CHECK(plateauCopie[i][j]->getEast() == tuile->getEast());
            BOOST_CHECK(plateauCopie[i][j]->getSouth() == tuile->getSouth());
            BOOST_CHECK(plateauCopie[i][j]->getWest() == tuile->getWest());
            BOOST_CHECK(plateauCopie[i][j]->getTreasure() == tuile->getTreasure());
        }
    }

    plateauCopie[2][3]->setTreasure(Treasure::GHOST);  // Seule la copie change

    BOOST_CHECK(copie.hasTreasureAt(2, 3, Treasure::GHOST));
    BOOST_CHECK(board.hasTreasureAt(2, 3, Treasure::DRAGON));
}

BOOST_AUTO_TEST_CASE(Test_Board_Save_And_Load)
{
    const char* fichier = "test_board_save.json";
    Board board;
    Board charge;

    board.save(fichier);
    charge.load(fichier);
    std::remove(fichier);

    for (int i = 0; i < 7; ++i) {
        for (int j = 0; j < 7; ++j) {
            const auto& attendue = board.getPlayground()[i][j];
            const auto& tuile = charge.getPlayground()[i][j];

            BOOST_REQUIRE(tuile != nullptr);
            BOOST_CHECK(tuile->getNorth() == attendue->getNorth());
            BOOST_CHECK(tuile->getEast() == attendue->getEast());
            BOOST_CHECK(tuile->getSouth() == attendue->getSouth());
            BOOST_CHECK(tuile->getWest() == attendue->getWest());
        }
    }

    const Plate libreAttendue = board.getMasterplate();
    const Plate tuileLibre = charge.getMasterplate();

    BOOST_CHECK(tuileLibre.getNorth() == libreAttendue.getNorth());
    BOOST_CHECK(tuileLibre.getEast() == libreAttendue.getEast());
    BOOST_CHECK(tuileLibre.getSouth() == libreAttendue.getSouth());
    BOOST_CHECK(tuileLibre.getWest() == libreAttendue.getWest());
}

BOOST_AUTO_TEST_CASE(Test_Board_SearchPath_Follows_Openings)
{
    Board board;
    auto& plateau = board.getPlayground();

    for (auto& ligne : plateau) {
        for (auto& tuile : ligne) {
            tuile.reset();
        }
    }

    // Ouvertures : nord, est, sud, ouest
    plateau[3][2] = std::make_unique<Plate>(false, true, false, false);
    plateau[3][3] = std::make_unique<Plate>(false, true, true, true);
    plateau[4][3] = std::make_unique<Plate>(true, false, false, false);
    plateau[3][4] = std::make_unique<Plate>(true, false, true, false);  // Fermée à l'ouest

    const auto chemin = board.searchPath(3, 2);

    BOOST_REQUIRE(chemin.size() == 3);
    BOOST_CHECK((chemin[0] == std::array<int, 2>{3, 2}));
    BOOST_CHECK((chemin[1] == std::array<int, 2>{3, 3}));
    BOOST_CHECK((chemin[2] == std::array<int, 2>{4, 3}));

    BOOST_CHECK(board.searchPath(3, 4).size() == 1);  // Tuile isolée
}

BOOST_AUTO_TEST_CASE(Test_Board_Invalid_Insert_Changes_Nothing)
{
    Board board;
    auto& plateau = board.getPlayground();

    plateau[6][1]->setTreasure(Treasure::GHOST);
    BOOST_REQUIRE(board.insertPlate(0, 1));  // Le fantôme est sur la tuile libre

    const Plate* avant[7][7];
    for (int i = 0; i < 7; ++i) {
        for (int j = 0; j < 7; ++j) {
            avant[i][j] = plateau[i][j].get();
        }
    }

    BOOST_CHECK(!board.insertPlate(0, 0));  // Coin
    BOOST_CHECK(!board.insertPlate(0, 2));  // Indice pair sur le bord du haut
    BOOST_CHECK(!board.insertPlate(3, 3));  // Centre du plateau

    for (int i = 0; i < 7; ++i) {
        for (int j = 0; j < 7; ++j) {
            BOOST_CHECK(plateau[i][j].get() == avant[i][j]);
        }
    }
    BOOST_CHECK(board.getMasterplate().hasTreasure(Treasure::GHOST));
}

BOOST_AUTO_TEST_CASE(Test_Board_Fixed_Plates_Orientation)
{
    Board board;
    const auto& plateau = board.getPlayground();

    auto verifier = [&plateau](int i, int j, bool nord, bool est, bool sud, bool ouest) {
        const auto& tuile = plateau[i][j];
        BOOST_CHECK_MESSAGE(
            tuile->getNorth() == nord && tuile->getEast() == est &&
            tuile->getSouth() == sud && tuile->getWest() == ouest,
            "Mauvaise orientation en (" << i << ", " << j << ")"
        );
    };

    // Coins : ouverts vers l'intérieur du plateau
    verifier(0, 0, false, true, true, false);
    verifier(0, 6, false, false, true, true);
    verifier(6, 0, true, true, false, false);
    verifier(6, 6, true, false, false, true);

    // Bords : fermés vers l'extérieur du plateau
    for (int k : {2, 4}) {
        verifier(0, k, false, true, true, true);
        verifier(6, k, true, true, false, true);
        verifier(k, 0, true, true, true, false);
        verifier(k, 6, true, false, true, true);
    }

    // Centre : une orientation différente pour chaque tuile
    verifier(2, 2, true, true, true, false);
    verifier(2, 4, false, true, true, true);
    verifier(4, 2, true, true, false, true);
    verifier(4, 4, true, false, true, true);
}

BOOST_AUTO_TEST_CASE(Test_Board_Load_Missing_File)
{
    Board board;
    auto& plateau = board.getPlayground();

    plateau[6][1]->setTreasure(Treasure::GHOST);
    BOOST_REQUIRE(board.insertPlate(0, 1));  // Le fantôme est sur la tuile libre

    const Plate* avant[7][7];
    for (int i = 0; i < 7; ++i) {
        for (int j = 0; j < 7; ++j) {
            avant[i][j] = plateau[i][j].get();
        }
    }

    board.load("fichier_inexistant.json");

    for (int i = 0; i < 7; ++i) {
        for (int j = 0; j < 7; ++j) {
            BOOST_CHECK(plateau[i][j].get() == avant[i][j]);
        }
    }
    BOOST_CHECK(board.getMasterplate().hasTreasure(Treasure::GHOST));
}

BOOST_AUTO_TEST_CASE(Test_Board_Display_Masterplate)
{
    Board board;
    auto& plateau = board.getPlayground();

    plateau[6][1] = std::make_unique<L>();
    BOOST_REQUIRE(board.insertPlate(0, 1));  // La tuile L devient la tuile libre

    std::ostringstream sortie;
    auto* ancien = std::cout.rdbuf(sortie.rdbuf());
    board.displayMasterplate();
    std::cout.rdbuf(ancien);

    BOOST_CHECK(sortie.str() == "└");
}

BOOST_AUTO_TEST_CASE(Test_Board_Display)
{
    Board board;
    auto& plateau = board.getPlayground();

    for (auto& ligne : plateau) {
        for (auto& tuile : ligne) {
            tuile.reset();
        }
    }
    plateau[0][0] = std::make_unique<L>();  // Joueur
    plateau[0][1] = std::make_unique<L>();  // Case atteignable
    plateau[0][2] = std::make_unique<L>();  // Objectif
    plateau[0][2]->setTreasure(Treasure::BAT);

    std::ostringstream sortie;
    auto* ancien = std::cout.rdbuf(sortie.rdbuf());
    board.display({{0, 0}, {0, 1}}, {{0, 0}}, Treasure::BAT);
    std::cout.rdbuf(ancien);
    const std::string texte = sortie.str();

    BOOST_CHECK(texte.find("\033[1;37;42m└") != std::string::npos);    // Joueur
    BOOST_CHECK(texte.find("\033[1;33m└") != std::string::npos);       // Case atteignable
    BOOST_CHECK(texte.find("\033[1;30;105m└") != std::string::npos);   // Objectif
    BOOST_CHECK(texte.find("\033[1;30;105m01") != std::string::npos);  // Numéro du trésor
    BOOST_CHECK(texte.find("\033[0m?") != std::string::npos);          // Tuile manquante
}

BOOST_AUTO_TEST_CASE(Test_Board_Save_Default_Filename)
{
    namespace fs = std::filesystem;
    const fs::path ancien = fs::current_path();
    const fs::path dossier = fs::temp_directory_path() / "test_board_save_default";
    Board board;

    // Dossier temporaire vide, pour ne pas toucher aux vraies sauvegardes
    fs::remove_all(dossier);
    fs::create_directory(dossier);
    fs::current_path(dossier);
    board.save("");
    fs::current_path(ancien);

    int nbFichiers = 0;
    for (const auto& fichier : fs::directory_iterator(dossier)) {
        BOOST_CHECK(fichier.path().filename().string().rfind("SavedGame_", 0) == 0);
        BOOST_CHECK(fichier.path().extension() == ".json");
        ++nbFichiers;
    }
    fs::remove_all(dossier);

    BOOST_CHECK(nbFichiers == 1);
}

BOOST_AUTO_TEST_CASE(Test_Board_Save_Invalid_Path)
{
    Board board;

    board.save("dossier_inexistant/partie.json");

    BOOST_CHECK(!std::ifstream("dossier_inexistant/partie.json").is_open());
}

BOOST_AUTO_TEST_CASE(Test_Board_Load_Invalid_Json)
{
    const char* fichier = "test_board_invalide.json";
    Board board;
    const Plate* avant = board.getPlayground()[3][3].get();

    std::ofstream(fichier) << "{ ceci n'est pas du JSON";
    board.load(fichier);
    std::remove(fichier);

    BOOST_CHECK(board.getPlayground()[3][3].get() == avant);
}

BOOST_AUTO_TEST_CASE(Test_Board_Load_Missing_Plates)
{
    const char* fichier = "test_board_incomplet.json";
    Board board;
    auto& plateau = board.getPlayground();

    // (0, 0) n'a aucune ouverture, les autres tuiles et la tuile libre manquent
    std::ofstream(fichier) << R"({"playground": [[{"north": false, "east": false,
                                                   "south": false, "west": false}]]})";
    board.load(fichier);
    std::remove(fichier);

    for (int i = 0; i < 7; ++i) {
        for (int j = 0; j < 7; ++j) {
            BOOST_CHECK(plateau[i][j] == nullptr);
        }
    }

    // La tuile insérée est la tuile libre : elle doit être vide aussi
    plateau[0][1] = std::make_unique<L>();
    BOOST_REQUIRE(board.insertPlate(0, 1));
    BOOST_CHECK(plateau[0][1] == nullptr);
}

BOOST_AUTO_TEST_CASE(Test_Board_Masterplate_Can_Be_Any_Type)
{
    bool vuI = false;
    bool vuT = false;
    bool vuL = false;

    // La tuile libre est aléatoire et rarement un T : on crée des plateaux
    // jusqu'à avoir vu les trois types.
    for (int essai = 0; essai < 100000 && !(vuI && vuT && vuL); ++essai) {
        Board board;
        const Plate tuile = board.getMasterplate();
        const int ouvertures = tuile.getNorth() + tuile.getEast() +
                               tuile.getSouth() + tuile.getWest();

        if (ouvertures == 3) {
            vuT = true;
        } else if (tuile.getNorth() == tuile.getSouth()) {
            vuI = true;
        } else {
            vuL = true;
        }
    }

    BOOST_CHECK(vuI);
    BOOST_CHECK(vuT);
    BOOST_CHECK(vuL);
}
