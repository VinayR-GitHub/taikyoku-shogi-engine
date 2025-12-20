#ifndef MOVEMENTS_HPP_
#define MOVEMENTS_HPP_

#include<string>
#include<vector>
#include<map>
#include<unordered_map>

struct CompoundMoveStep {
    std::vector<std::pair<int, int>> jumps;
    std::map<std::string, int> slides;
    bool canContinueAfterCapture = false;
};

struct BetzaMovement {
    std::map<std::string, int> slides;
    std::vector<std::pair<int, int>> jumps;
    std::vector<std::string> tripleSlashedArrowDirs;
    std::vector<std::vector<CompoundMoveStep>> compoundMoves;
};

extern std::vector<std::string> royals;
extern std::vector<std::string> r2plus;
extern std::vector<std::string> r3plus;


/* Range capturers:
 - Great General (GG)
 - Vice General (VG)
 - Flying General (FLG)
 - Angle General (AG)
 - Fierce Dragon (FID)
 - Flying Crocodile (FCR)
*/
extern std::map<std::string, BetzaMovement> betzaMovements;

#endif