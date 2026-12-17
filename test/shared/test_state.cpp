#include <boost/test/unit_test.hpp>
#include "../../src/shared/state/Player.h"
#include "../../src/shared/state/State.h"
#include <array>
#include <memory>
#include <mutex>
#include <typeinfo>
#include <vector>

using namespace state;

static void ajouterJoueurs(State& state)
{
    auto& joueurs = state.getPlayers();

    joueurs.clear();
    joueurs.push_back(std::make_shared<Player>(0, 0));
    joueurs.push_back(std::make_shared<Player>(6, 6));
}

BOOST_AUTO_TEST_CASE(Test_State_Initialization)
{
    std::mutex mutex;
    State state(mutex);
    ajouterJoueurs(state);
    const auto& joueurs = state.getPlayers();

    BOOST_REQUIRE(joueurs.size() == 2);
    BOOST_REQUIRE(joueurs[0] != nullptr);
    BOOST_REQUIRE(joueurs[1] != nullptr);
    BOOST_CHECK((joueurs[0]->getPosition() == std::array<int, 2>{0, 0}));
    BOOST_CHECK((joueurs[1]->getPosition() == std::array<int, 2>{6, 6}));

    BOOST_CHECK(state.getCurrentPlayer() == 0);
    BOOST_CHECK(state.getPhase() == INSERT_PIECE);
}

BOOST_AUTO_TEST_CASE(Test_State_VerifyMovementValidity)
{
    std::mutex mutex;
    State state(mutex);
    const std::vector<std::array<int, 2>> atteignables = {{0, 0}, {0, 1}, {2, 3}};

    BOOST_CHECK(state.verifyMovementValidity(0, 0, atteignables));   
    BOOST_CHECK(state.verifyMovementValidity(2, 3, atteignables));   

    BOOST_CHECK(!state.verifyMovementValidity(3, 2, atteignables));  
    BOOST_CHECK(!state.verifyMovementValidity(2, 1, atteignables));  
    BOOST_CHECK(!state.verifyMovementValidity(0, 0, {}));            
}

BOOST_AUTO_TEST_CASE(Test_State_Verify_Valid_Insertion)
{
    std::mutex mutex;
    State state(mutex);

    for (int i = 1; i <= 5; i += 2) {
        BOOST_CHECK(state.verifyInsertValidity(0, i));  // Bord du haut
        BOOST_CHECK(state.verifyInsertValidity(i, 0));  // Bord de gauche
        BOOST_CHECK(state.verifyInsertValidity(6, i));  // Bord du bas
        BOOST_CHECK(state.verifyInsertValidity(i, 6));  // Bord de droite
    }
}

BOOST_AUTO_TEST_CASE(Test_State_Verify_Invalid_Insertion)
{
    std::mutex mutex;
    State state(mutex);

    BOOST_CHECK(!state.verifyInsertValidity(0, 0));   // Coin
    BOOST_CHECK(!state.verifyInsertValidity(0, 2));   // Indice pair sur le bord du haut
    BOOST_CHECK(!state.verifyInsertValidity(3, 3));   // Centre du plateau
    BOOST_CHECK(!state.verifyInsertValidity(-1, 3));  // Ligne hors de la grille
    BOOST_CHECK(!state.verifyInsertValidity(3, 7));   // Colonne hors de la grille
}

BOOST_AUTO_TEST_CASE(Test_State_ApplyInsertion_Moves_Column)
{
    std::mutex mutex;
    State state(mutex);
    ajouterJoueurs(state);
    auto& joueurs = state.getPlayers();

    joueurs[0]->move(2, 1); 
    joueurs[1]->move(0, 3);  

    BOOST_CHECK(state.applyInsertion(0, 1));  
    BOOST_CHECK((joueurs[0]->getPosition() == std::array<int, 2>{3, 1}));
    BOOST_CHECK((joueurs[1]->getPosition() == std::array<int, 2>{0, 3}));

    BOOST_CHECK(state.applyInsertion(6, 1));  
    BOOST_CHECK((joueurs[0]->getPosition() == std::array<int, 2>{2, 1}));
    BOOST_CHECK((joueurs[1]->getPosition() == std::array<int, 2>{0, 3}));
}

BOOST_AUTO_TEST_CASE(Test_State_ApplyInsertion_Moves_Row)
{
    std::mutex mutex;
    State state(mutex);
    ajouterJoueurs(state);
    auto& joueurs = state.getPlayers();

    joueurs[0]->move(3, 2); 
    joueurs[1]->move(5, 0);  

    BOOST_CHECK(state.applyInsertion(3, 0));  
    BOOST_CHECK((joueurs[0]->getPosition() == std::array<int, 2>{3, 3}));
    BOOST_CHECK((joueurs[1]->getPosition() == std::array<int, 2>{5, 0}));

    BOOST_CHECK(state.applyInsertion(3, 6));  
    BOOST_CHECK((joueurs[0]->getPosition() == std::array<int, 2>{3, 2}));
    BOOST_CHECK((joueurs[1]->getPosition() == std::array<int, 2>{5, 0}));
}

