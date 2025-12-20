#ifndef MAKEMOVE_HPP_
#define MAKEMOVE_HPP_

#include "board.hpp"
#include "movements.hpp"

#include<vector>
#include<string>

void makeMove(GameState& game, const std::vector<std::string>& moveCommands);

#endif