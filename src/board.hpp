#ifndef BOARD_HPP_
#define BOARD_HPP_

#include<string>

// 1 - sente
// 0 - gote

// type, is_sente, is_promoted

class GameState {
public:
    std::tuple<std::string, bool, bool> pieces[36][36];
    bool turn;

    GameState(std::tuple<std::string, bool, bool> pieces[36][36], bool turn);
};

std::pair<int, int> stringToSquare(const std::string& square);

#endif