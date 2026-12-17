//
// Created by tompi on 17/12/2026.
//

#include "harderAI.h"

#include <algorithm>
#include <iostream>
#include <ostream>
#include <random>
#include <limits>

using namespace std;
using namespace state;

#define BEAM_WIDTH 30
#define BEAM_DEPTH 3

ai::harderAI::harderAI() {
}

int ai::harderAI::evaluatePlayersReach(State &state) {
    auto players= state.getPlayers();
    auto player_number = players.size();
    auto board = state.getBoard();
    int reachable_positions =0;
    for (auto player: players) {
        if (player != state.getPlayers()[state.getCurrentPlayer()]) {
            auto position = player->getPosition();
            reachable_positions += board.searchPath(position[0],position[1]).size();
        }
    }
    return reachable_positions/(2*(player_number-1));
}


double ai::harderAI::evaluateNode(State &state) {
    auto player = state.getPlayers()[state.getCurrentPlayer()];
    auto treasure_index = player->getTreasureIndex();
    auto treasure_list = player->getTreasureList();
    auto position = player->getPosition();
    auto & board= state.getBoard();
    std::array<int, 2> target;
    if (treasure_index < treasure_list.size()) {
        target = board.findTreasure(treasure_list[treasure_index]);
    }
    else {
        target = player->getStarting_position();
    }
    if (target[0] == -1) { // treasure not on the playground
        return std::numeric_limits<int>::max();
    }
    int distance = abs(position[0] - target[0]) + abs(position[1] - target[1]);
    int reachable_positions = evaluatePlayersReach(state);
    return distance+reachable_positions;
}

vector<ai::harderAI::Node> ai::harderAI::generateNodes(Node &node) {
    vector<Node> successors;
    State state (*node.state);
    auto player = state.getPlayers()[state.getCurrentPlayer()];
    auto treasure_index = player->getTreasureIndex();
    auto treasure_list = player->getTreasureList();

    for (auto potentialinsert : state.getBoard().legal_inserts) {
        for (int rotation = 0; rotation < 4; rotation++) {
            State temp(*node.state);
            for (int i = 0; i < rotation; i++) {
                temp.getBoard().turnMasterplate();
            }
            if (!temp.applyInsertion(potentialinsert[0], potentialinsert[1])) {
                continue;
            }

            auto& board = temp.getBoard();

            auto player = temp.getPlayers()[temp.getCurrentPlayer()];
            auto pos = player->getPosition();
            auto reachable = board.searchPath(pos[0],pos[1]);
            for (auto destination : reachable) {
                State nextState = temp;
                auto nextPlayer = nextState.getPlayers()[nextState.getCurrentPlayer()];

                nextPlayer->move(destination[0],destination[1]);
                std::array<int, 2> target;
                if (treasure_index < treasure_list.size()) {
                    target = nextState.getBoard().findTreasure(treasure_list[treasure_index]);
                }
                else {
                    target = nextPlayer->getStarting_position();
                }
                bool treasureReached =destination[0] == target[0] && destination[1] == target[1];

                Action act;
                if (node.firstAction.row == -1) {
                    act = {potentialinsert[0],potentialinsert[1],rotation,destination};
                }
                else {
                    act = node.firstAction;
                }
                Node child(std::make_shared<State>(nextState),act,evaluateNode(nextState));
                if (treasureReached){
                    successors.clear();
                    successors.push_back(child);
                    return successors;
                }
                successors.push_back(child);
            }
        }
    }
    return successors;
}


std::array<int, 2> ai::harderAI::chooseInsert(State &state) {
    Action startAction;
    startAction.destination={-1,-1};
    startAction.col=-1;
    startAction.row=-1;
    startAction.rotation=-1;
    Node root(std::make_shared<State>(state),startAction,evaluateNode(state));
    std::vector<Node> beam = {root};
    for (int depth = 0; depth < BEAM_DEPTH; depth++) {
        std::vector<Node> candidates;
        for (Node &node : beam) {
            auto successors = generateNodes(node);
            for (auto& successor : successors) {
                candidates.push_back(std::move(successor));
            }
        }
        if (candidates.empty()) {
            break;
        }
        auto treasureIt = std::find_if(candidates.begin(),candidates.end(),[](const Node& n) {return n.score == -1;});
        if (treasureIt != candidates.end()) {
            bestMovement = treasureIt->firstAction.destination;
            return {treasureIt->firstAction.row,treasureIt->firstAction.col};
        }

        std::sort(candidates.begin(),candidates.end(),[](const Node& a, const Node& b) {
                return a.score < b.score;
            }
        );
        if (candidates.size() > BEAM_WIDTH) {
            candidates.erase(candidates.begin() + BEAM_WIDTH,candidates.end());
        }

        beam = std::move(candidates);
    }
    bestMovement = beam.front().firstAction.destination;
    std::array<int, 2> insert ={beam.front().firstAction.row,beam.front().firstAction.col};
    for (int i=0; i<beam.front().firstAction.rotation; i++) {
        state.getBoard().turnMasterplate();
    }
    return insert;
}

std::array<int, 2> ai::harderAI::chooseMovement(State &state) {
    return bestMovement;
}


