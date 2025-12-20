#include "eval.hpp"
#include "board.hpp"
#include <cmath>

long long evalfunc(const GameState& game) {
    long long value = 0ll;
    for (long long i = 0; i < 36; ++i) {
        for (long long j = 0; j < 36; ++j) {
            std::tuple<std::string, bool, bool> piece = game.pieces[i][j];
            if (std::get<0>(piece) == "") continue;
            bool pieceColor = std::get<1>(piece);
            if (pieceColor) {
                value += (800ll - std::abs(2ll * i - 37ll)) * (700ll - std::abs(2ll * j - 37ll));
            } else {
                value -= (800ll - std::abs(2ll * i - 37ll)) * (700ll - std::abs(2ll * j - 37ll));
            }
            if (std::get<0>(piece) == "K") {
                if (pieceColor) {
                    value += 100000000ll;
                } else {
                    value -= 100000000ll;
                }
            }
            if (std::get<0>(piece) == "CP") {
                if (pieceColor) {
                    value += 110000000ll;
                } else {
                    value -= 110000000ll;
                }
            }
        }
    }
    return value;
}