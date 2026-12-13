#include "factory/BuiltInLevelFactory.hpp"
namespace dungeon::factory {
// Same maps as levels/level1.txt ... level12.txt, ordered from easiest to hardest.
// FactoryTests checks that both sources stay identical.
std::vector<model::Level> BuiltInLevelFactory::createLevels() const {
    using model::Level;
    return {
        Level::fromText("The First Key", {
            "#########",
            "#O......#",
            "#@K...LO#",
            "#.......#",
            "#########"}),
        Level::fromText("The Dark Pit", {
            "#########",
            "#.......#",
            "#O......#",
            "#@K....L#",
            "#....O..#",
            "#.......#",
            "#########"}),
        Level::fromText("The Long Hall", {
            "#########",
            "#.......#",
            "#@K#....#",
            "#..O#...#",
            "#....LO.#",
            "#########"}),
        Level::fromText("The Sunken Lock", {
            "#######",
            "#.O#..#",
            "#.....#",
            "#.K##.#",
            "#...@.#",
            "#.##OL#",
            "#######"}),
        Level::fromText("Crooked Cellar", {
            "#########",
            "###L..O##",
            "##....###",
            "##.O.#.##",
            "#.K....##",
            "#@.#...O#",
            "#########"}),
        Level::fromText("The Pit Gallery", {
            "#########",
            "#L..##O##",
            "#O@....O#",
            "##.K...##",
            "###.#..##",
            "####....#",
            "#########"}),
        Level::fromText("Edge of the Abyss", {
            "#########",
            "##..#..##",
            "##...@KO#",
            "#O.##...#",
            "#..#....#",
            "#..LO####",
            "#########"}),
        Level::fromText("Winding Vault", {
            "##########",
            "###..##.##",
            "###..K@..#",
            "###.O....#",
            "#......#L#",
            "#.#.....O#",
            "#....O####",
            "##########"}),
        Level::fromText("The Hollow Halls", {
            "############",
            "###...##..##",
            "####@.#.K..#",
            "###..#O....#",
            "###......#O#",
            "#O..L#######",
            "##..########",
            "##..########",
            "############"}),
        Level::fromText("Maze of Pits", {
            "###########",
            "#######..L#",
            "######...O#",
            "##...#...##",
            "##.O...@###",
            "#..K.#..###",
            "#......####",
            "#.##...####",
            "#####.O####",
            "###########"}),
        Level::fromText("The Broken Bridge", {
            "#############",
            "######....#.#",
            "###O..#...#.#",
            "#.....#.....#",
            "#.#.....#.###",
            "#...##..L####",
            "#O..###O#####",
            "##..K@#######",
            "#...#########",
            "#############"}),
        Level::fromText("Heart of the Dungeon", {
            "##############",
            "##..##########",
            "#...O##.##..##",
            "##..........O#",
            "#.#..#..#...##",
            "#...####O.##.#",
            "#######..K...#",
            "#######...L#@#",
            "##############"})
    };
}
}
