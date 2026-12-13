#pragma once
namespace dungeon::command {
// Command (Command): one player action that can be executed and undone.
class Command {
public:
    virtual ~Command() = default;
    virtual bool execute() = 0;
    virtual void undo() = 0;
};
}
