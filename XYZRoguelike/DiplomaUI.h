#pragma once
#include <SFML/Graphics.hpp>
#include <algorithm>
#include <cmath>
#include <string>
#include <vector>
#include "DeveloperLevel.h"
#include "Inventory.h"

enum class Screen { Playing, Inventory, Paused, Defeat, Victory };
struct UIHostile { sf::Vector2f position; float health, maxHealth; int type; };
struct UIModel {
    float health = 100.f, maxHealth = 100.f, stamina = 100.f;
    int stage = 0, wave = 0, enemies = 0, defeated = 0;
    bool exitReady = false, nearExit = false;
    Screen screen = Screen::Playing;
    std::string notice;
    const XYZRoguelike::Inventory* inventory = nullptr;
    sf::Vector2f player, exit;
    std::vector<UIHostile> hostiles;
};

// Night Watch's copper, slate and sea-green field interface.
class DiplomaUI {
public:
    bool Load() { return font.loadFromFile("Resources/Fonts/Roboto-Regular.ttf"); }
    // Returns the quick slot beneath the mouse, or zero when it is on the field.
    int QuickActionAt(sf::Vector2i point, sf::Vector2u size, Screen screen) const {
        const float x = float(point.x), y = float(point.y), width = float(size.x), height = float(size.y);
        const float start = width * .5f - 138.f;
        if (y >= height - 97.f && y < height - 25.f)
            for (int i = 0; i < 3; ++i)
                if (x >= start + i * 96.f && x < start + i * 96.f + 84.f) return i + 1;
        if (screen == Screen::Inventory) {
            const float bx = width * .5f - 175.f, by = std::max(85.f, height * .5f - 160.f);
            if (x >= bx + 18.f && x < bx + 332.f)
                for (int i = 0; i < 3; ++i)
                    if (y >= by + 81.f + i * 68.f && y < by + 139.f + i * 68.f) return i + 1;
        }
        return 0;
    }
    void Draw(sf::RenderWindow& window, const UIModel& m) const {
        const sf::View old = window.getView();
        window.setView(window.getDefaultView());
        const float width = float(window.getSize().x), height = float(window.getSize().y);
        Hud(window, m, width, height);
        if (m.screen == Screen::Inventory) InventoryPanel(window, m, width, height);
        else if (m.screen != Screen::Playing) EndPanel(window, m, width, height);
        window.setView(old);
    }
private:
    sf::Font font;
    const sf::Color ink{11, 16, 25, 245}, panel{28, 38, 48, 246};
    const sf::Color edge{120, 91, 67}, copper{225, 175, 107}, parchment{239, 225, 194};
    const sf::Color teal{99, 202, 186}, red{209, 77, 91}, muted{145, 161, 162};

