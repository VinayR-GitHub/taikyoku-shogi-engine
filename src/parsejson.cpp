#include <string>
#include <map>
#include <vector>
#include <fstream>
#include <iostream>
#include <sstream>
#include "json.hpp"

using json = nlohmann::json;
#include "movements.hpp"


std::string escapeString(const std::string& s) {
    std::string result;
    for (char c : s) {
        if (c == '"') result += "\\\"";
        else if (c == '\\') result += "\\\\";
        else result += c;
    }
    return result;
}

std::string serializeSlides(const json& slidesJson) {
    if (slidesJson.empty()) return "{}";
    
    std::ostringstream oss;
    oss << "{";
    bool first = true;
    for (auto& [key, value] : slidesJson.items()) {
        if (!first) oss << ", ";
        first = false;
        oss << "{\"" << key << "\", ";
        if (value.is_null()) {
            oss << "0"; // Use 0 for null since we don't have optional
        } else {
            oss << value.get<int>();
        }
        oss << "}";
    }
    oss << "}";
    return oss.str();
}

std::string serializeJumps(const json& jumpsJson) {
    if (jumpsJson.empty()) return "{}";
    
    std::ostringstream oss;
    oss << "{";
    bool first = true;
    for (const auto& jump : jumpsJson) {
        if (!first) oss << ", ";
        first = false;
        oss << "{" << jump[0].get<int>() << ", " << jump[1].get<int>() << "}";
    }
    oss << "}";
    return oss.str();
}

std::string serializeTripleSlashedArrowDirs(const json& dirsJson) {
    if (dirsJson.empty()) return "{}";
    
    std::ostringstream oss;
    oss << "{";
    bool first = true;
    for (const auto& dir : dirsJson) {
        if (!first) oss << ", ";
        first = false;
        oss << "\"" << dir.get<std::string>() << "\"";
    }
    oss << "}";
    return oss.str();
}

std::string serializeCompoundMoveStep(const json& stepJson) {
    std::ostringstream oss;
    oss << "{";
    oss << serializeJumps(stepJson["jumps"]) << ", ";
    oss << serializeSlides(stepJson["slides"]);
    if (stepJson.contains("canContinueAfterCapture") && stepJson["canContinueAfterCapture"].get<bool>()) {
        oss << ", true";
    }
    oss << "}";
    return oss.str();
}

std::string serializeCompoundMoves(const json& compoundJson) {
    if (compoundJson.empty()) return "{}";
    
    std::ostringstream oss;
    oss << "{";
    bool firstSeq = true;
    for (const auto& sequence : compoundJson) {
        if (!firstSeq) oss << ", ";
        firstSeq = false;
        oss << "{";
        bool firstStep = true;
        for (const auto& step : sequence) {
            if (!firstStep) oss << ", ";
            firstStep = false;
            oss << serializeCompoundMoveStep(step);
        }
        oss << "}";
    }
    oss << "}";
    return oss.str();
}

std::string serializeBetzaMovement(const json& movementJson) {
    std::ostringstream oss;
    oss << "{";
    oss << serializeSlides(movementJson["slides"]) << ", ";
    oss << serializeJumps(movementJson["jumps"]) << ", ";
    oss << serializeTripleSlashedArrowDirs(movementJson["tripleSlashedArrowDirs"]) << ", ";
    oss << serializeCompoundMoves(movementJson["compoundMoves"]);
    oss << "}";
    return oss.str();
}

std::string generateCppCode(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file " << filename << std::endl;
        return "";
    }
    
    json j;
    file >> j;
    
    std::ostringstream result;
    result << "std::map<std::string, BetzaMovement> betzaMovements = {\n";
    
    bool first = true;
    for (auto& [key, value] : j.items()) {
        if (!first) result << ",\n";
        first = false;
        result << "    {\"" << key << "\", " << serializeBetzaMovement(value) << "}";
    }
    
    result << "\n};";
    return result.str();
}

int main() {
    std::string cppCode = generateCppCode("betzas.json");
    std::cout << cppCode << std::endl;
    
    // Optionally write to file
    std::ofstream outFile("betza_data.cpp");
    if (outFile.is_open()) {
        outFile << cppCode;
        outFile.close();
        std::cout << "\n\nCode written to betza_data.cpp" << std::endl;
    }
    
    return 0;
}