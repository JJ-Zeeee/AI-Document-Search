#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include "Theme.h"
#include "../modules/SearchEngine.h"
using namespace std;

// THE WINDOW (GUI). It only draws and reads the mouse and keyboard.
// All the real work is done by the SearchEngine class.
//
// App.cpp           : mouse, keyboard and the normal screens
// StructureView.cpp : the "How it works" screen that draws the data structures

enum Screen { HOME, RESULTS, DOCUMENT, ADD, STRUCTURES };
enum Tab { TAB_GRAPH, TAB_TREE, TAB_HEAP, TAB_HASH, TAB_SPEED };

const int MAX_LINES = 400;

// ---------- Sizes ----------
const int WIDTH = 1180;
const int HEIGHT = 680;
const float HEADER_H = 76;
const float STATUS_H = 30;
const float LEFT_W = 290;       // A-Z list
const float RIGHT_W = 270;      // "You may also like"

const float PANEL_Y = HEADER_H + 14;
const float PANEL_H = HEIGHT - HEADER_H - STATUS_H - 28;
const float MAIN_X = LEFT_W + 28;
const float MAIN_W = WIDTH - MAIN_X - 14;

// A simple text box. Typing always happens at the end of the text.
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

class App {
private:
    sf::RenderWindow window;
    float scale;                // 1 = normal size, 2 = everything twice as big
    sf::Vector2f viewCorner;    // top left corner of the visible area
    sf::Font font;
    sf::Font boldFont;
    Theme theme;
    SearchEngine engine;
    string dataPath;

    Screen screen;
    Screen previousScreen;      // where the Back button goes
    string status;              // message at the bottom
    bool running;

    // Mouse
    sf::Vector2f mouse;
    bool clicked;               // true only in the frame where the mouse was pressed

    // Text boxes
    TextBox searchBox;
    TextBox filterBox;
    TextBox titleBox;
    TextBox topicBox;
    TextBox contentBox;
    TextBox* activeBox;         // the box that receives the typing, or NULL

    // Left list (A-Z titles from the BST)
    int titles[MAX_DOCUMENTS];
    int titleCount;
    int titleScroll;

    // Search results
    string lastQuery;
    SearchResult results[MAX_DOCUMENTS];
    int resultCount;
    int resultScroll;

    // Open document
    int openId;
    string lines[MAX_LINES];    // content cut into lines that fit the panel
    int lineCount;
    int lineScroll;
    SearchResult similar[5];
    int similarCount;
    bool confirmDelete;
    string markedWords[MAX_QUERY_WORDS];    // search words to highlight
    int markedCount;

    // "How it works" screen
    Tab tab;
    int selectedId;                         // chosen document in the graph and the tree
    SearchResult visits[MAX_DOCUMENTS];     // order in which BFS reaches the documents
    int path[MAX_DOCUMENTS];                // nodes that a BST search visits
    int stepCount;                          // length of visits or path
    int step;                               // how many of them are shown so far
    sf::Clock stepClock;
    string shownQuery;                      // search used in the heap, hash table and speed tabs
    string shownWords[MAX_QUERY_WORDS];
    int shownWordCount;
    MaxHeap heap;
    HeapItem taken[HEAP_CAPACITY];          // items already taken out of the heap
    int takenCount;
    int selectedSlot;
    float hashTime;                         // microseconds
    float readTime;
    int wordsRead;
    int wordsFound;

    // Events
    bool handleEvents();
    void resize(float newWidth, float newHeight);
    void typeCharacter(sf::Uint32 c);
    void pasteText();
    void scroll(int amount);

    // Actions
    void refreshTitles();
    void chooseTitle(int docId);
    void runSearch();
    void openDocument(int docId);
    void wrapDocument();
    void goBack();
    void saveNewDocument();
    void deleteOpenDocument();
    void reload();

    // Drawing the parts of the window
    void draw();
    void drawHeader();
    void drawTitleList();
    void drawHome();
    void drawResults();
    void drawDocument();
    void drawAddForm();
    void drawStatus();

    // "How it works" screen (StructureView.cpp)
    void openTab(Tab newTab);
    void selectDocument(int docId);
    void refillHeap();
    void measureSpeed();
    bool nextStep();                        // moves the animation, true if something changed
    void drawStructures();
    void drawGraphTab();
    void drawTreeTab();
    void drawHeapTab();
    void drawHashTab();
    void drawSpeedTab();
    void drawInfo(const string& title, const string& info, float width);

    // Small drawing helpers
    void drawRect(sf::FloatRect r, sf::Color fill, sf::Color border);
    void drawCard(sf::FloatRect r, sf::Color fill, sf::Color border, float radius = 9);     // round corners
    void drawCircle(float x, float y, float radius, sf::Color fill, sf::Color border);
    void drawLine(sf::Vector2f a, sf::Vector2f b, float thickness, sf::Color color);
    void drawArrow(float x1, float x2, float y, sf::Color color);
    void drawText(const string& text, float x, float y, int size, sf::Color color, bool bold = false);
    void drawCentered(const string& text, float centerX, float y, int size, sf::Color color, bool bold = false);
    void drawMarkedLine(const string& line, float x, float y, int size);
    void drawTooltip(const string& text);
    bool button(sf::FloatRect r, const string& label, sf::Color color);     // true if clicked
    void textBox(sf::FloatRect r, TextBox& box, bool multiLine = false);
    bool isHover(sf::FloatRect r);
    bool isClicked(sf::FloatRect r);

    // Text measuring
    float letterWidth(char letter, int size, bool bold = false);
    float textWidth(const string& text, int size, bool bold = false);
    string fitText(const string& text, int size, float width, bool bold = false);
    int wrapText(const string& text, int size, float width, string result[], int maxLines);

public:
    App();
    bool start(const string& path);     // loads the fonts and the documents
    void run();
};
