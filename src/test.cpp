#include <string>
#include <utility> // for std::pair
#include <iostream>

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

// Usage example:
int main() {
    auto [x1, y1] = stringToSquare("1a");    // x=0, y=0
    auto [x2, y2] = stringToSquare("8h");    // x=7, y=7
    auto [x3, y3] = stringToSquare("10e");   // x=9, y=4
    auto [x4, y4] = stringToSquare("25aa");  // x=24, y=26
    
    std::cout << x1 << ", " << y1 << "\n";
    std::cout << x2 << ", " << y2 << "\n";
    std::cout << x3 << ", " << y3 << "\n";
    std::cout << x4 << ", " << y4 << "\n";

    return 0;
}