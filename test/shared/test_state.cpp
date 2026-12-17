#include <boost/test/unit_test.hpp>
#include "../../src/shared/state/Player.h"
#include "../../src/shared/state/State.h"
#include <array>
#include <memory>
#include <mutex>
#include <set>
#include <typeinfo>
#include <vector>

using namespace state;

static void addPlayers(State& state)
{
    auto& players = state.getPlayers();

    players.clear();
    players.push_back(std::make_shared<Player>(0, 0));
    players.push_back(std::make_shared<Player>(6, 6));
}

BOOST_AUTO_TEST_CASE(Test_State_Initialization)
{
    std::mutex mutex;
    State state(mutex);
    addPlayers(state);
    const auto& players = state.getPlayers();

    BOOST_REQUIRE(players.size() == 2);
    BOOST_REQUIRE(players[0] != nullptr);
    BOOST_REQUIRE(players[1] != nullptr);
    BOOST_CHECK((players[0]->getPosition() == std::array<int, 2>{0, 0}));
    BOOST_CHECK((players[1]->getPosition() == std::array<int, 2>{6, 6}));

    BOOST_CHECK(state.getCurrentPlayer() == 0);
    BOOST_CHECK(state.getPhase() == INSERT_PIECE);
}

BOOST_AUTO_TEST_CASE(Test_State_VerifyMovementValidity)
{
    std::mutex mutex;
    State state(mutex);
    const std::vector<std::array<int, 2>> reachable = {{0, 0}, {0, 1}, {2, 3}};

    BOOST_CHECK(state.verifyMovementValidity(0, 0, reachable));   
    BOOST_CHECK(state.verifyMovementValidity(2, 3, reachable));   

    BOOST_CHECK(!state.verifyMovementValidity(3, 2, reachable));  
    BOOST_CHECK(!state.verifyMovementValidity(2, 1, reachable));  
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
    addPlayers(state);
    auto& players = state.getPlayers();

    players[0]->move(2, 1); 
    players[1]->move(0, 3);  

    BOOST_CHECK(state.applyInsertion(0, 1));  
    BOOST_CHECK((players[0]->getPosition() == std::array<int, 2>{3, 1}));
    BOOST_CHECK((players[1]->getPosition() == std::array<int, 2>{0, 3}));

    BOOST_CHECK(state.applyInsertion(6, 1));  
    BOOST_CHECK((players[0]->getPosition() == std::array<int, 2>{2, 1}));
    BOOST_CHECK((players[1]->getPosition() == std::array<int, 2>{0, 3}));
}

BOOST_AUTO_TEST_CASE(Test_State_ApplyInsertion_Moves_Row)
{
    std::mutex mutex;
    State state(mutex);
    addPlayers(state);
    auto& players = state.getPlayers();

    players[0]->move(3, 2); 
    players[1]->move(5, 0);  

    BOOST_CHECK(state.applyInsertion(3, 0));  
    BOOST_CHECK((players[0]->getPosition() == std::array<int, 2>{3, 3}));
    BOOST_CHECK((players[1]->getPosition() == std::array<int, 2>{5, 0}));

    BOOST_CHECK(state.applyInsertion(3, 6));  
    BOOST_CHECK((players[0]->getPosition() == std::array<int, 2>{3, 2}));
    BOOST_CHECK((players[1]->getPosition() == std::array<int, 2>{5, 0}));
}

BOOST_AUTO_TEST_CASE(Test_State_ApplyInsertion_Wraps_Players)
{
    std::mutex mutex;
    State state(mutex);
    addPlayers(state);
    auto& players = state.getPlayers();

    players[0]->move(6, 1);
    players[1]->move(3, 0);

    BOOST_CHECK(state.applyInsertion(0, 1));
    BOOST_CHECK((players[0]->getPosition() == std::array<int, 2>{0, 1}));

    BOOST_CHECK(state.applyInsertion(3, 6));
    BOOST_CHECK((players[1]->getPosition() == std::array<int, 2>{3, 6}));

    BOOST_CHECK(state.applyInsertion(6, 1));
    BOOST_CHECK((players[0]->getPosition() == std::array<int, 2>{6, 1}));

    BOOST_CHECK(state.applyInsertion(3, 0));
    BOOST_CHECK((players[1]->getPosition() == std::array<int, 2>{3, 0}));
}

