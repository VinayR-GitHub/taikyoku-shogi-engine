#include "board.hpp"

GameState::GameState(std::tuple<std::string, bool, bool> piece[36][36], bool turns) {
    turn = turns;
    for (int i = 0; i < 36; i++) {
        for (int j = 0; j < 36; j++) {
            pieces[i][j] = piece[i][j];
        }
    }
}

std::pair<int, int> stringToSquare(const std::string& square) {
    int x = -1, y = -1;
    
    // Find where the number ends and letters begin
    size_t letterStart = 0;
    while (letterStart < square.length() && std::isdigit(square[letterStart])) {
        letterStart++;
    }
    
    // Parse the number part (x coordinate)
    std::string numPart = square.substr(0, letterStart);
    if (!numPart.empty()) {
        x = std::stoi(numPart) - 1; // Convert "1" to 0, "2" to 1, etc.
    }
    
    // Parse the letter part (y coordinate)
    std::string letterPart = square.substr(letterStart);
    if (letterPart.length() == 1) {
        // Single letter: 'a' to 'z' maps to 0-25
        y = letterPart[0] - 'a';
    } else if (letterPart.length() == 2) {
        // Double letter: "aa" to "jj" maps to 26-35
        y = 26 + (letterPart[0] - 'a');
    }
    
    return {x, y};
}