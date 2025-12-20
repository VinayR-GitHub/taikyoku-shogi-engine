#include "movegen.hpp"
#include "board.hpp"
#include "movements.hpp"

#include<iostream>

std::string squareToString(int x, int y) {
    std::string square = "";
    switch(x) {
        case 0: square += '1'; break;
        case 1: square += '2'; break;
        case 2: square += '3'; break;
        case 3: square += '4'; break;
        case 4: square += '5'; break;
        case 5: square += '6'; break;
        case 6: square += '7'; break;
        case 7: square += '8'; break;
        case 8: square += '9'; break;
        case 9: square += "10"; break;
        case 10: square += "11"; break;
        case 11: square += "12"; break;
        case 12: square += "13"; break;
        case 13: square += "14"; break;
        case 14: square += "15"; break;
        case 15: square += "16"; break;
        case 16: square += "17"; break;
        case 17: square += "18"; break;
        case 18: square += "19"; break;
        case 19: square += "20"; break;
        case 20: square += "21"; break;
        case 21: square += "22"; break;
        case 22: square += "23"; break;
        case 23: square += "24"; break;
        case 24: square += "25"; break;
        case 25: square += "26"; break;
        case 26: square += "27"; break;
        case 27: square += "28"; break;
        case 28: square += "29"; break;
        case 29: square += "30"; break;
        case 30: square += "31"; break;
        case 31: square += "32"; break;
        case 32: square += "33"; break;
        case 33: square += "34"; break;
        case 34: square += "35"; break;
        case 35: square += "36"; break;
    }
    switch(y) {
        case 0: square += 'a'; break;
        case 1: square += 'b'; break;
        case 2: square += 'c'; break;
        case 3: square += 'd'; break;
        case 4: square += 'e'; break;
        case 5: square += 'f'; break;
        case 6: square += 'g'; break;
        case 7: square += 'h'; break;
        case 8: square += 'i'; break;
        case 9: square += 'j'; break;
        case 10: square += 'k'; break;
        case 11: square += 'l'; break;
        case 12: square += 'm'; break;
        case 13: square += 'n'; break;
        case 14: square += 'o'; break;
        case 15: square += 'p'; break;
        case 16: square += 'q'; break;
        case 17: square += 'r'; break;
        case 18: square += 's'; break;
        case 19: square += 't'; break;
        case 20: square += 'u'; break;
        case 21: square += 'v'; break;
        case 22: square += 'w'; break;
        case 23: square += 'x'; break;
        case 24: square += 'y'; break;
        case 25: square += 'z'; break;
        case 26: square += "aa"; break;
        case 27: square += "bb"; break;
        case 28: square += "cc"; break;
        case 29: square += "dd"; break;
        case 30: square += "ee"; break;
        case 31: square += "ff"; break;
        case 32: square += "gg"; break;
        case 33: square += "hh"; break;
        case 34: square += "ii"; break;
        case 35: square += "jj"; break;
    }
    return square;
}