BOOST_AUTO_TEST_CASE(Test_State_ApplyInsertion_Invalid)
{
    std::mutex mutex;
    State state(mutex);
    addPlayers(state);
    auto& players = state.getPlayers();

    players[0]->move(3, 3);
    players[1]->move(0, 2);

    BOOST_CHECK(!state.applyInsertion(0, 0));
    BOOST_CHECK(!state.applyInsertion(0, 2));
    BOOST_CHECK(!state.applyInsertion(3, 3));
    BOOST_CHECK(!state.applyInsertion(-1, 3));

    BOOST_CHECK((players[0]->getPosition() == std::array<int, 2>{3, 3}));
    BOOST_CHECK((players[1]->getPosition() == std::array<int, 2>{0, 2}));
}

BOOST_AUTO_TEST_CASE(Test_State_ObtainTreasure)
{
    std::mutex mutex;
    State state(mutex);
    addPlayers(state);
    auto& player = state.getPlayers()[0];
    auto& playground = state.getBoard().getPlayground();

    const std::vector<Treasure> treasures = {Treasure::DRAGON, Treasure::GHOST};
    player->setTreasureList(treasures);
    player->move(2, 3);

    playground[2][3]->setTreasure(Treasure::GHOST);
    BOOST_CHECK(!state.obtainTreasure(0));
    BOOST_CHECK(player->getTreasureIndex() == 0);

    playground[2][3]->setTreasure(Treasure::DRAGON);
    BOOST_CHECK(state.obtainTreasure(0));
    BOOST_CHECK(player->getTreasureIndex() == 1);
    BOOST_CHECK(player->getCurrentTreasure() == Treasure::GHOST);

    BOOST_CHECK(!state.obtainTreasure(0));
    BOOST_CHECK(player->getTreasureIndex() == 1);

    BOOST_CHECK(!state.obtainTreasure(-1));
    BOOST_CHECK(!state.obtainTreasure(2));
}

BOOST_AUTO_TEST_CASE(Test_State_Copy)
{
    std::mutex mutex;
    State state(mutex);
    addPlayers(state);
    auto& players = state.getPlayers();

    players[0]->move(2, 3);
    state.getBoard().getPlayground()[2][3]->setTreasure(Treasure::DRAGON);

    State copy(state);
    auto& copyPlayers = copy.getPlayers();

    for (int k = 0; k < 2; ++k) {
        BOOST_REQUIRE(copyPlayers[k] != nullptr);
        BOOST_CHECK(copyPlayers[k] != players[k]);
        BOOST_CHECK(typeid(*copyPlayers[k]) == typeid(*players[k]));
        BOOST_CHECK(copyPlayers[k]->getPosition() == players[k]->getPosition());
    }
    BOOST_CHECK(copy.getBoard().hasTreasureAt(2, 3, Treasure::DRAGON));

    copyPlayers[0]->move(4, 5);
    copy.getBoard().getPlayground()[2][3]->setTreasure(Treasure::GHOST);

    BOOST_CHECK((players[0]->getPosition() == std::array<int, 2>{2, 3}));
    BOOST_CHECK(state.getBoard().hasTreasureAt(2, 3, Treasure::DRAGON));
}

BOOST_AUTO_TEST_CASE(Test_State_AdvanceTurn_Insert_To_Move)
{
    std::mutex mutex;
    State state(mutex);
    addPlayers(state);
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
    addPlayers(state);

    state.advanceTurn();
    state.advanceTurn();
    BOOST_CHECK(state.getCurrentPlayer() == 1);
    BOOST_CHECK(state.getPhase() == INSERT_PIECE);

    state.advanceTurn();
    state.advanceTurn();
    BOOST_CHECK(state.getCurrentPlayer() == 0);
    BOOST_CHECK(state.getPhase() == INSERT_PIECE);
}

BOOST_AUTO_TEST_CASE(Test_State_DealTreasures)
{
    std::mutex mutex;
    State state(mutex);
    addPlayers(state);

    state.dealTreasures();

    std::set<Treasure> dealt;
    for (const auto& player : state.getPlayers()) {
        const std::vector<Treasure> treasures = player->getTreasureList();

        BOOST_CHECK(treasures.size() == 12);
        BOOST_CHECK(player->getTreasureIndex() == 0);
        dealt.insert(treasures.begin(), treasures.end());
    }

    BOOST_CHECK(dealt.size() == 24);
    BOOST_CHECK(dealt.count(Treasure::NONE) == 0);
}

BOOST_AUTO_TEST_CASE(Test_State_SetCurrentPlayer)
{
    std::mutex mutex;
    State state(mutex);
    addPlayers(state);

    state.setCurrentPlayer(1);
    BOOST_CHECK(state.getCurrentPlayer() == 1);
    BOOST_CHECK(state.getPhase() == INSERT_PIECE);

    state.advanceTurn();
    state.advanceTurn();
    BOOST_CHECK(state.getCurrentPlayer() == 0);
}
