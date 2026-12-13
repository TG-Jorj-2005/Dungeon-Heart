#pragma once
namespace dungeon::model {
struct Position {
    int row{0};
    int col{0};
    friend bool operator==(Position a, Position b) { return a.row == b.row && a.col == b.col; }
    friend bool operator!=(Position a, Position b) { return !(a == b); }
};
}
