#include "app/Application.hpp"
#include <string>
int main(int argc, char** argv) {
    const bool startInGame = argc > 1 && std::string(argv[1]) == "--start-game";
    return dungeon::app::Application{}.run(startInGame);
}
