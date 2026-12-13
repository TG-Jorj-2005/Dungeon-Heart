#include "model/GameModel.hpp"
#include "model/LostState.hpp"
#include "model/PlayingState.hpp"
#include "model/WonState.hpp"
#include <utility>
namespace dungeon::model {
GameModel::GameModel(Level level) : level_(std::move(level)), player_(level_.playerStart()), key_(level_.keyStart()) {
    setStatus(GameStatus::Playing); initial_ = save();
}
bool GameModel::move(Direction direction) {
    // State: the current state decides whether the move is applied.
    const bool changed = state_->move(*this, direction);
    if (changed) { ++moves_; notifyObservers(); }
    return changed;
}
void GameModel::restart() { restore(initial_); }
void GameModel::loadLevel(Level level) {
    level_ = std::move(level); player_ = level_.playerStart(); key_ = level_.keyStart(); moves_ = 0;
    setStatus(GameStatus::Playing); initial_ = save(); notifyObservers();
}
Memento GameModel::save() const noexcept { return {player_, key_, state_->status(), moves_}; }
void GameModel::restore(const Memento& m) {
    player_ = m.player; key_ = m.key; moves_ = m.moves; setStatus(m.status); notifyObservers();
}
void GameModel::attach(Observer& observer) { observers_.push_back(&observer); }
Position GameModel::player() const noexcept { return player_; }
Position GameModel::key() const noexcept { return key_; }
GameStatus GameModel::status() const noexcept { return state_->status(); }
bool GameModel::heartFell() const noexcept {
    return status() == GameStatus::Lost && level_.grid().at(player_) == CellType::Hole;
}
unsigned int GameModel::moves() const noexcept { return moves_; }
const Level& GameModel::level() const noexcept { return level_; }
bool GameModel::applyMove(Direction direction) {
    const Delta d = delta(direction);
    const Position next{player_.row + d.row, player_.col + d.col};
    if (next == key_) {
        const Position beyond{next.row + d.row, next.col + d.col};
        const CellType target = level_.grid().at(beyond);
        if (target == CellType::Wall) return false;
        player_ = next; key_ = beyond;
        if (target == CellType::Hole) setStatus(GameStatus::Lost);
        else if (target == CellType::Lock) setStatus(GameStatus::Won);
        return true;
    }
    const CellType target = level_.grid().at(next);
    if (target == CellType::Hole) { player_ = next; setStatus(GameStatus::Lost); return true; }
    if (target != CellType::Floor) return false;
    player_ = next; return true;
}
// State transition: swap in the ConcreteState for the new status.
void GameModel::setStatus(GameStatus status) {
    switch (status) {
        case GameStatus::Playing: state_ = std::make_unique<PlayingState>(); break;
        case GameStatus::Won: state_ = std::make_unique<WonState>(); break;
        case GameStatus::Lost: state_ = std::make_unique<LostState>(); break;
    }
}
// Observer: notify every subscribed view.
void GameModel::notifyObservers() { for (Observer* observer : observers_) observer->update(); }
}
