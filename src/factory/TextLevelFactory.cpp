#include "factory/TextLevelFactory.hpp"
#include <fstream>
#include <string>
#include <utility>
#include <stdexcept>
namespace dungeon::factory {
namespace {
std::string trim(const std::string& text) {
    const auto first = text.find_first_not_of(" \t");
    if (first == std::string::npos) return {};
    return text.substr(first, text.find_last_not_of(" \t") - first + 1);
}
}
TextLevelFactory::TextLevelFactory(std::filesystem::path directory) : directory_(std::move(directory)) {}
std::vector<model::Level> TextLevelFactory::createLevels() const {
    std::vector<model::Level> levels;
    for (int i = 1;; ++i) {
        const auto path = directory_ / ("level" + std::to_string(i) + ".txt");
        if (!std::filesystem::is_regular_file(path)) break;
        std::ifstream input(path);
        if (!input) throw std::runtime_error("Cannot open level file: " + path.string());
        std::string name = "Level " + std::to_string(i);
        bool named = false;
        std::vector<std::string> rows;
        for (std::string line; std::getline(input, line);) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (!line.empty() && line.front() == ';') {
                const std::string title = trim(line.substr(1));
                if (!named && !title.empty()) { name = title; named = true; }
                continue;
            }
            if (!line.empty()) rows.push_back(line);
        }
        levels.push_back(model::Level::fromText(name, rows));
    }
    if (levels.empty()) throw std::runtime_error("No level files (level1.txt, level2.txt, ...) in: " + directory_.string());
    return levels;
}
}
