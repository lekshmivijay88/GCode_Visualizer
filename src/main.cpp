#include "GCodeParser.hpp"
#include "ToolpathVisualizer.hpp"
#include <iostream>

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Usage: ./GCodeVisualizer <path_to_gcode>\n";
        return 1;
    }

    try {
        auto moves = GCodeParser::parseFile(argv[1]);
        std::cout << "Parsed " << moves.size() << " moves.\n";

        ToolpathVisualizer viz;
        viz.run(moves);
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}
