#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include "../modules/SearchEngine.h"
using namespace std;

// THE WINDOW (GUI). It only draws and reads the mouse and keyboard.
// All the real work is done by the SearchEngine class.

enum Screen { HOME, RESULTS, DOCUMENT, ADD };

const int MAX_LINES = 400;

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
    sf::Font font;
    sf::Font boldFont;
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

    // Events
    void handleEvents();
    void typeCharacter(sf::Uint32 c);
    void pasteText();
    void scroll(int amount);

    // Actions
    void refreshTitles();
    void runSearch();
    void openDocument(int docId);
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

    // Small drawing helpers
    void drawRect(sf::FloatRect r, sf::Color fill, sf::Color border);
    void drawText(const string& text, float x, float y, int size, sf::Color color, bool bold = false);
    bool button(sf::FloatRect r, const string& label, sf::Color color);     // true if clicked
    void textBox(sf::FloatRect r, TextBox& box, bool multiLine = false);
    bool isHover(sf::FloatRect r);
    bool isClicked(sf::FloatRect r);

    // Text measuring
    float textWidth(const string& text, int size, bool bold = false);
    string fitText(const string& text, int size, float width, bool bold = false);
    int wrapText(const string& text, int size, float width, string result[], int maxLines);

public:
    App();
    bool start(const string& path);     // loads the fonts and the documents
    void run();
};
