#pragma once
#include "model/GameState.hpp"
#include "model/Level.hpp"
#include "model/Memento.hpp"
#include "model/Observer.hpp"
#include <memory>
#include <vector>
namespace dungeon::model {
// MVC model; also the State context, Memento originator, Observer subject and Command receiver.
class GameModel {
public:
    explicit GameModel(Level level);
    bool move(Direction direction);
    void restart();
    void loadLevel(Level level);
    Memento save() const noexcept; // Memento: the originator takes a snapshot
    void restore(const Memento& snapshot); // Memento: the originator goes back to a snapshot
    void attach(Observer& observer); // Observer: a view subscribes
    Position player() const noexcept;
    Position key() const noexcept;
    GameStatus status() const noexcept;
    bool heartFell() const noexcept;
    unsigned int moves() const noexcept;
    const Level& level() const noexcept;
    bool applyMove(Direction direction);
private:
    void setStatus(GameStatus status);
    void notifyObservers();
    Level level_;
    Position player_;
    Position key_;
    unsigned int moves_{0};
    Memento initial_{};
    std::unique_ptr<GameState> state_; // State: the current ConcreteState
    std::vector<Observer*> observers_; // Observer subject: non-owning; observers outlive the model
};
}
