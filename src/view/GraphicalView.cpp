#include "view/GraphicalView.hpp"
#include "model/CellType.hpp"
#include "model/GameStatus.hpp"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <string>
namespace dungeon::view {
namespace {
constexpr Color Ink{25, 45, 52, 255};
constexpr Color Muted{164, 196, 194, 255};
constexpr Color Cream{248, 224, 204, 255};
constexpr Color Teal{20, 76, 82, 255};
constexpr Color Coral{244, 111, 143, 255};
constexpr Color Gold{244, 190, 82, 255};
constexpr Color Silver{202, 221, 225, 255};
Color withAlpha(Color c, unsigned char alpha) { c.a = alpha; return c; }
Color fade(Color c, unsigned char alpha) { c.a = static_cast<unsigned char>(c.a * alpha / 255); return c; }
// Difficulty tiers split the ordered level list into four equal bands (12 levels -> 3 per tier).
int tierOf(int index, int count) { return std::clamp(index * 4 / std::max(count, 1), 0, 3); }
const char* tierName(int tier) {
    static const char* const names[] = {"EASY", "MEDIUM", "HARD", "EXPERT"};
    return names[std::clamp(tier, 0, 3)];
}
Color tierColor(int tier) {
    switch (tier) {
        case 0: return Color{124, 214, 170, 255};
        case 1: return Gold;
        case 2: return Color{240, 140, 110, 255};
        default: return Color{204, 146, 232, 255};
    }
}
std::string upper(std::string text) {
    for (char& ch : text) ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    return text;
}
float ease(float t) { t = std::clamp(t, 0.0f, 1.0f); return t * t * (3.0f - 2.0f * t); }
}
GraphicalView::GraphicalView(const model::GameModel& model) : model_(model) {
    playerRow_ = playerFromRow_ = playerToRow_ = static_cast<float>(model.player().row);
    playerCol_ = playerFromCol_ = playerToCol_ = static_cast<float>(model.player().col);
    keyRow_ = keyFromRow_ = keyToRow_ = static_cast<float>(model.key().row);
    keyCol_ = keyFromCol_ = keyToCol_ = static_cast<float>(model.key().col);
}
void GraphicalView::setScreen(controller::Screen screen, int levelIndex, int levelCount) {
    screen_ = screen; levelIndex_ = levelIndex; levelCount_ = levelCount;
}
void GraphicalView::setLevelNames(std::vector<std::string> names) { levelNames_ = std::move(names); }
void GraphicalView::update() {
    const double now = GetTime();
    const float t = ease(static_cast<float>((now - animationStarted_) / AnimationSeconds));
    playerRow_ = playerFromRow_ + (playerToRow_ - playerFromRow_) * t;
    playerCol_ = playerFromCol_ + (playerToCol_ - playerFromCol_) * t;
    keyRow_ = keyFromRow_ + (keyToRow_ - keyFromRow_) * t;
    keyCol_ = keyFromCol_ + (keyToCol_ - keyFromCol_) * t;
    playerFromRow_ = playerRow_; playerFromCol_ = playerCol_;
    keyFromRow_ = keyRow_; keyFromCol_ = keyCol_;
    playerToRow_ = static_cast<float>(model_.player().row);
    playerToCol_ = static_cast<float>(model_.player().col);
    keyToRow_ = static_cast<float>(model_.key().row);
    keyToCol_ = static_cast<float>(model_.key().col);
    animationStarted_ = now;
}
bool GraphicalView::isAnimating() const { return GetTime() - animationStarted_ < AnimationSeconds; }
void GraphicalView::draw() {
    buttons_.clear();
    drawBackground();
    switch (screen_) {
        case controller::Screen::MainMenu: drawMenu(); break;
        case controller::Screen::LevelSelect: drawLevelSelect(); break;
        case controller::Screen::Playing: drawGame(); break;
        case controller::Screen::Paused: drawGame(); drawOverlay(); break;
        case controller::Screen::Won: drawGame(); drawOverlay(); break;
        case controller::Screen::Lost: drawGame(); drawOverlay(); break;
    }
}
void GraphicalView::drawBackground() const {
    const int w = GetScreenWidth(), h = GetScreenHeight();
    DrawRectangleGradientV(0, 0, w, h, Color{16, 67, 74, 255}, Color{10, 35, 43, 255});
    DrawCircleGradient({static_cast<float>(w - 60), 60.0f}, static_cast<float>(std::max(w, h)) * 0.53f,
                       Color{30, 104, 109, 46}, Color{8, 32, 40, 0});
    DrawRectangleGradientV(0, h - 150, w, 150, Color{7, 32, 38, 0}, Color{4, 22, 28, 120});
    for (int i = 0; i < 7; ++i) DrawCircleLines(70 + i * 19, h - 65, 12 + i * 13, Color{130, 196, 184, 12});
}
void GraphicalView::drawTextCentered(const char* text, int y, int fontSize, Color color) const {
    DrawText(text, GetScreenWidth() / 2 - MeasureText(text, fontSize) / 2, y, fontSize, color);
}
void GraphicalView::drawButton(const char* label, Rectangle bounds, controller::UiAction action, Color color) {
    const bool hover = CheckCollisionPointRec(GetMousePosition(), bounds);
    DrawRectangleRounded({bounds.x, bounds.y + 5, bounds.width, bounds.height}, 0.28f, 10, Color{4, 25, 31, 130});
    DrawRectangleRounded(bounds, 0.28f, 10, hover ? Color{static_cast<unsigned char>(std::min(255, color.r + 23)), static_cast<unsigned char>(std::min(255, color.g + 23)), static_cast<unsigned char>(std::min(255, color.b + 23)), 255} : color);
    DrawRectangleRoundedLinesEx(bounds, 0.28f, 10, 2, Color{207, 235, 224, 90});
    const int font = bounds.height < 48 ? 17 : 20;
    DrawText(label, static_cast<int>(bounds.x + (bounds.width - MeasureText(label, font)) / 2), static_cast<int>(bounds.y + (bounds.height - font) / 2), font, Cream);
    buttons_.push_back({bounds, {action, 0}});
}
void GraphicalView::drawMenu() {
    drawTextCentered("DUNGEON HEART", 100, 54, Cream);
    drawTextCentered("A SMALL PUZZLE ABOUT A VERY BRAVE HEART", 162, 17, Muted);
    const Vector2 heart{static_cast<float>(GetScreenWidth() / 2), 280.0f + std::sin(static_cast<float>(GetTime()) * 2.2f) * 5.0f};
    drawHeart(heart, 94.0f, static_cast<float>(GetTime()));
    const float x = GetScreenWidth() / 2.0f - 130.0f;
    drawButton("PLAY", {x, 384, 260, 54}, controller::UiAction::Play, Color{170, 76, 105, 255});
    drawButton("LEVEL SELECT", {x, 451, 260, 50}, controller::UiAction::LevelSelect);
    drawButton("EXIT", {x, 514, 260, 50}, controller::UiAction::Exit, Color{83, 73, 78, 255});
    drawTextCentered("PUSH THE KEY TO THE LOCK. SOME FLOORS ARE NOT WHAT THEY SEEM.", GetScreenHeight() - 50, 15, Muted);
}
void GraphicalView::drawLevelSelect() {
    drawTextCentered("CHOOSE A DUNGEON", 58, 38, Cream);
    drawTextCentered("THE DEEPER YOU GO, THE HARDER THE PUZZLE", 106, 15, Muted);
    const int count = static_cast<int>(levelNames_.size());
    const int columns = GetScreenWidth() >= 760 ? 3 : 2;
    const int rows = std::max(1, (count + columns - 1) / columns);
    const float gap = 14.0f, top = 146.0f;
    const float cardW = std::min(290.0f, (GetScreenWidth() - 80.0f - gap * (columns - 1)) / columns);
    const float cardH = std::clamp((GetScreenHeight() - top - 100.0f - gap * (rows - 1)) / rows, 44.0f, 84.0f);
    const float left = (GetScreenWidth() - (cardW * columns + gap * (columns - 1))) / 2.0f;
    for (int i = 0; i < count; ++i) {
        const Rectangle bounds{left + (i % columns) * (cardW + gap), top + (i / columns) * (cardH + gap), cardW, cardH};
        drawLevelCard(static_cast<std::size_t>(i), bounds);
    }
    drawButton("BACK", {GetScreenWidth() / 2.0f - 160.0f, top + rows * (cardH + gap) + 6.0f, 320, 48}, controller::UiAction::Back, Color{76, 79, 82, 255});
}
void GraphicalView::drawLevelCard(std::size_t index, Rectangle b) {
    const int tier = tierOf(static_cast<int>(index), static_cast<int>(levelNames_.size()));
    const Color accent = tierColor(tier);
    const bool hover = CheckCollisionPointRec(GetMousePosition(), b);
    const bool current = static_cast<int>(index) == levelIndex_;
    DrawRectangleRounded({b.x, b.y + 5, b.width, b.height}, 0.22f, 10, Color{4, 25, 31, 130});
    DrawRectangleRounded(b, 0.22f, 10, hover ? Color{62, 124, 127, 255} : Color{40, 94, 98, 255});
    DrawRectangleRoundedLinesEx(b, 0.22f, 10, current ? 3.0f : 2.0f, current ? withAlpha(Gold, 230) : Color{207, 235, 224, 70});
    DrawRectangleRounded({b.x + 12, b.y + 12, 5, b.height - 24}, 1.0f, 6, accent);
    const char* number = TextFormat("%02d", static_cast<int>(index) + 1);
    DrawText(number, static_cast<int>(b.x + 28), static_cast<int>(b.y + (b.height - 30) / 2), 30, Cream);
    const float textX = b.x + 82, textW = b.width - 94;
    const std::string name = upper(levelNames_[index]);
    int font = 17;
    while (font > 11 && MeasureText(name.c_str(), font) > textW) --font;
    const float middle = b.y + b.height / 2;
    DrawText(name.c_str(), static_cast<int>(textX), static_cast<int>(middle - font - 3), font, Cream);
    DrawText(tierName(tier), static_cast<int>(textX), static_cast<int>(middle + 5), 13, accent);
    const float dotsX = textX + MeasureText(tierName(tier), 13) + 12;
    for (int d = 0; d < 4; ++d)
        DrawCircleV({dotsX + d * 12.0f, middle + 11.5f}, 4.0f, d <= tier ? accent : Color{150, 190, 186, 60});
    buttons_.push_back({b, {controller::UiAction::SelectLevel, index}});
}
Vector2 GraphicalView::cellCenter(float row, float col, float size, Vector2 origin) const {
    return {origin.x + col * size + size * 0.5f, origin.y + row * size + size * 0.5f};
}
void GraphicalView::drawCell(int row, int col, float x, float y, float size) const {
    const model::CellType type = model_.level().grid().at({row, col});
    if (type == model::CellType::Wall) {
        DrawRectangleRounded({x + 2, y + 5, size - 4, size - 4}, 0.19f, 6, Color{5, 29, 35, 190});
        DrawRectangleRounded({x + 2, y + 1, size - 4, size - 7}, 0.19f, 6, Color{217, 178, 164, 255});
        DrawRectangleRounded({x + 7, y + 5, size - 14, size - 15}, 0.17f, 6, Color{247, 218, 198, 255});
        DrawLineEx({x + 10, y + 8}, {x + size - 10, y + 8}, 2, Color{255, 241, 221, 180});
        return;
    }
    DrawRectangleRounded({x + 2, y + 2, size - 4, size - 4}, 0.12f, 6, ((row + col) % 2 == 0) ? Color{40, 101, 102, 255} : Color{35, 91, 95, 255});
    // Holes are never drawn: they look exactly like floor, even after the heart or the key fell into one.
    if (type == model::CellType::Lock) {
        const Vector2 c{x + size * .5f, y + size * .5f};
        drawLock(c, size * .72f, model_.status() == model::GameStatus::Won);
    }
}
void GraphicalView::drawHeart(Vector2 c, float size, float pulse, unsigned char alpha) const {
    const float beat = 1.0f + std::sin(pulse * 6.0f) * .025f;
    const float s = size * beat;
    DrawEllipse(static_cast<int>(c.x), static_cast<int>(c.y + size * .39f), size * .34f, size * .10f, fade(Color{5, 30, 36, 120}, alpha));
    const Vector2 left{c.x - s * .20f, c.y - s * .08f};
    const Vector2 right{c.x + s * .20f, c.y - s * .08f};
    DrawTriangle({c.x - s*.48f, c.y - s*.02f}, {c.x, c.y + s*.53f}, {c.x + s*.48f, c.y - s*.02f}, fade(Color{103, 42, 67, 255}, alpha));
    DrawCircleV(left, s*.28f, fade(Color{103, 42, 67, 255}, alpha)); DrawCircleV(right, s*.28f, fade(Color{103, 42, 67, 255}, alpha));
    DrawTriangle({c.x - s*.43f, c.y - s*.02f}, {c.x, c.y + s*.46f}, {c.x + s*.43f, c.y - s*.02f}, fade(Coral, alpha));
    DrawCircleV(left, s*.235f, fade(Coral, alpha)); DrawCircleV(right, s*.235f, fade(Coral, alpha));
    DrawEllipse(static_cast<int>(c.x - s*.20f), static_cast<int>(c.y - s*.20f), s*.09f, s*.035f, fade(Color{255, 177, 190, 150}, alpha));
    DrawCircleV({c.x - size * .16f, c.y - size * .04f}, size * .105f, fade(Color{255, 247, 232, 255}, alpha));
    DrawCircleV({c.x + size * .16f, c.y - size * .04f}, size * .105f, fade(Color{255, 247, 232, 255}, alpha));
    DrawCircleV({c.x - size * .145f, c.y - size * .02f}, size * .045f, fade(Ink, alpha));
    DrawCircleV({c.x + size * .175f, c.y - size * .02f}, size * .045f, fade(Ink, alpha));
    DrawEllipse(static_cast<int>(c.x), static_cast<int>(c.y + size * .19f), size * .07f, size * .035f, fade(Color{125, 43, 74, 255}, alpha));
    DrawCircleV({c.x - size * .28f, c.y + size * .08f}, size * .045f, fade(Color{255, 178, 177, 130}, alpha));
    DrawCircleV({c.x + size * .28f, c.y + size * .08f}, size * .045f, fade(Color{255, 178, 177, 130}, alpha));
}
void GraphicalView::drawKey(Vector2 c, float size, float pulse, unsigned char alpha) const {
    const float s = size / 64.0f * (1.0f + std::sin(pulse * 4.0f) * .025f);
    const Color dark = withAlpha(Color{73, 91, 103, 255}, alpha), silver = withAlpha(Silver, alpha), hi = withAlpha(Color{244, 251, 255, 255}, alpha);
    DrawCircleV({c.x - 13*s, c.y}, 13*s, dark); DrawCircleV({c.x - 13*s, c.y - 2*s}, 12*s, silver);
    DrawCircleV({c.x - 13*s, c.y - 2*s}, 5*s, Color{37, 86, 91, alpha});
    DrawRectanglePro({c.x + 4*s, c.y - 4*s, 34*s, 8*s}, {0,0}, 0, dark);
    DrawRectanglePro({c.x + 3*s, c.y - 4*s, 35*s, 6*s}, {0,0}, 0, silver);
    DrawRectangle(static_cast<int>(c.x + 25*s), static_cast<int>(c.y), static_cast<int>(5*s), static_cast<int>(10*s), silver);
    DrawRectangle(static_cast<int>(c.x + 34*s), static_cast<int>(c.y), static_cast<int>(5*s), static_cast<int>(7*s), silver);
    DrawLineEx({c.x - 18*s, c.y - 8*s}, {c.x - 12*s, c.y - 10*s}, 2*s, hi);
}
void GraphicalView::drawLock(Vector2 c, float size, bool opened) const {
    const float s = size / 60.0f;
    DrawRectangleRounded({c.x - 20*s, c.y - 2*s, 40*s, 30*s}, .18f, 6, Color{65, 45, 41, 255});
    DrawCircleLinesEx({c.x, c.y - 7*s}, 13*s, 5*s, Gold);
    DrawRectangle(static_cast<int>(c.x - 14*s), static_cast<int>(c.y - 8*s), static_cast<int>(28*s), static_cast<int>(17*s), Color{35, 72, 75, 255});
    DrawCircleV({c.x, c.y + 6*s}, 21*s, opened ? Color{255, 218, 112, 255} : Gold);
    DrawCircleV({c.x, c.y + 6*s}, 13*s, Color{195, 128, 45, 255});
    DrawCircleV({c.x, c.y + 1*s}, 3*s, Color{83, 55, 34, 255});
    DrawRectangle(static_cast<int>(c.x - 2*s), static_cast<int>(c.y + 2*s), static_cast<int>(4*s), static_cast<int>(9*s), Color{83, 55, 34, 255});
}
void GraphicalView::drawGame() {
    const int sw = GetScreenWidth(), sh = GetScreenHeight();
    const auto& grid = model_.level().grid();
    const float cell = std::clamp(std::min((sw - 420.0f) / grid.cols(), (sh - 220.0f) / grid.rows()), 36.0f, 76.0f);
    const float boardW = grid.cols() * cell, boardH = grid.rows() * cell;
    const float left = (sw - boardW - 250.0f) / 2.0f;
    const float top = std::max(112.0f, (sh - boardH) / 2.0f + 25.0f);
    const Vector2 origin{left + 20, top + 20};
    const int tier = tierOf(levelIndex_, levelCount_);
    const char* header = TextFormat("DUNGEON  /  LEVEL %02d OF %02d  /  ", levelIndex_ + 1, levelCount_);
    DrawText(header, 42, 28, 20, Muted);
    DrawText(tierName(tier), 42 + MeasureText(header, 20), 28, 20, tierColor(tier));
    DrawText(model_.level().name().c_str(), 42, 59, 27, Cream);
    DrawText(TextFormat("MOVES  %03u", model_.moves()), sw - 175, 40, 17, Muted);
    DrawRectangleRounded({left, top, boardW + 40, boardH + 40}, .06f, 8, Color{5, 31, 37, 155});
    DrawRectangleRoundedLinesEx({left, top, boardW + 40, boardH + 40}, .06f, 8, 2, Color{166, 209, 194, 50});
    for (int r = 0; r < grid.rows(); ++r) for (int c = 0; c < grid.cols(); ++c)
        drawCell(r, c, origin.x + c * cell, origin.y + r * cell, cell);
    const float anim = ease(static_cast<float>((GetTime() - animationStarted_) / AnimationSeconds));
    const float pr = playerFromRow_ + (playerToRow_ - playerFromRow_) * anim;
    const float pc = playerFromCol_ + (playerToCol_ - playerFromCol_) * anim;
    const float kr = keyFromRow_ + (keyToRow_ - keyFromRow_) * anim;
    const float kc = keyFromCol_ + (keyToCol_ - keyFromCol_) * anim;
    const float bob = std::sin(static_cast<float>(GetTime()) * 4.0f) * cell * .025f;
    // Whatever fell into a hole (heart or key) shrinks/fades out while it slides onto the hole.
    const bool heartFell = model_.heartFell();
    const bool keyFell = model_.status() == model::GameStatus::Lost && !heartFell;
    const auto vanish = static_cast<unsigned char>(std::max(0.0f, 255.0f * (1.0f - anim)));
    drawKey(cellCenter(kr, kc, cell, origin), cell * .72f, static_cast<float>(GetTime()), keyFell ? vanish : 255);
    const Vector2 heartAt = cellCenter(pr, pc, cell, origin);
    drawHeart({heartAt.x, heartAt.y + (heartFell ? 0.0f : bob)}, cell * .78f * (heartFell ? 1.0f - .6f * anim : 1.0f),
              static_cast<float>(GetTime()), heartFell ? vanish : 255);
    const float panelX = left + boardW + 63;
    DrawText("CONTROLS", static_cast<int>(panelX), static_cast<int>(top + 15), 15, Muted);
    DrawText("WASD / ARROWS", static_cast<int>(panelX), static_cast<int>(top + 43), 17, Cream);
    drawButton("UNDO  [U]", {panelX, top + 89, 150, 44}, controller::UiAction::Undo, Color{54, 87, 91, 255});
    drawButton("RESTART  [R]", {panelX, top + 145, 150, 44}, controller::UiAction::Restart, Color{54, 87, 91, 255});
    drawButton("PAUSE  [ESC]", {panelX, top + 201, 150, 44}, controller::UiAction::Pause, Color{54, 87, 91, 255});
    DrawText("PUSH KEY TO LOCK", static_cast<int>(panelX), static_cast<int>(top + 280), 14, Muted);
    DrawText("SOME FLOORS HIDE", static_cast<int>(panelX), static_cast<int>(top + 302), 14, Muted);
    DrawText("BOTTOMLESS PITS", static_cast<int>(panelX), static_cast<int>(top + 324), 14, Muted);
    if (screen_ == controller::Screen::Paused || screen_ == controller::Screen::Won || screen_ == controller::Screen::Lost) return;
}
void GraphicalView::drawOverlay() {
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Color{4, 21, 27, 175});
    const float x = GetScreenWidth() / 2.0f - 180.0f;
    if (screen_ == controller::Screen::Paused) {
        drawTextCentered("PAUSED", 210, 42, Cream);
        drawButton("CONTINUE", {x, 300, 360, 52}, controller::UiAction::Resume, Color{53, 108, 106, 255});
        drawButton("RESTART", {x, 365, 360, 48}, controller::UiAction::Restart);
        drawButton("MAIN MENU", {x, 425, 360, 48}, controller::UiAction::MainMenu, Color{79, 75, 79, 255});
    } else if (screen_ == controller::Screen::Won) {
        drawTextCentered("LEVEL COMPLETED!", 205, 38, Color{255, 216, 118, 255});
        drawTextCentered(levelIndex_ + 1 < levelCount_ ? "THE HEART IS FREE" : "EVERY DUNGEON IS CLEARED", 252, 18, Cream);
        const auto next = levelIndex_ + 1 < levelCount_ ? controller::UiAction::NextLevel : controller::UiAction::LevelSelect;
        drawButton(levelIndex_ + 1 < levelCount_ ? "NEXT LEVEL" : "LEVEL SELECT", {x, 315, 360, 52}, next, Color{166, 94, 75, 255});
        drawButton("RESTART", {x, 380, 360, 48}, controller::UiAction::Restart);
        drawButton("MAIN MENU", {x, 440, 360, 48}, controller::UiAction::MainMenu, Color{79, 75, 79, 255});
    } else {
        drawTextCentered("LEVEL FAILED!", 205, 40, Color{219, 134, 177, 255});
        drawTextCentered(model_.heartFell() ? "THE HEART FELL INTO THE DARK" : "THE KEY FELL INTO THE DARK", 252, 17, Cream);
        drawButton("RETRY", {x, 315, 360, 52}, controller::UiAction::Restart, Color{166, 94, 75, 255});
        drawButton("UNDO LAST MOVE", {x, 380, 360, 48}, controller::UiAction::Undo);
        drawButton("MAIN MENU", {x, 440, 360, 48}, controller::UiAction::MainMenu, Color{79, 75, 79, 255});
    }
}
GraphicalView::Hit GraphicalView::hitTest(Vector2 point) const {
    for (auto it = buttons_.rbegin(); it != buttons_.rend(); ++it) if (CheckCollisionPointRec(point, it->first)) return it->second;
    return {controller::UiAction::None, 0};
}
}
