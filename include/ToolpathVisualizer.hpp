#pragma once
#include "GCodeParser.hpp"

class ToolpathVisualizer {
public:
    void run(const std::vector<Move>& moves);
};