std::vector<std::vector<std::string>> generateMoves(GameState game) {
    std::vector<std::vector<std::string>> moves;
    bool turn = game.turn;
    bool* mypieces = new bool[36 * 36];
    bool* opppieces = new bool[36 * 36];
    for (int i = 0; i < 36; i++) {
        for (int j = 0; j < 36; j++) {
            std::tuple<std::string, bool, bool> piece = game.pieces[i][j];
            if (std::get<0>(piece) != "") {
                if (std::get<1>(piece) == turn) {
                    mypieces[i * 36 + j] = true;
                    opppieces[i * 36 + j] = false;
                } else {
                    mypieces[i * 36 + j] = false;
                    opppieces[i * 36 + j] = true;
                }
            } else {
                mypieces[i * 36 + j] = false;
                opppieces[i * 36 + j] = false;
            }
        }
    }

    for (int i = 0; i < 36; i++) {
        for (int j = 0; j < 36; j++) {
            if (mypieces [i * 36 + j]) {
                std::tuple<std::string, bool, bool> piece = game.pieces[i][j];
                if (std::get<0>(piece) == "GG") {
                    // r2
                    int x = i; int y = j;
                    while (true) {
                        y += 1;
                        if (y > 35) break;
                        std::string destPiece = std::get<0>(game.pieces[x][y]);
                        if (destPiece == "K" || destPiece == "CP" || destPiece == "GG") {
                            break;
                        }
                        std::vector<std::string> move;
                        move.push_back(squareToString(i, j));
                        move.push_back(squareToString(x, y));
                        moves.push_back(move);
                    }
                    x = i; y = j;
                    while (true) {
                        y -= 1;
                        if (y < 0) break;
                        std::string destPiece = std::get<0>(game.pieces[x][y]);
                        if (destPiece == "K" || destPiece == "CP" || destPiece == "GG") {
                            break;
                        }
                        std::vector<std::string> move;
                        move.push_back(squareToString(i, j));
                        move.push_back(squareToString(x, y));
                        moves.push_back(move);
                    }
                    x = i; y = j;
                    while (true) {
                        x += 1;
                        if (x > 35) break;
                        std::string destPiece = std::get<0>(game.pieces[x][y]);
                        if (destPiece == "K" || destPiece == "CP" || destPiece == "GG") {
                            break;
                        }
                        std::vector<std::string> move;
                        move.push_back(squareToString(i, j));
                        move.push_back(squareToString(x, y));
                        moves.push_back(move);
                    }
                    x = i; y = j;
                    while (true) {
                        x -= 1;
                        if (x < 0) break;
                        std::string destPiece = std::get<0>(game.pieces[x][y]);
                        if (destPiece == "K" || destPiece == "CP" || destPiece == "GG") {
                            break;
                        }
                        std::vector<std::string> move;
                        move.push_back(squareToString(i, j));
                        move.push_back(squareToString(x, y));
                        moves.push_back(move);
                    }
                    x = i; y = j;
                    while (true) {
                        x -= 1;
                        y += 1;
                        if (y > 35) break;
                        if (x < 0) break;
                        std::string destPiece = std::get<0>(game.pieces[x][y]);
                        if (destPiece == "K" || destPiece == "CP" || destPiece == "GG") {
                            break;
                        }
                        std::vector<std::string> move;
                        move.push_back(squareToString(i, j));
                        move.push_back(squareToString(x, y));
                        moves.push_back(move);
                    }
                    x = i; y = j;
                    while (true) {
                        x += 1;
                        y += 1;
                        if (y > 35) break;
                        if (x > 35) break;
                        std::string destPiece = std::get<0>(game.pieces[x][y]);
                        if (destPiece == "K" || destPiece == "CP" || destPiece == "GG") {
                            break;
                        }
                        std::vector<std::string> move;
                        move.push_back(squareToString(i, j));
                        move.push_back(squareToString(x, y));
                        moves.push_back(move);
                    }
                    x = i; y = j;
                    while (true) {
                        x -= 1;
                        y -= 1;
                        if (y < 0) break;
                        if (x < 0) break;
                        std::string destPiece = std::get<0>(game.pieces[x][y]);
                        if (destPiece == "K" || destPiece == "CP" || destPiece == "GG") {
                            break;
                        }
                        std::vector<std::string> move;
                        move.push_back(squareToString(i, j));
                        move.push_back(squareToString(x, y));
                        moves.push_back(move);
                    }
                    x = i; y = j;
                    while (true) {
                        x += 1;
                        y -= 1;
                        if (y < 0) break;
                        if (x > 35) break;
                        std::string destPiece = std::get<0>(game.pieces[x][y]);
                        if (destPiece == "K" || destPiece == "CP" || destPiece == "GG") {
                            break;
                        }
                        std::vector<std::string> move;
                        move.push_back(squareToString(i, j));
                        move.push_back(squareToString(x, y));
                        moves.push_back(move);
                    }
                    continue;
                } else if (std::get<0>(piece) == "VG") {
                    // r3
                    int x = i; int y = j;
                    while (true) {
                        x -= 1;
                        y += 1;
                        if (y > 35) break;
                        if (x < 0) break;
                        std::string destPiece = std::get<0>(game.pieces[x][y]);
                        if (destPiece == "K" || destPiece == "CP" || destPiece == "GG" || destPiece == "VG") {
                            break;
                        }
                        std::vector<std::string> move;
                        move.push_back(squareToString(i, j));
                        move.push_back(squareToString(x, y));
                        moves.push_back(move);
                    }
                    x = i; y = j;
                    while (true) {
                        x += 1;
                        y += 1;
                        if (y > 35) break;
                        if (x > 35) break;
                        std::string destPiece = std::get<0>(game.pieces[x][y]);
                        if (destPiece == "K" || destPiece == "CP" || destPiece == "GG" || destPiece == "VG") {
                            break;
                        }
                        std::vector<std::string> move;
                        move.push_back(squareToString(i, j));
                        move.push_back(squareToString(x, y));
                        moves.push_back(move);
                    }
                    x = i; y = j;
                    while (true) {
                        x -= 1;
                        y -= 1;
                        if (y < 0) break;
                        if (x < 0) break;
                        std::string destPiece = std::get<0>(game.pieces[x][y]);
                        if (destPiece == "K" || destPiece == "CP" || destPiece == "GG" || destPiece == "VG") {
                            break;
                        }
                        std::vector<std::string> move;
                        move.push_back(squareToString(i, j));
                        move.push_back(squareToString(x, y));
                        moves.push_back(move);
                    }
                    x = i; y = j;
                    while (true) {
                        x += 1;
                        y -= 1;
                        if (y < 0) break;
                        if (x > 35) break;
                        std::string destPiece = std::get<0>(game.pieces[x][y]);
                        if (destPiece == "K" || destPiece == "CP" || destPiece == "GG" || destPiece == "VG") {
                            break;
                        }
                        std::vector<std::string> move;
                        move.push_back(squareToString(i, j));
                        move.push_back(squareToString(x, y));
                        moves.push_back(move);
                    }
                    int newX; int newY;
                    newX = i - 2; newY = j;
                    if (newX >= 0 && newX < 36 && newY >= 0 && newY < 36) {
                        if (!mypieces[newX * 36 + newY]) {
                            std::vector<std::string> move;
                            move.push_back(squareToString(i, j));
                            move.push_back(squareToString(newX, newY));
                            moves.push_back(move);
                        }
                    }
                    newX = i + 2;
                    if (newX >= 0 && newX < 36 && newY >= 0 && newY < 36) {
                        if (!mypieces[newX * 36 + newY]) {
                            std::vector<std::string> move;
                            move.push_back(squareToString(i, j));
                            move.push_back(squareToString(newX, newY));
                            moves.push_back(move);
                        }
                    }
                    newX = i; newY = j + 2;
                    if (newX >= 0 && newX < 36 && newY >= 0 && newY < 36) {
                        if (!mypieces[newX * 36 + newY]) {
                            std::vector<std::string> move;
                            move.push_back(squareToString(i, j));
                            move.push_back(squareToString(newX, newY));
                            moves.push_back(move);
                        }
                    }
                    newY = j - 2;
                    if (newX >= 0 && newX < 36 && newY >= 0 && newY < 36) {
                        if (!mypieces[newX * 36 + newY]) {
                            std::vector<std::string> move;
                            move.push_back(squareToString(i, j));
                            move.push_back(squareToString(newX, newY));
                            moves.push_back(move);
                        }
                    }
                    continue;
                } else if (std::get<0>(piece) == "FLG") {
                    // r4
                    int x = i; int y = j;
                    while (true) {
                        y += 1;
                        if (y > 35) break;
                        std::string destPiece = std::get<0>(game.pieces[x][y]);
                        if (destPiece == "K" || destPiece == "CP" || destPiece == "GG" || destPiece == "VG" || destPiece == "FLG" || destPiece == "AG" || destPiece == "FID" || destPiece == "FCR") {
                            break;
                        }
                        std::vector<std::string> move;
                        move.push_back(squareToString(i, j));
                        move.push_back(squareToString(x, y));
                        moves.push_back(move);
                    }
                    x = i; y = j;
                    while (true) {
                        y -= 1;
                        if (y < 0) break;
                        std::string destPiece = std::get<0>(game.pieces[x][y]);
                        if (destPiece == "K" || destPiece == "CP" || destPiece == "GG" || destPiece == "VG" || destPiece == "FLG" || destPiece == "AG" || destPiece == "FID" || destPiece == "FCR") {
                            break;
                        }
                        std::vector<std::string> move;
                        move.push_back(squareToString(i, j));
                        move.push_back(squareToString(x, y));
                        moves.push_back(move);
                    }
                    x = i; y = j;
                    while (true) {
                        x += 1;
                        if (x > 35) break;
                        std::string destPiece = std::get<0>(game.pieces[x][y]);
                        if (destPiece == "K" || destPiece == "CP" || destPiece == "GG" || destPiece == "VG" || destPiece == "FLG" || destPiece == "AG" || destPiece == "FID" || destPiece == "FCR") {
                            break;
                        }
                        std::vector<std::string> move;
                        move.push_back(squareToString(i, j));
                        move.push_back(squareToString(x, y));
                        moves.push_back(move);
                    }
                    x = i; y = j;
                    while (true) {
                        x -= 1;
                        if (x < 0) break;
                        std::string destPiece = std::get<0>(game.pieces[x][y]);
                        if (destPiece == "K" || destPiece == "CP" || destPiece == "GG" || destPiece == "VG" || destPiece == "FLG" || destPiece == "AG" || destPiece == "FID" || destPiece == "FCR") {
                            break;
                        }
                        std::vector<std::string> move;
                        move.push_back(squareToString(i, j));
                        move.push_back(squareToString(x, y));
                        moves.push_back(move);
                    }
                    continue;
                } else if (std::get<0>(piece) == "AG") {
                    // r4
                    int x = i; int y = j;
                    while (true) {
                        x -= 1;
                        y += 1;
                        if (y > 35) break;
                        if (x < 0) break;
                        std::string destPiece = std::get<0>(game.pieces[x][y]);
                        if (destPiece == "K" || destPiece == "CP" || destPiece == "GG" || destPiece == "VG" || destPiece == "FLG" || destPiece == "AG" || destPiece == "FID" || destPiece == "FCR") {
                            break;
                        }
                        std::vector<std::string> move;
                        move.push_back(squareToString(i, j));
                        move.push_back(squareToString(x, y));
                        moves.push_back(move);
                    }
                    x = i; y = j;
                    while (true) {
                        x += 1;
                        y += 1;
                        if (y > 35) break;
                        if (x > 35) break;
                        std::string destPiece = std::get<0>(game.pieces[x][y]);
                        if (destPiece == "K" || destPiece == "CP" || destPiece == "GG" || destPiece == "VG" || destPiece == "FLG" || destPiece == "AG" || destPiece == "FID" || destPiece == "FCR") {
                            break;
                        }
                        std::vector<std::string> move;
                        move.push_back(squareToString(i, j));
                        move.push_back(squareToString(x, y));
                        moves.push_back(move);
                    }
                    x = i; y = j;
                    while (true) {
                        x -= 1;
                        y -= 1;
                        if (y < 0) break;
                        if (x < 0) break;
                        std::string destPiece = std::get<0>(game.pieces[x][y]);
                        if (destPiece == "K" || destPiece == "CP" || destPiece == "GG" || destPiece == "VG" || destPiece == "FLG" || destPiece == "AG" || destPiece == "FID" || destPiece == "FCR") {
                            break;
                        }
                        std::vector<std::string> move;
                        move.push_back(squareToString(i, j));
                        move.push_back(squareToString(x, y));
                        moves.push_back(move);
                    }
                    x = i; y = j;
                    while (true) {
                        x += 1;
                        y -= 1;
                        if (y < 0) break;
                        if (x > 35) break;
                        std::string destPiece = std::get<0>(game.pieces[x][y]);
                        if (destPiece == "K" || destPiece == "CP" || destPiece == "GG" || destPiece == "VG" || destPiece == "FLG" || destPiece == "AG" || destPiece == "FID" || destPiece == "FCR") {
                            break;
                        }
                        std::vector<std::string> move;
                        move.push_back(squareToString(i, j));
                        move.push_back(squareToString(x, y));
                        moves.push_back(move);
                    }
                    continue;
                } else if (std::get<0>(piece) == "FID") {
                    // r4
                    int x = i; int y = j;
                    while (true) {
                        x -= 1;
                        y += 1;
                        if (y > 35) break;
                        if (x < 0) break;
                        std::string destPiece = std::get<0>(game.pieces[x][y]);
                        if (destPiece == "K" || destPiece == "CP" || destPiece == "GG" || destPiece == "VG" || destPiece == "FLG" || destPiece == "AG" || destPiece == "FID" || destPiece == "FCR") {
                            break;
                        }
                        std::vector<std::string> move;
                        move.push_back(squareToString(i, j));
                        move.push_back(squareToString(x, y));
                        moves.push_back(move);
                    }
                    x = i; y = j;
                    while (true) {
                        x += 1;
                        y += 1;
                        if (y > 35) break;
                        if (x > 35) break;
                        std::string destPiece = std::get<0>(game.pieces[x][y]);
                        if (destPiece == "K" || destPiece == "CP" || destPiece == "GG" || destPiece == "VG" || destPiece == "FLG" || destPiece == "AG" || destPiece == "FID" || destPiece == "FCR") {
                            break;
                        }
                        std::vector<std::string> move;
                        move.push_back(squareToString(i, j));
                        move.push_back(squareToString(x, y));
                        moves.push_back(move);
                    }
                    x = i; y = j;
                    while (true) {
                        x -= 1;
                        y -= 1;
                        if (y < 0) break;
                        if (x < 0) break;
                        std::string destPiece = std::get<0>(game.pieces[x][y]);
                        if (destPiece == "K" || destPiece == "CP" || destPiece == "GG" || destPiece == "VG" || destPiece == "FLG" || destPiece == "AG" || destPiece == "FID" || destPiece == "FCR") {
                            break;
                        }
                        std::vector<std::string> move;
                        move.push_back(squareToString(i, j));
                        move.push_back(squareToString(x, y));
                        moves.push_back(move);
                    }
                    x = i; y = j;
                    while (true) {
                        x += 1;
                        y -= 1;
                        if (y < 0) break;
                        if (x > 35) break;
                        std::string destPiece = std::get<0>(game.pieces[x][y]);
                        if (destPiece == "K" || destPiece == "CP" || destPiece == "GG" || destPiece == "VG" || destPiece == "FLG" || destPiece == "AG" || destPiece == "FID" || destPiece == "FCR") {
                            break;
                        }
                        std::vector<std::string> move;
                        move.push_back(squareToString(i, j));
                        move.push_back(squareToString(x, y));
                        moves.push_back(move);
                    }
                    x = i; y = j;
                    int steps = 2;
                    while (steps > 0) {
                        y += 1;
                        if (y > 35) break;
                        if (mypieces[x * 36 + y]) break;
                        std::vector<std::string> move;
                        move.push_back(squareToString(i, j));
                        move.push_back(squareToString(x, y));
                        moves.push_back(move);
                        if (opppieces[x * 36 + y]) break;
                        steps--;
                    }
                    x = i; y = j;
                    steps = 2;
                    while (steps > 0) {
                        y -= 1;
                        if (y < 0) break;
                        if (mypieces[x * 36 + y]) break;
                        std::vector<std::string> move;
                        move.push_back(squareToString(i, j));
                        move.push_back(squareToString(x, y));
                        moves.push_back(move);
                        if (opppieces[x * 36 + y]) break;
                        steps--;
                    }
                    x = i; y = j;
                    steps = 2;
                    while (steps > 0) {
                        x += 1;
                        if (x > 35) break;
                        if (mypieces[x * 36 + y]) break;
                        std::vector<std::string> move;
                        move.push_back(squareToString(i, j));
                        move.push_back(squareToString(x, y));
                        moves.push_back(move);
                        if (opppieces[x * 36 + y]) break;
                        steps--;
                    }
                    x = i; y = j;
                    steps = 2;
                    while (steps > 0) {
                        x -= 1;
                        if (x < 0) break;
                        if (mypieces[x * 36 + y]) break;
                        std::vector<std::string> move;
                        move.push_back(squareToString(i, j));
                        move.push_back(squareToString(x, y));
                        moves.push_back(move);
                        if (opppieces[x * 36 + y]) break;
                        steps--;
                    }
                    continue;
                } else if (std::get<0>(piece) == "FCR") {
                    // r4
                    int x = i; int y = j;
                    while (true) {
                        y += 1;
                        if (y > 35) break;
                        std::string destPiece = std::get<0>(game.pieces[x][y]);
                        if (destPiece == "K" || destPiece == "CP" || destPiece == "GG" || destPiece == "VG" || destPiece == "FLG" || destPiece == "AG" || destPiece == "FID" || destPiece == "FCR") {
                            break;
                        }
                        std::vector<std::string> move;
                        move.push_back(squareToString(i, j));
                        move.push_back(squareToString(x, y));
                        moves.push_back(move);
                    }
                    x = i; y = j;
                    while (true) {
                        y -= 1;
                        if (y < 0) break;
                        std::string destPiece = std::get<0>(game.pieces[x][y]);
                        if (destPiece == "K" || destPiece == "CP" || destPiece == "GG" || destPiece == "VG" || destPiece == "FLG" || destPiece == "AG" || destPiece == "FID" || destPiece == "FCR") {
                            break;
                        }
                        std::vector<std::string> move;
                        move.push_back(squareToString(i, j));
                        move.push_back(squareToString(x, y));
                        moves.push_back(move);
                    }
                    x = i; y = j;
                    while (true) {
                        x += 1;
                        if (x > 35) break;
                        std::string destPiece = std::get<0>(game.pieces[x][y]);
                        if (destPiece == "K" || destPiece == "CP" || destPiece == "GG" || destPiece == "VG" || destPiece == "FLG" || destPiece == "AG" || destPiece == "FID" || destPiece == "FCR") {
                            break;
                        }
                        std::vector<std::string> move;
                        move.push_back(squareToString(i, j));
                        move.push_back(squareToString(x, y));
                        moves.push_back(move);
                    }
                    x = i; y = j;
                    while (true) {
                        x -= 1;
                        if (x < 0) break;
                        std::string destPiece = std::get<0>(game.pieces[x][y]);
                        if (destPiece == "K" || destPiece == "CP" || destPiece == "GG" || destPiece == "VG" || destPiece == "FLG" || destPiece == "AG" || destPiece == "FID" || destPiece == "FCR") {
                            break;
                        }
                        std::vector<std::string> move;
                        move.push_back(squareToString(i, j));
                        move.push_back(squareToString(x, y));
                        moves.push_back(move);
                    }
                    x = i; y = j;
                    int steps = 3 - turn;
                    while (steps > 0) {
                        x += 1;
                        y += 1;
                        if (y > 35) break;
                        if (x > 35) break;
                        if (mypieces[x * 36 + y]) break;
                        std::vector<std::string> move;
                        move.push_back(squareToString(i, j));
                        move.push_back(squareToString(x, y));
                        moves.push_back(move);
                        if (opppieces[x * 36 + y]) break;
                        steps--;
                    }
                    x = i; y = j;
                    steps = 3 - turn;
                    while (steps > 0) {
                        x -= 1;
                        y += 1;
                        if (y > 35) break;
                        if (x < 0) break;
                        if (mypieces[x * 36 + y]) break;
                        std::vector<std::string> move;
                        move.push_back(squareToString(i, j));
                        move.push_back(squareToString(x, y));
                        moves.push_back(move);
                        if (opppieces[x * 36 + y]) break;
                        steps--;
                    }
                    x = i; y = j;
                    steps = 2 + turn;
                    while (steps > 0) {
                        x -= 1;
                        y -= 1;
                        if (y < 0) break;
                        if (x < 0) break;
                        if (mypieces[x * 36 + y]) break;
                        std::vector<std::string> move;
                        move.push_back(squareToString(i, j));
                        move.push_back(squareToString(x, y));
                        moves.push_back(move);
                        if (opppieces[x * 36 + y]) break;
                        steps--;
                    }
                    x = i; y = j;
                    steps = 2 + turn;
                    while (steps > 0) {
                        x += 1;
                        y -= 1;
                        if (y < 0) break;
                        if (x > 35) break;
                        if (mypieces[x * 36 + y]) break;
                        std::vector<std::string> move;
                        move.push_back(squareToString(i, j));
                        move.push_back(squareToString(x, y));
                        moves.push_back(move);
                        if (opppieces[x * 36 + y]) break;
                        steps--;
                    }
                    continue;
                }

                BetzaMovement movement = betzaMovements [std::get<0>(piece)];

                // Slide
                std::map<std::string, int> slides = movement.slides;
                int x = i; int y = j;
                for (auto& [direction, maxSteps] : slides) {
                    x = i; y = j;
                    std::string dir = direction;
                    int steps = maxSteps;
                    if (!turn) {
                        // Adjust direction for gote pieces
                        if (dir == "B") dir = "F";
                        else if (dir == "F") dir = "B";
                        else if (dir == "L") dir = "R";
                        else if (dir == "R") dir = "L";
                        else if (dir == "BL") dir = "FR";
                        else if (dir == "BR") dir = "FL";
                        else if (dir == "FL") dir = "BR";
                        else if (dir == "FR") dir = "BL";
                    }
                    if (dir == "B") {
                        while (steps > 0) {
                            y += 1;
                            if (y > 35) break;
                            if (mypieces[x * 36 + y]) break;
                            std::vector<std::string> move;
                            move.push_back(squareToString(i, j));
                            move.push_back(squareToString(x, y));
                            moves.push_back(move);
                            if (opppieces[x * 36 + y]) break;
                            steps--;
                        }
                    } else if (dir == "F") {
                        while (steps > 0) {
                            y -= 1;
                            if (y < 0) break;
                            if (mypieces[x * 36 + y]) break;
                            std::vector<std::string> move;
                            move.push_back(squareToString(i, j));
                            move.push_back(squareToString(x, y));
                            moves.push_back(move);
                            if (opppieces[x * 36 + y]) break;
                            steps--;
                        }
                    } else if (dir == "L") {
                        while (steps > 0) {
                            x += 1;
                            if (x > 35) break;
                            if (mypieces[x * 36 + y]) break;
                            std::vector<std::string> move;
                            move.push_back(squareToString(i, j));
                            move.push_back(squareToString(x, y));
                            moves.push_back(move);
                            if (opppieces[x * 36 + y]) break;
                            steps--;
                        }
                    } else if (dir == "R") {
                        while (steps > 0) {
                            x -= 1;
                            if (x < 0) break;
                            if (mypieces[x * 36 + y]) break;
                            std::vector<std::string> move;
                            move.push_back(squareToString(i, j));
                            move.push_back(squareToString(x, y));
                            moves.push_back(move);
                            if (opppieces[x * 36 + y]) break;
                            steps--;
                        }
                    } else if (dir == "BL") {
                        while (steps > 0) {
                            x += 1;
                            y += 1;
                            if (y > 35) break;
                            if (x > 35) break;
                            if (mypieces[x * 36 + y]) break;
                            std::vector<std::string> move;
                            move.push_back(squareToString(i, j));
                            move.push_back(squareToString(x, y));
                            moves.push_back(move);
                            if (opppieces[x * 36 + y]) break;
                            steps--;
                        }
                    } else if (dir == "BR") {
                        while (steps > 0) {
                            x -= 1;
                            y += 1;
                            if (y > 35) break;
                            if (x < 0) break;
                            if (mypieces[x * 36 + y]) break;
                            std::vector<std::string> move;
                            move.push_back(squareToString(i, j));
                            move.push_back(squareToString(x, y));
                            moves.push_back(move);
                            if (opppieces[x * 36 + y]) break;
                            steps--;
                        }
                    } else if (dir == "FL") {
                        while (steps > 0) {
                            x += 1;
                            y -= 1;
                            if (y < 0) break;
                            if (x > 35) break;
                            if (mypieces[x * 36 + y]) break;
                            std::vector<std::string> move;
                            move.push_back(squareToString(i, j));
                            move.push_back(squareToString(x, y));
                            moves.push_back(move);
                            if (opppieces[x * 36 + y]) break;
                            steps--;
                        }
                    } else if (dir == "FR") {
                        while (steps > 0) {
                            x -= 1;
                            y -= 1;
                            if (y < 0) break;
                            if (x < 0) break;
                            if (mypieces[x * 36 + y]) break;
                            std::vector<std::string> move;
                            move.push_back(squareToString(i, j));
                            move.push_back(squareToString(x, y));
                            moves.push_back(move);
                            if (opppieces[x * 36 + y]) break;
                            steps--;
                        }
                    }
                }
                x = i; y = j;

                // Jump
                std::vector<std::pair<int, int>> jumps = movement.jumps;
                for (auto& jump : jumps) {
                    if (turn) {
                        jump.first *= -1;
                        jump.second *= -1;
                    }
                    int newX = x + jump.first;;
                    int newY = y + jump.second;
                    if (newX >= 0 && newX < 36 && newY >= 0 && newY < 36) {
                        if (!mypieces[newX * 36 + newY]) {
                            std::vector<std::string> move;
                            move.push_back(squareToString(i, j));
                            move.push_back(squareToString(newX, newY));
                            moves.push_back(move);
                        }
                    }
                }
                // Triple Slashed Arrow
                // bruh icl ts pmo sm ngl :wilted_rose:

                // Compound
                /*
                std::vector<std::vector<CompoundMoveStep>> compoundMoves = movement.compoundMoves;
                for (int k = 0; k < compoundMoves.size(); ++k) {
                    std::vector<CompoundMoveStep> compoundMove = compoundMoves[k];
                    std::vector<std::vector<std::string>> partialMovesList;
                    partialMovesList.push_back({squareToString(i, j)});

                    for (int l = 0; l < compoundMove.size(); ++l) {
                        CompoundMoveStep step = compoundMove[l];
                        std::vector<std::vector<std::string>> newPartialMovesList;

                        std::map<std::string, int> sliders = step.slides;
                        std::vector<std::pair<int, int>> jumpers = step.jumps;

                        for (auto& partialMove : partialMovesList) {
                            std::string lastSquare = partialMove.back();
                            int lastX = stringToSquare(lastSquare).first;
                            int lastY = stringToSquare(lastSquare).second;

                            // Slide
                            int x = lastX; int y = lastY;
                            for (auto& [direction, maxSteps] : sliders) {
                                std::string dir = direction;
                                int steps = maxSteps;
                                if (!turn) {
                                    // Adjust direction for gote pieces
                                    if (dir == "B") dir = "F";
                                    else if (dir == "F") dir = "B";
                                    else if (dir == "L") dir = "R";
                                    else if (dir == "R") dir = "L";
                                    else if (dir == "BL") dir = "FR";
                                    else if (dir == "BR") dir = "FL";
                                    else if (dir == "FL") dir = "BR";
                                    else if (dir == "FR") dir = "BL";
                                }
                                if (dir == "B") {
                                    while (steps > 0) {
                                        y += 1;
                                        if (y > 35) break;
                                        if (mypieces[x * 36 + y]) break;
                                        std::vector<std::string> move = partialMove;
                                        move.push_back(squareToString(x, y));
                                        newPartialMovesList.push_back(move);
                                        if (opppieces[x * 36 + y]) break;
                                        steps--;
                                    }
                                } else if (dir == "F") {
                                    while (steps > 0) {
                                        y -= 1;
                                        if (y < 0) break;
                                        if (mypieces[x * 36 + y]) break;
                                        std::vector<std::string> move = partialMove;
                                        move.push_back(squareToString(x, y));
                                        newPartialMovesList.push_back(move);
                                        if (opppieces[x * 36 + y]) break;
                                        steps--;
                                    }
                                } else if (dir == "L") {
                                    while (steps > 0) {
                                        x += 1;
                                        if (x > 35) break;
                                        if (mypieces[x * 36 + y]) break;
                                        std::vector<std::string> move = partialMove;
                                        move.push_back(squareToString(x, y));
                                        newPartialMovesList.push_back(move);
                                        if (opppieces[x * 36 + y]) break;
                                        steps--;
                                    }
                                } else if (dir == "R") {
                                    while (steps > 0) {
                                        x -= 1;
                                        if (x < 0) break;
                                        if (mypieces[x * 36 + y]) break;
                                        std::vector<std::string> move = partialMove;
                                        move.push_back(squareToString(x, y));
                                        newPartialMovesList.push_back(move);
                                        if (opppieces[x * 36 + y]) break;
                                        steps--;
                                    }
                                } else if (dir == "BL") {
                                    while (steps > 0) {
                                        x += 1;
                                        y += 1;
                                        if (y > 35) break;
                                        if (x > 35) break;
                                        if (mypieces[x * 36 + y]) break;
                                        std::vector<std::string> move = partialMove;
                                        move.push_back(squareToString(x, y));
                                        newPartialMovesList.push_back(move);
                                        if (opppieces[x * 36 + y]) break;
                                        steps--;
                                    }
                                } else if (dir == "BR") {
                                    while (steps > 0) {
                                        x -= 1;
                                        y += 1;
                                        if (y > 35) break;
                                        if (x < 0) break;
                                        if (mypieces[x * 36 + y]) break;
                                        std::vector<std::string> move = partialMove;
                                        move.push_back(squareToString(x, y));
                                        newPartialMovesList.push_back(move);
                                        if (opppieces[x * 36 + y]) break;
                                        steps--;
                                    }
                                } else if (dir == "FL") {
                                    while (steps > 0) {
                                        x += 1;
                                        y -= 1;
                                        if (y < 0) break;
                                        if (x > 35) break;
                                        if (mypieces[x * 36 + y]) break;
                                        std::vector<std::string> move = partialMove;
                                        move.push_back(squareToString(x, y));
                                        newPartialMovesList.push_back(move);
                                        if (opppieces[x * 36 + y]) break;
                                        steps--;
                                    }
                                } else if (dir == "FR") {
                                    while (steps > 0) {
                                        x -= 1;
                                        y -= 1;
                                        if (y < 0) break;
                                        if (x < 0) break;
                                        if (mypieces[x * 36 + y]) break;
                                        std::vector<std::string> move = partialMove;
                                        move.push_back(squareToString(x, y));
                                        newPartialMovesList.push_back(move);
                                        if (opppieces[x * 36 + y]) break;
                                        steps--;
                                    }
                                }
                            }
                            x = lastX; y = lastY;
                            
                            // Jump
                            for (auto& jump : jumpers) {
                                if (turn) {
                                    jump.first *= -1;
                                    jump.second *= -1;
                                }
                                int newX = x + jump.first;;
                                int newY = y + jump.second;
                                if (newX >= 0 && newX < 36 && newY >= 0 && newY < 36) {
                                    if (!mypieces[newX * 36 + newY]) {
                                        std::vector<std::string> move = partialMove;
                                        move.push_back(squareToString(newX, newY));
                                        newPartialMovesList.push_back(move);
                                    }
                                }
                            }
                        }
                        partialMovesList = newPartialMovesList;
                    }
                    for (auto& completeMove : partialMovesList) {
                        moves.push_back(completeMove);
                    }
                }
                    */
            }
        }
    }
    return moves;
}