#include "board.hpp"
#include "tsfen.hpp"

#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
#include <iostream>

std::vector<std::vector<std::string>> splitString(const std::string& input) {
    std::vector<std::vector<std::string>> result;
    std::stringstream outerStream(input);
    std::string outerToken;
    
    // Split by '/' for outer vector
    while (std::getline(outerStream, outerToken, '/')) {
        std::vector<std::string> innerVector;
        std::stringstream innerStream(outerToken);
        std::string innerToken;
        
        // Split by ',' for inner vector
        while (std::getline(innerStream, innerToken, ',')) {
            innerVector.push_back(innerToken);
        }
        
        result.push_back(innerVector);
    }
    
    return result;
}

GameState TSFEN_init(std::string tsfen) {
    std::tuple<std::string, bool, bool> pieces[36][36];
    std::vector<std::vector<std::string>> piece_ir = splitString(tsfen);

    std::string num = "";
    while (tsfen.back() != ' ') {
        num += tsfen.back();
        tsfen.pop_back();
    }
    std::reverse(num.begin(), num.end());
    tsfen.pop_back(); // remove the space
    bool turn = (num == "0");

    std::string defaulter = "";
    bool default_col = false;
    int counter = 0;
    for (int i = 0; i < 36; ++i) {
        int l = 0;
        for (int j = 35; j >= 0; --j) {
            if (counter > 0) {
                pieces [j][i] = std::make_tuple(defaulter, default_col, false);
                --counter;
                continue;
            }
            std::string piece_str = piece_ir[i][l];
            ++l;
            if (piece_str [0] == '+') {
                bool col = (piece_str[1] >= 'a' && piece_str[1] <= 'z');
                piece_str = piece_str.substr(1);
                if (col) {
                    for (char & c : piece_str) c = toupper(c);
                }
                pieces [j][i] = std::make_tuple(piece_str, col, true);
            } else if (piece_str[0] >= '1' && piece_str[0] <= '9') {
                counter = std::stoi(piece_str) - 1;
                defaulter = "";
                pieces [j][i] = std::make_tuple(defaulter, false, false);
            } else if (piece_str.back() >= '0' && piece_str.back() <= '9') {
                std::string copied = piece_str;
                std::string newnum = "";
                while (copied.back() >= '0' && copied.back() <= '9') {
                    newnum += copied.back();
                    copied.pop_back();
                }
                std::reverse(newnum.begin(), newnum.end());
                counter = std::stoi(newnum) - 1;
                defaulter = copied;
                default_col = (defaulter[0] >= 'a' && defaulter[0] <= 'z');
                for (char & c : defaulter) {
                    if (c >= 'a' && c <= 'z') {
                        c = toupper(c);
                    }
                }
                pieces [j][i] = std::make_tuple(defaulter, default_col, false);
            } else {
                bool col = (piece_str[0] >= 'a' && piece_str[0] <= 'z');
                if (col) {
                    for (char & c : piece_str) c = toupper(c);
                }
                pieces [j][i] = std::make_tuple(piece_str, col, false);
            }
        }
    }
    
    return GameState(pieces, turn);
}