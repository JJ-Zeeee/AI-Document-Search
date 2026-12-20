#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include "Theme.h"
#include "../modules/SearchEngine.h"
using namespace std;

// THE WINDOW (GUI). It only draws and reads the mouse and keyboard.
// All the real work is done by the SearchEngine class.

enum Screen { HOME, RESULTS, DOCUMENT, ADD, STRUCTURES };
enum Tab { TAB_GRAPH, TAB_TREE, TAB_HEAP, TAB_HASH, TAB_SPEED };

const int MAX_LINES = 400;
const int MAX_HOVERS = 64;

const int WIDTH = 1180;
const int HEIGHT = 680;
const float HEADER_H = 76;
const float STATUS_H = 30;
const float LEFT_W = 290;
const float RIGHT_W = 270;

const float PANEL_Y = HEADER_H + 14;
const float PANEL_H = HEIGHT - HEADER_H - STATUS_H - 28;
const float MAIN_X = LEFT_W + 28;
const float MAIN_W = WIDTH - MAIN_X - 14;

// A box where the user can type
class TextBox {
public:
    string text;
    string placeholder;
    int maxLength;
    float focus;                // 0 to 1, for the glow of the border

    TextBox(string hint, int limit) {
        placeholder = hint;
        maxLength = limit;
        focus = 0;
    }
};

// The window of the program
class App {
private:
    sf::RenderWindow window;
    float scale;
    sf::Vector2f viewCorner;
    sf::Font font;
    sf::Font boldFont;
    sf::Font iconFont;
    sf::Texture glowTexture;
    Theme theme;

    // Animation
    sf::Clock frameClock;
    sf::Clock screenClock;      // time since the screen was opened
    sf::Clock idleClock;        // time since the last mouse or key event
    float frameTime;
    bool moving;                // true while something is still moving
    float fade;                 // 0 to 1, how visible the drawing is
    float homeShow;             // 1 = home screen, 0 = any other screen
    float sideShow;             // 1 = the list on the left is open
    float tabLine;
    float drift;                // moves the stars on the home screen
    float driftSpeed;
    sf::Vector2f look;
    int hoverKey[MAX_HOVERS];
    float hoverValue[MAX_HOVERS];
    int nextHover;
    bool libraryOpen;

    SearchEngine engine;
    string dataPath;

    Screen screen;
    Screen previousScreen;
    string status;
    bool running;

    sf::Vector2f mouse;
    bool clicked;               // true only in the frame where the mouse was pressed

    TextBox searchBox;
    TextBox filterBox;
    TextBox titleBox;
    TextBox topicBox;
    TextBox contentBox;
    TextBox* activeBox;

    int titles[MAX_DOCUMENTS];
    int titleCount;
    int titleScroll;

    string lastQuery;
    SearchResult results[MAX_DOCUMENTS];
    int resultCount;
    int resultScroll;

    int openId;
    string lines[MAX_LINES];
    int lineCount;
    int lineScroll;
    SearchResult similar[5];
    int similarCount;
    bool confirmDelete;
    string markedWords[MAX_QUERY_WORDS];
    int markedCount;

    Tab tab;
    int selectedId;
    SearchResult visits[MAX_DOCUMENTS];
    int path[MAX_DOCUMENTS];
    int stepCount;
    int step;
    sf::Clock stepClock;
    string shownQuery;
    string shownWords[MAX_QUERY_WORDS];
    int shownWordCount;
    MaxHeap heap;
    HeapItem taken[HEAP_CAPACITY];
    int takenCount;
    int selectedSlot;
    float hashTime;
    float readTime;
    int wordsRead;
    int wordsFound;

    bool handleEvents();
    void resize(float newWidth, float newHeight);
    void typeCharacter(sf::Uint32 c);
    void pasteText();
    void scroll(int amount);

    void showScreen(Screen newScreen);
    void approach(float& value, float target, float speed);
    float appear(float delay);
    float hoverGlow(sf::FloatRect r);
    float stepProgress();
    int groupByTopic(int ids[], string topics[], int& topicCount);

    void refreshTitles();
    void chooseTitle(int docId);
    void runSearch();
    void openDocument(int docId);
    void wrapDocument();
    void goBack();
    void saveNewDocument();
    void deleteOpenDocument();
    void reload();

    void draw();
    void drawStars();
    void drawHeader();
    void drawSearchBox();
    void drawTitleList();
    void drawHome();
    void drawResults();
    void drawDocument();
    void drawAddForm();
    void drawStatus();

    void openTab(Tab newTab);
    void selectDocument(int docId);
    void refillHeap();
    void measureSpeed();
    bool nextStep();
    void drawStructures();
    void drawGraphTab();
    void drawTreeTab();
    void drawHeapTab();
    void drawHashTab();
    void drawSpeedTab();
    void drawInfo(const string& title, const string& info, float width);

    sf::Color faded(sf::Color color, float amount = 1);
    void drawGlow(float x, float y, float w, float h, sf::Color color, bool light = true);
    void drawIcon(sf::Uint32 icon, float x, float y, int size, sf::Color color);
    void drawRect(sf::FloatRect r, sf::Color fill, sf::Color border);
    void drawCard(sf::FloatRect r, sf::Color fill, sf::Color border, float radius = 9);
    void drawCircle(float x, float y, float radius, sf::Color fill, sf::Color border);
    void drawLine(sf::Vector2f a, sf::Vector2f b, float thickness, sf::Color color);
    void drawArrow(float x1, float x2, float y, sf::Color color);
    void drawText(const string& text, float x, float y, int size, sf::Color color, bool bold = false);
    void drawCentered(const string& text, float centerX, float y, int size, sf::Color color, bool bold = false);
    void drawMarkedLine(const string& line, float x, float y, int size);
    void drawTooltip(const string& text);
    bool button(sf::FloatRect r, const string& label, sf::Color color);
    bool navButton(sf::FloatRect r, sf::Uint32 icon, const string& label, const string& hint, bool active);
    void textBox(sf::FloatRect r, TextBox& box, bool multiLine = false, int size = 16, float left = 14, float radius = 10);
    bool isHover(sf::FloatRect r);
    bool isClicked(sf::FloatRect r);

    float letterWidth(char letter, int size, bool bold = false);
    float textWidth(const string& text, int size, bool bold = false);
    string fitText(const string& text, int size, float width, bool bold = false);
    int wrapText(const string& text, int size, float width, string result[], int maxLines);

public:
    App();
    bool start(const string& path);
    void run();
};
