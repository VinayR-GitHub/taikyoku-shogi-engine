#include "makemove.hpp"
#include "promotions.hpp"

void makeMove(GameState& game, const std::vector<std::string>& moveCommands) {
    std::vector<std::pair<int, int>> moveSquares;
    for (const std::string& squareStr : moveCommands) {
        moveSquares.push_back(stringToSquare(squareStr));
    }

    std::tuple<std::string, bool, bool> movingPiece = game.pieces[moveSquares[0].first][moveSquares[0].second];
    
    if (std::get<0>(movingPiece) == "GG") {
        if (moveSquares[0].first == moveSquares[1].first) {
            // RANGE CAPTURE VERTICAL
            bool dir = moveSquares[0].second < moveSquares[1].second;
            int x = moveSquares[0].first; int y = moveSquares[0].second;
            while (y != moveSquares[1].second) {
                game.pieces[x][y] = {"", false, false};
                if (dir) y++; else y--;
            }
            game.pieces[moveSquares.back().first][moveSquares.back().second] = movingPiece;
        } else if (moveSquares[0].second == moveSquares[1].second) {
            // RANGE CAPTURE HORIZONTAL
            bool dir = moveSquares[0].first < moveSquares[1].first;
            int x = moveSquares[0].first; int y = moveSquares[0].second;
            while (x != moveSquares[1].first) {
                game.pieces[x][y] = {"", false, false};
                if (dir) x++; else x--;
            }
            game.pieces[moveSquares.back().first][moveSquares.back().second] = movingPiece;
        } else {
            // RANGE CAPTURE DIAGONAL
            bool dirx = moveSquares[0].first < moveSquares[1].first;
            bool diry = moveSquares[0].second < moveSquares[1].second;
            int x = moveSquares[0].first; int y = moveSquares[0].second;
            while (x != moveSquares[1].first) {
                game.pieces[x][y] = {"", false, false};
                if (dirx) x++; else x--;
                if (diry) y++; else y--;
            }
            game.pieces[moveSquares.back().first][moveSquares.back().second] = movingPiece;
        }
    } else if (std::get<0>(movingPiece) == "VG") {
        if (((moveSquares[0].first == moveSquares[1].first) + (moveSquares[0].second == moveSquares[1].second)) == 1) {
            for (int i = 0; i < moveSquares.size(); i++) {
                int X = moveSquares[i].first;
                int Y = moveSquares[i].second;
                game.pieces[X][Y] = {"", false, false};
            }
            game.pieces[moveSquares.back().first][moveSquares.back().second] = movingPiece;
        } else {
            // RANGE CAPTURE DIAGONAL
            bool dirx = moveSquares[0].first < moveSquares[1].first;
            bool diry = moveSquares[0].second < moveSquares[1].second;
            int x = moveSquares[0].first; int y = moveSquares[0].second;
            while (x != moveSquares[1].first) {
                game.pieces[x][y] = {"", false, false};
                if (dirx) x++; else x--;
                if (diry) y++; else y--;
            }
            game.pieces[moveSquares.back().first][moveSquares.back().second] = movingPiece;
        }
    } else if (std::get<0>(movingPiece) == "FLG") {
        if (moveSquares[0].first == moveSquares[1].first) {
            // RANGE CAPTURE VERTICAL
            bool dir = moveSquares[0].second < moveSquares[1].second;
            int x = moveSquares[0].first; int y = moveSquares[0].second;
            while (y != moveSquares[1].second) {
                game.pieces[x][y] = {"", false, false};
                if (dir) y++; else y--;
            }
            game.pieces[moveSquares.back().first][moveSquares.back().second] = movingPiece;
        } else {
            // RANGE CAPTURE HORIZONTAL
            bool dir = moveSquares[0].first < moveSquares[1].first;
            int x = moveSquares[0].first; int y = moveSquares[0].second;
            while (x != moveSquares[1].first) {
                game.pieces[x][y] = {"", false, false};
                if (dir) x++; else x--;
            }
            game.pieces[moveSquares.back().first][moveSquares.back().second] = movingPiece;
        }
    } else if (std::get<0>(movingPiece) == "AG") {
        // RANGE CAPTURE DIAGONAL
        bool dirx = moveSquares[0].first < moveSquares[1].first;
        bool diry = moveSquares[0].second < moveSquares[1].second;
        int x = moveSquares[0].first; int y = moveSquares[0].second;
        while (x != moveSquares[1].first) {
            game.pieces[x][y] = {"", false, false};
            if (dirx) x++; else x--;
            if (diry) y++; else y--;
        }
        game.pieces[moveSquares.back().first][moveSquares.back().second] = movingPiece;
    } else if (std::get<0>(movingPiece) == "FID") {
        if (((moveSquares[0].first == moveSquares[1].first) + (moveSquares[0].second == moveSquares[1].second)) == 1) {
            for (int i = 0; i < moveSquares.size(); i++) {
                int X = moveSquares[i].first;
                int Y = moveSquares[i].second;
                game.pieces[X][Y] = {"", false, false};
            }
            game.pieces[moveSquares.back().first][moveSquares.back().second] = movingPiece;
        } else {
            // RANGE CAPTURE DIAGONAL
            bool dirx = moveSquares[0].first < moveSquares[1].first;
            bool diry = moveSquares[0].second < moveSquares[1].second;
            int x = moveSquares[0].first; int y = moveSquares[0].second;
            while (x != moveSquares[1].first) {
                game.pieces[x][y] = {"", false, false};
                if (dirx) x++; else x--;
                if (diry) y++; else y--;
            }
            game.pieces[moveSquares.back().first][moveSquares.back().second] = movingPiece;
        }
    } else if (std::get<0>(movingPiece) == "FCR") {
        if ((moveSquares[0].first != moveSquares[1].first) && (moveSquares[0].second != moveSquares[1].second)) {
            for (int i = 0; i < moveSquares.size(); i++) {
                int X = moveSquares[i].first;
                int Y = moveSquares[i].second;
                game.pieces[X][Y] = {"", false, false};
            }
            game.pieces[moveSquares.back().first][moveSquares.back().second] = movingPiece;
        } else if (moveSquares[0].first == moveSquares[1].first) {
            // RANGE CAPTURE VERTICAL
            bool dir = moveSquares[0].second < moveSquares[1].second;
            int x = moveSquares[0].first; int y = moveSquares[0].second;
            while (y != moveSquares[1].second) {
                game.pieces[x][y] = {"", false, false};
                if (dir) y++; else y--;
            }
            game.pieces[moveSquares.back().first][moveSquares.back().second] = movingPiece;
        } else {
            // RANGE CAPTURE HORIZONTAL
            bool dir = moveSquares[0].first < moveSquares[1].first;
            int x = moveSquares[0].first; int y = moveSquares[0].second;
            while (x != moveSquares[1].first) {
                game.pieces[x][y] = {"", false, false};
                if (dir) x++; else x--;
            }
            game.pieces[moveSquares.back().first][moveSquares.back().second] = movingPiece;
        }
    } else {   
        for (int i = 0; i < moveSquares.size(); i++) {
            int X = moveSquares[i].first;
            int Y = moveSquares[i].second;
            game.pieces[X][Y] = {"", false, false};
        }
        game.pieces[moveSquares.back().first][moveSquares.back().second] = movingPiece;
    }
    movingPiece = game.pieces[moveSquares.back().first][moveSquares.back().second];

    if (game.turn) {
        if (moveSquares.back().second < 11) {
            if (!std::get<2>(movingPiece)) {
                if (promotions [std::get<0>(movingPiece)] != "-") {
                    game.pieces[moveSquares.back().first][moveSquares.back().second] = {promotions[std::get<0>(movingPiece)], std::get<1>(movingPiece), true};
                }
            }
        }
    } else {
        if (moveSquares.back().second > 24) {
            if (!std::get<2>(movingPiece)) {
                if (promotions [std::get<0>(movingPiece)] != "-") {
                    game.pieces[moveSquares.back().first][moveSquares.back().second] = {promotions[std::get<0>(movingPiece)], std::get<1>(movingPiece), true};
                }
            }
        }
    }

    game.turn = !game.turn;
}