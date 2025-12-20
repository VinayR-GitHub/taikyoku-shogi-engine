#include "board.hpp"
#include "movegen.hpp"
#include "movements.hpp"
#include "makemove.hpp"
#include "eval.hpp"
#include "search.hpp"
#include <iostream>

std::vector<std::string> searchBestMove(const GameState& game) {
    bool side = game.turn;
    std::vector<std::vector<std::string>> possibleMoves = generateMoves(game);
    std::vector<std::string> bestMove = possibleMoves[0];
    long long bestEval = side ? -1000000000000ll : 1000000000000ll;
    for (auto& move : possibleMoves) {
        GameState newGame = game;
        makeMove(newGame, move);
        long long eval = evalfunc(newGame);
        if (side) {
            if (eval > bestEval) {
                bestEval = eval;
                bestMove = move;
            }
        } else {
            if (eval < bestEval) {
                bestEval = eval;
                bestMove = move;
            }
        }
    }
    return bestMove;
}