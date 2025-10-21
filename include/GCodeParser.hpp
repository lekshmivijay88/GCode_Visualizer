#pragma once
#include <string>
#include <vector>
#include <optional>

struct Move {
    std::string cmd;
    double x, y, z;
    std::optional<double> feed;
    std::optional<double> i;
    std::optional<double> j;
};

class GCodeParser {
public:
    static std::vector<Move> parseFile(const std::string& path);
};
