#ifndef SEARCH_HPP_
#define SEARCH_HPP_

#include<vector>
#include<string>

#include "board.hpp"
#include "movegen.hpp"
#include "movements.hpp"
#include "makemove.hpp"
#include "eval.hpp"

std::vector<std::string> searchBestMove(const GameState& game);

#endif