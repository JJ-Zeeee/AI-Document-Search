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

    TextBox(string hint, int limit) {
        placeholder = hint;
        maxLength = limit;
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
    Theme theme;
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
    void drawHeader();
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
    void textBox(sf::FloatRect r, TextBox& box, bool multiLine = false);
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
