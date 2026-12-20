#pragma once
#include <SFML/Graphics.hpp>
#include <string>
using namespace std;

const sf::Color WHITE(255, 255, 255);
const sf::Color RED(255, 99, 99);
const sf::Color GREY(100, 112, 133);

// Colours of the window
class Theme {
public:
    bool dark;
    sf::Color accent;
    sf::Color ink;          // text on top of the accent colour
    sf::Color background;
    sf::Color panel;
    sf::Color card;
    sf::Color border;
    sf::Color hover;
    sf::Color input;
    sf::Color text;
    sf::Color muted;
    sf::Color link;
    sf::Color highlight;
    sf::Color edge;
    sf::Color slots[4];     // hash table slots with 0, 1, 2 and 3+ words

    Theme() { setDark(true); }

    // Switches between light and dark colours
    void setDark(bool on) {
        dark = on;
        accent = sf::Color(200, 255, 77);
        ink = sf::Color(14, 18, 8);
        if (!dark) {
            background = sf::Color(246, 247, 244);
            panel = WHITE;
            card = sf::Color(237, 239, 234);
            border = sf::Color(212, 216, 207);
            hover = sf::Color(228, 232, 222);
            input = WHITE;
            text = sf::Color(20, 23, 18);
            muted = sf::Color(96, 102, 92);
            link = sf::Color(66, 98, 0);
            highlight = sf::Color(219, 250, 148);
            edge = sf::Color(205, 210, 199);
            slots[0] = sf::Color(228, 231, 224);
            slots[1] = sf::Color(190, 220, 120);
            slots[2] = sf::Color(124, 170, 34);
            slots[3] = sf::Color(58, 88, 0);
        }
        else {
            background = sf::Color(8, 9, 12);
            panel = sf::Color(14, 16, 20);
            card = sf::Color(20, 23, 28);
            border = sf::Color(42, 47, 55);
            hover = sf::Color(26, 30, 36);
            input = sf::Color(16, 18, 23);
            text = sf::Color(240, 243, 238);
            muted = sf::Color(142, 149, 158);
            link = accent;
            highlight = sf::Color(66, 86, 22);
            edge = sf::Color(44, 50, 58);
            slots[0] = sf::Color(24, 27, 33);
            slots[1] = sf::Color(66, 86, 30);
            slots[2] = sf::Color(126, 164, 50);
            slots[3] = sf::Color(200, 255, 77);
        }
    }

    // Every topic has its own colour. Unknown topics get one from their letters.
    sf::Color topicColor(const string& topic) {
        if (topic == "AI")          return dark ? sf::Color(51, 140, 237) : sf::Color(37, 125, 224);
        if (topic == "Programming") return dark ? sf::Color(231, 102, 36) : sf::Color(244, 114, 48);
        if (topic == "Space")       return dark ? sf::Color(0, 168, 136) : sf::Color(0, 184, 148);
        if (topic == "Health")      return dark ? sf::Color(210, 142, 5) : sf::Color(242, 166, 0);
        if (topic == "Sports")      return dark ? sf::Color(226, 77, 139) : sf::Color(238, 127, 172);

        int sum = 0;
        for (int i = 0; i < (int)topic.length(); i++)
            sum += (unsigned char)topic[i];
        if (sum % 2 == 0)
            return dark ? sf::Color(152, 135, 239) : sf::Color(106, 76, 226);
        return dark ? sf::Color(10, 172, 35) : sf::Color(0, 138, 23);
    }
};
