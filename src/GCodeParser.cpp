#include "GCodeParser.hpp"
#include <fstream>
#include <sstream>
#include <iostream>
#include <stdexcept>

std::vector<Move> GCodeParser::parseFile(const std::string& path) {
    std::vector<Move> moves;
    std::ifstream file(path);
    if (!file.is_open()) throw std::runtime_error("Failed to open file: " + path);

    double x = 0, y = 0, z = 0;
    std::optional<double> feed, i, j;

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty() || line.starts_with('(') || line.starts_with(';')) continue;

        std::istringstream iss(line);
        std::string token;
        Move move;
        move.x = x; move.y = y; move.z = z;

        while (iss >> token) {
            if (token.starts_with('G')) move.cmd = token;
            else if (token.starts_with('X')) move.x = std::stod(token.substr(1));
            else if (token.starts_with('Y')) move.y = std::stod(token.substr(1));
            else if (token.starts_with('Z')) move.z = std::stod(token.substr(1));
            else if (token.starts_with('F')) move.feed = std::stod(token.substr(1));
            else if (token.starts_with('I')) move.i = std::stod(token.substr(1));
            else if (token.starts_with('J')) move.j = std::stod(token.substr(1));
        }
        if (!move.cmd.empty()) {
            moves.push_back(move);
            x = move.x; y = move.y; z = move.z;
            i.reset(); j.reset();
        }
    }
    return moves;
}
