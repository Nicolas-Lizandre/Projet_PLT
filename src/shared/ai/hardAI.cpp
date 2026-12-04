//
// Created by tompi on 27/11/2026.
//

#include "hardAI.h"

#include <algorithm>
#include <iostream>
#include <ostream>
#include <random>

using namespace std;
using namespace state;

ai::hardAI::hardAI() {
}


double ai::hardAI::evaluateNode(State &state) {
    auto player = state.getPlayers()[state.getCurrentPlayer()];
    auto treasure_index = player->getTreasureIndex();
    auto treasure_list = player->getTreasureList();
    auto position = player->getPosition();
    std::array<int, 2> target;
    if (treasure_index < treasure_list.size()) {
        target = state.getBoard().findTreasure(treasure_list[treasure_index]);
    }
    else {
        target = player->getStarting_position();
    }
    if (target[0] == -1) {
        return 100000;
    }
    int distance = abs(position[0] - target[0]) +abs(position[1] - target[1]);
    return distance;
}

vector<ai::hardAI::Node> ai::hardAI::generateNodes(Node &node) {
    vector<Node> successors;
    State state (*node.state);
    auto player = state.getPlayers()[state.getCurrentPlayer()];
    auto treasure_index = player->getTreasureIndex();
    auto treasure_list = player->getTreasureList();
    const vector<std::array<int, 2>> legal_inserts = {
        {0, 1}, {0, 3}, {0, 5},
        {6, 1}, {6, 3}, {6, 5},
        {1, 0}, {3, 0}, {5, 0},
        {1, 6}, {3, 6}, {5, 6}
    };
    for (auto potentialinsert : legal_inserts) {
        for (int rotation = 0; rotation < 4; rotation++) {
            State temp(*node.state);
            for (int i = 0; i < rotation; i++) {
                temp.getBoard().turnMasterplate();
            }
            temp.applyInsertion(potentialinsert[0],potentialinsert[1]);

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
                    target = player->getStarting_position();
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


std::array<int, 2> ai::hardAI::chooseInsert(State &state) {
    const int DEPTH = 3;
    const int BEAM_WIDTH = 30;
    Action startAction;
    startAction.destination={-1,-1};
    startAction.col=-1;
    startAction.row=-1;
    startAction.rotation=-1;
    Node root(std::make_shared<State>(state),startAction,evaluateNode(state));
    std::vector<Node> beam = {root};
    for (int depth = 0; depth < DEPTH; depth++) {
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
    return insert;
}

std::array<int, 2> ai::hardAI::chooseMovement(std::vector<std::array<int, 2> > reachable, State &state) {
    return bestMovement;
}