BOOST_AUTO_TEST_CASE(Test_State_ApplyInsertion_Wraps_Players)
{
    std::mutex mutex;
    State state(mutex);
    ajouterJoueurs(state);
    auto& joueurs = state.getPlayers();

    joueurs[0]->move(6, 1);
    joueurs[1]->move(3, 0);

    BOOST_CHECK(state.applyInsertion(0, 1));
    BOOST_CHECK((joueurs[0]->getPosition() == std::array<int, 2>{0, 1}));

    BOOST_CHECK(state.applyInsertion(3, 6));
    BOOST_CHECK((joueurs[1]->getPosition() == std::array<int, 2>{3, 6}));

    BOOST_CHECK(state.applyInsertion(6, 1));
    BOOST_CHECK((joueurs[0]->getPosition() == std::array<int, 2>{6, 1}));

    BOOST_CHECK(state.applyInsertion(3, 0));
    BOOST_CHECK((joueurs[1]->getPosition() == std::array<int, 2>{3, 0}));
}

BOOST_AUTO_TEST_CASE(Test_State_ApplyInsertion_Invalid)
{
    std::mutex mutex;
    State state(mutex);
    ajouterJoueurs(state);
    auto& joueurs = state.getPlayers();

    joueurs[0]->move(3, 3);
    joueurs[1]->move(0, 2);

    BOOST_CHECK(!state.applyInsertion(0, 0));
    BOOST_CHECK(!state.applyInsertion(0, 2));
    BOOST_CHECK(!state.applyInsertion(3, 3));
    BOOST_CHECK(!state.applyInsertion(-1, 3));

    BOOST_CHECK((joueurs[0]->getPosition() == std::array<int, 2>{3, 3}));
    BOOST_CHECK((joueurs[1]->getPosition() == std::array<int, 2>{0, 2}));
}

BOOST_AUTO_TEST_CASE(Test_State_ObtainTreasure)
{
    std::mutex mutex;
    State state(mutex);
    ajouterJoueurs(state);
    auto& joueur = state.getPlayers()[0];
    auto& plateau = state.getBoard().getPlayground();

    const std::vector<Treasure> tresors = {Treasure::DRAGON, Treasure::GHOST};
    joueur->setTreasureList(tresors);
    joueur->move(2, 3);

    plateau[2][3]->setTreasure(Treasure::GHOST);
    BOOST_CHECK(!state.obtainTreasure(0));
    BOOST_CHECK(joueur->getTreasureIndex() == 0);

    plateau[2][3]->setTreasure(Treasure::DRAGON);
    BOOST_CHECK(state.obtainTreasure(0));
    BOOST_CHECK(joueur->getTreasureIndex() == 1);
    BOOST_CHECK(joueur->getCurrentTreasure() == Treasure::GHOST);

    BOOST_CHECK(!state.obtainTreasure(0));
    BOOST_CHECK(joueur->getTreasureIndex() == 1);

    BOOST_CHECK(!state.obtainTreasure(-1));
    BOOST_CHECK(!state.obtainTreasure(2));
}

BOOST_AUTO_TEST_CASE(Test_State_Copy)
{
    std::mutex mutex;
    State state(mutex);
    ajouterJoueurs(state);
    auto& joueurs = state.getPlayers();

    joueurs[0]->move(2, 3);
    state.getBoard().getPlayground()[2][3]->setTreasure(Treasure::DRAGON);

    State copie(state);
    auto& joueursCopie = copie.getPlayers();

    for (int k = 0; k < 2; ++k) {
        BOOST_REQUIRE(joueursCopie[k] != nullptr);
        BOOST_CHECK(joueursCopie[k] != joueurs[k]);
        BOOST_CHECK(typeid(*joueursCopie[k]) == typeid(*joueurs[k]));
        BOOST_CHECK(joueursCopie[k]->getPosition() == joueurs[k]->getPosition());
    }
    BOOST_CHECK(copie.getBoard().hasTreasureAt(2, 3, Treasure::DRAGON));

    joueursCopie[0]->move(4, 5);
    copie.getBoard().getPlayground()[2][3]->setTreasure(Treasure::GHOST);

    BOOST_CHECK((joueurs[0]->getPosition() == std::array<int, 2>{2, 3}));
    BOOST_CHECK(state.getBoard().hasTreasureAt(2, 3, Treasure::DRAGON));
}

BOOST_AUTO_TEST_CASE(Test_State_AdvanceTurn_Insert_To_Move)
{
    std::mutex mutex;
    State state(mutex);
    ajouterJoueurs(state);
    const auto position = state.getPlayers()[1]->getPosition();

    state.advanceTurn();

    BOOST_CHECK(state.getPhase() == MOVE);
    BOOST_CHECK(state.getCurrentPlayer() == 0);
    BOOST_CHECK(state.getPlayers()[1]->getPosition() == position);
}

BOOST_AUTO_TEST_CASE(Test_State_AdvanceTurn_Next_Player)
{
    std::mutex mutex;
    State state(mutex);
    ajouterJoueurs(state);

    state.advanceTurn();
    state.advanceTurn();
    BOOST_CHECK(state.getCurrentPlayer() == 1);
    BOOST_CHECK(state.getPhase() == INSERT_PIECE);

    state.advanceTurn();
    state.advanceTurn();
    BOOST_CHECK(state.getCurrentPlayer() == 0);
    BOOST_CHECK(state.getPhase() == INSERT_PIECE);
}
