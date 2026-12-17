#include "GameService.h"
#include <ostream>
#include "GameService.h"
#include "state/State.h"
#include "state/Player.h"

using namespace server;
namespace http = boost::beast::http;
namespace json = boost::json;
namespace {
    // donne accès en lecture aux attributs protégés de Plate
    struct PlateAccess : state::Plate {
        using Plate::North;  using Plate::South;
        using Plate::East;   using Plate::West;
        using Plate::rotation;  using Plate::treasure;
    };

    json::value plateToJson(const state::Plate& p) {
        return {{"n", p.*&PlateAccess::North}, {"s", p.*&PlateAccess::South},
                {"e", p.*&PlateAccess::East},  {"w", p.*&PlateAccess::West},
                {"rotation", p.*&PlateAccess::rotation},
                {"treasure", static_cast<int>(p.*&PlateAccess::treasure)}};
    }
}

GameService::GameService() : AbstractService("/game"), game_id_(1) {}

http::status GameService::post(json::value& out, const json::value&)
{
    std::lock_guard<std::mutex> lock(mutex_);
    current_games_[game_id_] = std::make_unique<GameServer>();
    current_games_[game_id_]->state.getPlayers().clear();
    out = json::object{{"id", game_id_++}};
    return http::status::created;
}

http::status GameService::get(json::value& out, std::optional<int> id) const
{
    std::lock_guard<std::mutex> lock(mutex_);

    if (!id) {   // GET /game : liste des parties
        json::array games;
        for (const auto& [gameId, g] : current_games_)
            games.push_back(json::object{
                {"id", gameId},
                {"players", g->state.getPlayers().size()},
                {"started", g->started}});
        out = json::object{{"games", games}};
        return http::status::ok;
    }

    if (!current_games_.count(*id))
        throw ServiceException(http::status::not_found, "Partie inconnue");
    GameServer& game = *current_games_.at(*id);

    json::array grid;   // les 49 cases, ligne par ligne
    for (const auto& row : game.state.getBoard().getPlayground())
        for (const auto& plate : row)
            grid.push_back(plateToJson(*plate));

    json::array positions;
    for (const auto& player : game.state.getPlayers())
        positions.push_back(json::value_from(player->getPosition()));

    out = json::object{
        {"version", game.version},
        {"currentPlayer", game.state.getCurrentPlayer()},
        {"phase", static_cast<int>(game.state.getPhase())},
        {"masterplate", plateToJson(game.state.getBoard().getMasterplate())},
        {"grid", grid},
        {"players", positions}};
    return http::status::ok;
}

http::status GameService::patch(std::optional<int> id, const json::value& in)
{
    std::lock_guard<std::mutex> lock(mutex_);
    if (!id || !current_games_.count(*id))
        throw ServiceException(http::status::not_found, "Partie inconnue");

    GameServer& game = *current_games_.at(*id);
    auto& state = game.state;
    auto& players = state.getPlayers();
    const json::object& cmd = in.as_object();
    const auto& action = cmd.at("action").as_string();

    if (action == "join") {
        if (game.started || players.size() >= 4)
            throw ServiceException(http::status::bad_request, "Impossible de rejoindre");
        const int corners[4][2] = {{0, 0}, {6, 6}, {0, 6}, {6, 0}};
        const auto n = players.size();
        players.push_back(std::make_shared<state::Player>(corners[n][0], corners[n][1]));
    } else if (action == "start") {
        if (game.started || players.size() < 2)
            throw ServiceException(http::status::bad_request, "Impossible de commencer");
        state.dealTreasures();
        game.started = true;
    } else {
        if (!game.started || cmd.at("player").to_number<int>() != state.getCurrentPlayer())
            throw ServiceException(http::status::forbidden, "Ce n'est pas ton tour");

        const bool inserting = state.getPhase() == state::TurnPhase::INSERT_PIECE;

        if (action == "rotate" && inserting) {
            state.getBoard().turnMasterplate();
        } else if (action == "insert" && inserting) {
            const int i = cmd.at("i").to_number<int>();
            const int j = cmd.at("j").to_number<int>();
            if (i < 0 || i > 6 || j < 0 || j > 6 || !state.applyInsertion(i, j)){
                throw ServiceException(http::status::bad_request, "Insertion interdite");
            }
            state.advanceTurn();
        } else if (action == "move" && !inserting) {
            const int i = cmd.at("i").to_number<int>();
            const int j = cmd.at("j").to_number<int>();
            const int player = state.getCurrentPlayer();
            const auto pos = players.at(player)->getPosition();
            const auto path = state.getBoard().searchPath(pos[0], pos[1]);
            if (!state.verifyMovementValidity(i, j, path))
                throw ServiceException(http::status::bad_request, "Case inaccessible");
            players.at(player)->move(i, j);
            state.obtainTreasure(player);
            state.advanceTurn();
        } else {
            throw ServiceException(http::status::bad_request, "Action impossible");
        }
    }

    ++game.version;
    return http::status::no_content;
}