    static void Rect(sf::RenderWindow& w, float x, float y, float width, float height, sf::Color color) {
        sf::RectangleShape shape({width, height}); shape.setPosition(x, y); shape.setFillColor(color); w.draw(shape);
    }
    void Frame(sf::RenderWindow& w, float x, float y, float width, float height) const {
        Rect(w, x + 3.f, y + 4.f, width, height, sf::Color(5, 9, 15, 170));
        Rect(w, x, y, width, height, ink);
        Rect(w, x + 3.f, y + 3.f, width - 6.f, height - 6.f, edge);
        Rect(w, x + 5.f, y + 5.f, width - 10.f, height - 10.f, panel);
        Rect(w, x + 9.f, y + 9.f, 18.f, 2.f, copper);
        Rect(w, x + width - 26.f, y + height - 11.f, 18.f, 2.f, copper);
    }
    void Text(sf::RenderWindow& w, const std::string& value, float x, float y,
              unsigned size, sf::Color color) const {
        sf::Text text(value, font, size); text.setPosition(x, y); text.setFillColor(color); w.draw(text);
    }
    void Meter(sf::RenderWindow& w, float x, float y, float width, float fraction, sf::Color fill) const {
        Rect(w, x, y, width, 10.f, ink);
        Rect(w, x + 2.f, y + 2.f, width - 4.f, 6.f, sf::Color(66, 75, 79));
        Rect(w, x + 2.f, y + 2.f, (width - 4.f) * std::max(0.f, std::min(1.f, fraction)), 6.f, fill);
    }
    void Heart(sf::RenderWindow& w, float x, float y, bool filled) const {
        static const char* pixels[] = {".XX.XX.", "XXXXXXX", "XXXXXXX", ".XXXXX.", "..XXX..", "...X..."};
        for (int row = 0; row < 6; ++row)
            for (int col = 0; col < 7; ++col)
                if (pixels[row][col] == 'X')
                    Rect(w, x + col * 3.f, y + row * 3.f, 3.f, 3.f,
                         filled ? red : sf::Color(70, 65, 73));
    }
    void Icon(sf::RenderWindow& w, XYZRoguelike::InventoryItem::Kind kind, float x, float y) const {
        if (kind == XYZRoguelike::InventoryItem::Kind::Potion) {
            Rect(w, x + 12.f, y + 9.f, 12.f, 5.f, copper);
            Rect(w, x + 9.f, y + 14.f, 18.f, 18.f, red);
            Rect(w, x + 12.f, y + 16.f, 5.f, 11.f, sf::Color(255, 170, 167));
        } else if (kind == XYZRoguelike::InventoryItem::Kind::Sword) {
            Rect(w, x + 17.f, y + 4.f, 5.f, 23.f, sf::Color(188, 224, 225));
            Rect(w, x + 12.f, y + 26.f, 15.f, 4.f, copper);
            Rect(w, x + 17.f, y + 30.f, 5.f, 9.f, edge);
        } else {
            sf::CircleShape arc(15.f, 18); arc.setPosition(x + 4.f, y + 4.f);
            arc.setFillColor(sf::Color::Transparent); arc.setOutlineThickness(3.f);
            arc.setOutlineColor(copper); w.draw(arc);
            Rect(w, x + 19.f, y + 6.f, 2.f, 27.f, parchment);
            Rect(w, x + 7.f, y + 20.f, 24.f, 2.f, teal);
        }
    }
    void Hud(sf::RenderWindow& w, const UIModel& m, float width, float height) const {
        static const char* names[] = {"RUINS", "OLD COURT", "DARKWOOD"};
        Frame(w, 16.f, 15.f, 280.f, 128.f);
        Text(w, "NIGHT WATCH", 30.f, 22.f, 16, copper);
        const float hpRatio = m.health / std::max(1.f, m.maxHealth);
        for (int i = 0; i < 5; ++i) Heart(w, 30.f + i * 27.f, 51.f, hpRatio > i / 5.f);
        Text(w, std::to_string(int(std::ceil(m.health))) + "/" + std::to_string(int(m.maxHealth)), 185.f, 48.f, 16, parchment);
        Text(w, "STAMINA", 30.f, 77.f, 12, muted);
        Meter(w, 102.f, 84.f, 176.f, m.stamina / 100.f, teal);
        Text(w, std::string("ACT ") + std::to_string(m.stage + 1) + " / 3  " + names[std::max(0, std::min(2, m.stage))],
             30.f, 105.f, 14, parchment);

        const float bx = width * .5f - 180.f;
        Frame(w, bx, 15.f, 360.f, 66.f);
        if (!m.hostiles.empty()) {
            const UIHostile* focus = &m.hostiles.front();
            float distance = 1e30f;
            for (const auto& enemy : m.hostiles) {
                const sf::Vector2f delta = enemy.position - m.player;
                const float squared = delta.x * delta.x + delta.y * delta.y;
                if (squared < distance) { distance = squared; focus = &enemy; }
            }
            Text(w, focus->type == 0 ? "RAIDER  /  NEAREST" : "SCOUT  /  NEAREST", bx + 18.f, 20.f, 15, parchment);
            Meter(w, bx + 18.f, 52.f, 324.f, focus->health / std::max(1.f, focus->maxHealth), red);
        } else {
            Text(w, m.exitReady ? "THE GATE IS OPEN" : "THE NIGHT IS QUIET", bx + 18.f, 20.f, 16, teal);
            Text(w, m.exitReady ? (m.nearExit ? "E  ENTER THE GATE" : "Follow the light to the east")
                                : "Watch for the next wave", bx + 18.f, 45.f, 14, parchment);
        }

        const float mx = width - 204.f;
        Frame(w, mx, 15.f, 188.f, 157.f);
        Text(w, "FIELD MAP", mx + 15.f, 21.f, 13, copper);
        Rect(w, mx + 16.f, 48.f, 156.f, 99.f, ink);
        Rect(w, mx + 20.f, 52.f, 148.f, 91.f, sf::Color(49, 64, 62));
        for (int i = 1; i < 4; ++i) Rect(w, mx + 20.f + i * 37.f, 52.f, 1.f, 91.f, sf::Color(73, 91, 84));
        for (int i = 1; i < 3; ++i) Rect(w, mx + 20.f, 52.f + i * 30.f, 148.f, 1.f, sf::Color(73, 91, 84));
        auto point = [&](sf::Vector2f p, sf::Color color, float size) {
            const float px = mx + 20.f + std::max(0.f, std::min(1.f, p.x / (XYZRoguelike::DeveloperLevel::Width * 64.f))) * 144.f;
            const float py = 52.f + (1.f - std::max(0.f, std::min(1.f, p.y / (XYZRoguelike::DeveloperLevel::Height * 64.f)))) * 87.f;
            Rect(w, px - 1.f, py - 1.f, size + 2.f, size + 2.f, ink);
            Rect(w, px, py, size, size, color);
        };
        if (m.exitReady) point(m.exit, teal, 6.f);
        for (const auto& enemy : m.hostiles) point(enemy.position, red, 4.f);
        point(m.player, parchment, 6.f);

        Frame(w, 16.f, height - 153.f, 292.f, 106.f);
        Text(w, "FIELD NOTES", 30.f, height - 146.f, 14, copper);
        Text(w, "WAVE " + std::to_string(m.wave) + "/2    HOSTILES " + std::to_string(m.enemies),
             30.f, height - 121.f, 14, parchment);
        Text(w, "DEFEATED " + std::to_string(m.defeated), 30.f, height - 99.f, 13, muted);
        if (!m.notice.empty()) Text(w, m.notice, 30.f, height - 76.f, 13, teal);

        const float by = height - 97.f, hx = width * .5f - 138.f;
        for (int i = 0; i < 3; ++i) {
            const float x = hx + i * 96.f;
            const bool equipped = m.inventory && i < 2 && m.inventory->Items()[i].equipped;
            Frame(w, x, by, 84.f, 72.f);
            if (equipped) Rect(w, x + 6.f, by + 6.f, 72.f, 3.f, teal);
            Text(w, std::to_string(i + 1), x + 10.f, by + 8.f, 13, copper);
            Icon(w, static_cast<XYZRoguelike::InventoryItem::Kind>(i), x + 22.f, by + 12.f);
            Text(w, i == 0 ? "SWORD" : (i == 1 ? "BOW" : "POTION"), x + 11.f, by + 47.f, 12, parchment);
            if (i == 2 && m.inventory)
                Text(w, std::to_string(m.inventory->Count(XYZRoguelike::InventoryItem::Kind::Potion)), x + 64.f, by + 9.f, 12, teal);
        }
        Text(w, "WASD MOVE   SHIFT SPRINT   MOUSE/SPACE ATTACK   1/2 WEAPON   3/H HEAL   I PACK   ESC PAUSE",
             17.f, height - 23.f, 12, parchment);
    }
    void InventoryPanel(sf::RenderWindow& w, const UIModel& m, float width, float height) const {
        const float x = width * .5f - 175.f, y = std::max(85.f, height * .5f - 160.f);
        Frame(w, x, y, 350.f, 306.f);
        Text(w, "TRAVEL PACK", x + 20.f, y + 15.f, 22, copper);
        Text(w, "Choose 1/2  |  Drink 3/H  |  Close I/Esc", x + 20.f, y + 49.f, 13, parchment);
        if (!m.inventory) return;
        for (std::size_t i = 0; i < m.inventory->Items().size(); ++i) {
            const auto& item = m.inventory->Items()[i];
            const float row = y + 81.f + 68.f * float(i);
            Rect(w, x + 18.f, row, 314.f, 58.f, ink);
            Rect(w, x + 21.f, row + 3.f, 308.f, 52.f, item.equipped ? sf::Color(50, 81, 77) : sf::Color(47, 57, 65));
            Icon(w, item.kind, x + 26.f, row + 8.f);
            Text(w, item.name, x + 85.f, row + 9.f, 17, parchment);
            Text(w, item.equipped ? "EQUIPPED" : "QTY " + std::to_string(item.quantity),
                 x + 85.f, row + 32.f, 12, item.equipped ? teal : muted);
        }
    }
    void EndPanel(sf::RenderWindow& w, const UIModel& m, float width, float height) const {
        Rect(w, 0.f, 0.f, width, height, sf::Color(8, 12, 19, 170));
        const float x = width * .5f - 230.f, y = height * .5f - 112.f;
        Frame(w, x, y, 460.f, 224.f);
        if (m.screen == Screen::Paused) {
            Text(w, "THE WATCH RESTS", x + 24.f, y + 25.f, 27, copper);
            Text(w, "Esc  return to the field", x + 24.f, y + 94.f, 18, parchment);
            Text(w, "I  open the travel pack", x + 24.f, y + 130.f, 17, parchment);
        } else {
            Text(w, m.screen == Screen::Victory ? "DAWN BREAKS" : "THE WATCH HAS FALLEN", x + 24.f, y + 25.f, 26, copper);
            Text(w, "Enemies defeated: " + std::to_string(m.defeated), x + 24.f, y + 96.f, 18, parchment);
            Text(w, "R  begin a new run", x + 24.f, y + 143.f, 18, teal);
        }
    }
};
