#ifndef GUI_UTILS_H
#define GUI_UTILS_H

#include <SFML/Graphics.hpp>
#include <string>
#include <random>

namespace GUI {
    class RNG {
    private:
        static std::random_device rd;
        static std::mt19937 gen;

    public:
        static int roll(int min, int max) {
            std::uniform_int_distribution<> dist(min, max);
            return dist(rd());
        }
        
        static bool chance(double percentage) {
            std::uniform_real_distribution<> dist(0.0, 100.0);
            return dist(rd()) < percentage;
        }
    };

    struct Colors {
        static sf::Color Background;
        static sf::Color Panel;
        static sf::Color Text;
        static sf::Color Primary;
        static sf::Color Secondary;
        static sf::Color Success;
        static sf::Color Warning;
        static sf::Color Danger;
        static sf::Color HP_Green;
        static sf::Color MP_Blue;
        static sf::Color Gold_Yellow;
        static sf::Color Border;
    };

    class Utils {
    public:
        static sf::RectangleShape createRectangle(sf::Vector2f size, sf::Vector2f position, sf::Color color) {
            sf::RectangleShape rect(size);
            rect.setPosition(position);
            rect.setFillColor(color);
            return rect;
        }

        static sf::Text createText(const std::string& str, sf::Vector2f position, sf::Color color, float size = 20) {
            static sf::Font font;
            static bool loaded = font.loadFromFile("arial.ttf");
            (void)loaded;

            sf::Text text(str, font, static_cast<unsigned int>(size));
            text.setPosition(position);
            text.setFillColor(color);
            return text;
        }

        static void drawRoundedRectangle(sf::RenderWindow& window, sf::Vector2f size, sf::Vector2f position, sf::Color color, float radius = 5) {
            sf::RectangleShape rect(size);
            rect.setPosition(position);
            rect.setFillColor(color);
            window.draw(rect);
        }

        static void drawBar(sf::RenderWindow& window, const std::string& label, float current, float max, 
                          sf::Vector2f position, sf::Vector2f size, sf::Color color) {
            sf::RectangleShape bgBar(size);
            bgBar.setPosition(position);
            bgBar.setFillColor(sf::Color(50, 50, 50));
            window.draw(bgBar);

            float percentage = std::max(0.0f, std::min(1.0f, current / max));
            sf::RectangleShape fgBar(sf::Vector2f(size.x * percentage, size.y));
            fgBar.setPosition(position);
            fgBar.setFillColor(color);
            window.draw(fgBar);

            sf::Text labelText = createText(label, position - sf::Vector2f(20, 0), sf::Color::White, 16);
            window.draw(labelText);

            std::string valueStr = std::to_string(static_cast<int>(current)) + "/" + std::to_string(static_cast<int>(max));
            sf::Text valueText = createText(valueStr, position + sf::Vector2f(size.x + 5, 0), sf::Color::White, 16);
            window.draw(valueText);
        }

        static bool isMouseInRect(const sf::Vector2i& mousePos, sf::Vector2f position, sf::Vector2f size) {
            return mousePos.x >= position.x && mousePos.x <= position.x + size.x &&
                   mousePos.y >= position.y && mousePos.y <= position.y + size.y;
        }

        static float clamp(float value, float minVal, float maxVal) {
            return std::max(minVal, std::min(value, maxVal));
        }
    };

    inline sf::Color Colors::Background(30, 30, 40);
    inline sf::Color Colors::Panel(50, 50, 60);
    inline sf::Color Colors::Text(255, 255, 255);
    inline sf::Color Colors::Primary(70, 130, 180);
    inline sf::Color Colors::Secondary(100, 150, 200);
    inline sf::Color Colors::Success(50, 205, 50);
    inline sf::Color Colors::Warning(255, 215, 0);
    inline sf::Color Colors::Danger(220, 50, 50);
    inline sf::Color Colors::HP_Green(50, 205, 50);
    inline sf::Color Colors::MP_Blue(30, 144, 255);
    inline sf::Color Colors::Gold_Yellow(255, 215, 0);
    inline sf::Color Colors::Border(100, 100, 110);
}

#endif