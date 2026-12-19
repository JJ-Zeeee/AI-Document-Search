#pragma once
#include <SFML/Graphics.hpp>
#include <string>
using namespace std;

// COLOURS of the window, for the light and the dark mode

const sf::Color WHITE(255, 255, 255);
const sf::Color NAVY(24, 36, 61);
const sf::Color BLUE(37, 99, 235);
const sf::Color GREEN(22, 130, 84);
const sf::Color RED(200, 50, 50);
const sf::Color GREY(100, 112, 133);

class Theme {
public:
    bool dark;
    sf::Color background;
    sf::Color panel;
    sf::Color card;
    sf::Color border;
    sf::Color hover;
    sf::Color input;
    sf::Color text;
    sf::Color muted;        // less important text
    sf::Color link;         // titles that can be clicked
    sf::Color good;         // scores
    sf::Color header;
    sf::Color statusBar;
    sf::Color highlight;    // behind the search words in a document
    sf::Color edge;         // thin lines in the drawings
    sf::Color slots[4];     // hash table slots with 0, 1, 2 and 3+ words

    Theme() { setDark(false); }

    void setDark(bool on) {
        dark = on;
        if (!dark) {
            background = sf::Color(241, 244, 249);
            panel = WHITE;
            card = sf::Color(248, 250, 253);
            border = sf::Color(212, 219, 231);
            hover = sf::Color(229, 238, 255);
            input = WHITE;
            text = sf::Color(28, 35, 50);
            muted = sf::Color(92, 103, 124);
            link = BLUE;
            good = GREEN;
            header = NAVY;
            statusBar = sf::Color(226, 232, 242);
            highlight = sf::Color(255, 226, 120);
            edge = sf::Color(214, 221, 233);
            slots[0] = sf::Color(234, 238, 245);
            slots[1] = sf::Color(132, 185, 243);
            slots[2] = sf::Color(37, 125, 224);
            slots[3] = sf::Color(14, 61, 126);
        }
        else {
            background = sf::Color(15, 21, 33);
            panel = sf::Color(27, 36, 54);
            card = sf::Color(34, 45, 66);
            border = sf::Color(56, 70, 97);
            hover = sf::Color(45, 60, 90);
            input = sf::Color(34, 45, 66);
            text = sf::Color(235, 240, 248);
            muted = sf::Color(165, 177, 198);
            link = sf::Color(130, 178, 255);
            good = sf::Color(94, 210, 150);
            header = sf::Color(10, 15, 25);
            statusBar = sf::Color(22, 30, 46);
            highlight = sf::Color(122, 92, 10);
            edge = sf::Color(58, 72, 100);
            slots[0] = sf::Color(42, 54, 78);
            slots[1] = sf::Color(27, 100, 190);
            slots[2] = sf::Color(81, 156, 237);
            slots[3] = sf::Color(204, 227, 253);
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
