#include "App.h"
#include <cmath>
#include <iostream>
#include "../modules/TextUtils.h"

const int ROWS_TITLES = 13;
const int ROWS_RESULTS = 5;
const int ROWS_LINES = 16;

App::App()
    : searchBox("Search, e.g. neural network", 80),
      filterBox("Type a title...", 40),
      titleBox("Title", 60),
      topicBox("Topic, e.g. AI", 30),
      contentBox("Type or paste (Ctrl+V) the text here", 3000) {
    screen = HOME;
    previousScreen = HOME;
    running = true;
    scale = 1;
    clicked = false;
    activeBox = &searchBox;
    titleCount = 0;
    titleScroll = 0;
    resultCount = 0;
    resultScroll = 0;
    openId = -1;
    lineCount = 0;
    lineScroll = 0;
    similarCount = 0;
    confirmDelete = false;
    markedCount = 0;

    tab = TAB_GRAPH;
    selectedId = -1;
    stepCount = 0;
    step = 0;
    shownWordCount = 0;
    takenCount = 0;
    selectedSlot = 0;
    hashTime = 0;
    readTime = 0;
    wordsRead = 0;
    wordsFound = 0;
}

bool App::start(const string& path) {
    bool fontsLoaded = font.loadFromFile("C:/Windows/Fonts/segoeui.ttf")
                       && boldFont.loadFromFile("C:/Windows/Fonts/segoeuib.ttf");
    if (!fontsLoaded) {
        fontsLoaded = font.loadFromFile("C:/Windows/Fonts/arial.ttf")
                      && boldFont.loadFromFile("C:/Windows/Fonts/arialbd.ttf");
    }
    if (!fontsLoaded) {
        cout << "Could not load a font from C:/Windows/Fonts" << endl;
        return false;
    }

    dataPath = path;
    bool loaded = engine.loadFromFile(dataPath, status);
    cout << status << endl;
    refreshTitles();
    return loaded;
}

void App::run() {
    window.create(sf::VideoMode(WIDTH, HEIGHT), "AI-Powered Intelligent Search and Recommendation System",
                  sf::Style::Titlebar | sf::Style::Resize | sf::Style::Close,
                  sf::ContextSettings(0, 0, 4));        // 4 = smooth edges for circles and lines
    window.setFramerateLimit(60);

    // Draw only when something happened, so the program does not work for nothing.
    // After a click two frames are drawn, because a click can change the screen while drawing.
    int framesToDraw = 2;
    while (running) {
        clicked = false;
        if (handleEvents() && framesToDraw == 0)
            framesToDraw = 1;
        if (clicked)
            framesToDraw = 2;
        if (nextStep() && framesToDraw == 0)
            framesToDraw = 1;

        if (framesToDraw > 0) {
            draw();
            framesToDraw--;
        }
        else
            sf::sleep(sf::milliseconds(5));
    }
    window.close();
}

// ---------- Events ----------

// Returns true if there was any event
bool App::handleEvents() {
    bool anyEvent = false;
    sf::Event event;
    while (!clicked && window.pollEvent(event)) {       // one click per frame
        anyEvent = true;
        if (event.type == sf::Event::Closed)
            running = false;
        else if (event.type == sf::Event::Resized)
            resize((float)event.size.width, (float)event.size.height);
        else if (event.type == sf::Event::MouseMoved)
            mouse = window.mapPixelToCoords(sf::Vector2i(event.mouseMove.x, event.mouseMove.y));
        else if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
            mouse = window.mapPixelToCoords(sf::Vector2i(event.mouseButton.x, event.mouseButton.y));
            clicked = true;
            activeBox = NULL;       // a text box under the mouse will activate itself
        }
        else if (event.type == sf::Event::MouseWheelScrolled)
            scroll(event.mouseWheelScroll.delta > 0 ? -1 : 1);
        else if (event.type == sf::Event::TextEntered)
            typeCharacter(event.text.unicode);
        else if (event.type == sf::Event::KeyPressed && event.key.control && event.key.code == sf::Keyboard::V)
            pasteText();
    }
    return anyEvent;
}

// The layout is always 1180 x 680. In a bigger window everything is drawn bigger,
// and if the window has another shape, the layout stays in the middle.
void App::resize(float newWidth, float newHeight) {
    if (newWidth < 1 || newHeight < 1)
        return;
    scale = newWidth / WIDTH;
    if (newHeight / HEIGHT < scale)
        scale = newHeight / HEIGHT;

    sf::Vector2f visible(newWidth / scale, newHeight / scale);
    viewCorner = sf::Vector2f((WIDTH - visible.x) / 2, (HEIGHT - visible.y) / 2);
    window.setView(sf::View(sf::FloatRect(viewCorner, visible)));
    wrapDocument();         // letters have a slightly different width in another size
}

void App::typeCharacter(sf::Uint32 c) {
    if (activeBox == NULL)
        return;

    if (c == 8) {                                   // Backspace
        if (!activeBox->text.empty())
            activeBox->text.erase(activeBox->text.length() - 1);
    }
    else if (c == 13) {                             // Enter
        if (activeBox == &searchBox)
            runSearch();
        else if (activeBox == &filterBox && titleCount > 0)
            chooseTitle(titles[0]);
    }
    else if (c == 9 && screen == ADD) {             // Tab: next box in the form
        if (activeBox == &titleBox)
            activeBox = &topicBox;
        else if (activeBox == &topicBox)
            activeBox = &contentBox;
        else
            activeBox = &titleBox;
    }
    else if (c >= 32 && c < 127) {                  // normal characters
        if ((int)activeBox->text.length() < activeBox->maxLength)
            activeBox->text += (char)c;
    }

    if (activeBox == &filterBox)
        refreshTitles();
}

void App::pasteText() {
    if (activeBox == NULL)
        return;

    sf::String clipboard = sf::Clipboard::getString();
    bool cut = false;
    for (int i = 0; i < (int)clipboard.getSize(); i++) {
        sf::Uint32 c = clipboard[i];
        if (c == '\n' || c == '\t' || c == 0xA0)
            c = ' ';
        else if (c == 0x2018 || c == 0x2019)        // curly quotes from Word and websites
            c = '\'';
        else if (c == 0x201C || c == 0x201D)
            c = '"';
        else if (c == 0x2013 || c == 0x2014)        // long dashes
            c = '-';

        if (c < 32 || c >= 127)
            continue;
        if ((int)activeBox->text.length() >= activeBox->maxLength) {
            cut = true;
            break;
        }
        activeBox->text += (char)c;
    }
    if (cut)
        status = "The pasted text was too long, so the end was cut.";
    if (activeBox == &filterBox)
        refreshTitles();
}

static int limitScroll(int value, int total, int visible) {
    if (value > total - visible)
        value = total - visible;
    if (value < 0)
        value = 0;
    return value;
}

void App::scroll(int amount) {
    if (mouse.x < LEFT_W + 14)
        titleScroll = limitScroll(titleScroll + amount, titleCount, ROWS_TITLES);
    else if (screen == RESULTS)
        resultScroll = limitScroll(resultScroll + amount, resultCount, ROWS_RESULTS);
    else if (screen == DOCUMENT)
        lineScroll = limitScroll(lineScroll + amount, lineCount, ROWS_LINES);
}

// ---------- Actions ----------

void App::refreshTitles() {
    titleCount = engine.getTitles(filterBox.text, titles, MAX_DOCUMENTS);
    titleScroll = 0;
}

// A title was chosen in the left list
void App::chooseTitle(int docId) {
    if (screen == STRUCTURES && (tab == TAB_GRAPH || tab == TAB_TREE))
        selectDocument(docId);          // show it in the drawing
    else
        openDocument(docId);
}

void App::runSearch() {
    lastQuery = searchBox.text;
    resultCount = engine.search(lastQuery, results, MAX_DOCUMENTS);
    resultScroll = 0;
    screen = RESULTS;
    status = "Found " + to_string(resultCount) + " documents for \"" + lastQuery + "\".";
}

void App::openDocument(int docId) {
    if (!engine.exists(docId))
        return;
    if (screen == RESULTS || screen == STRUCTURES)
        previousScreen = screen;
    else if (screen != DOCUMENT)
        previousScreen = HOME;

    // Highlight the search words only if the document was found by a search
    markedCount = 0;
    if (previousScreen == RESULTS)
        markedCount = engine.getQueryWords(lastQuery, markedWords, MAX_QUERY_WORDS);

    openId = docId;
    selectedId = docId;
    screen = DOCUMENT;
    confirmDelete = false;
    lineScroll = 0;
    wrapDocument();
    similarCount = engine.recommend(docId, similar, 5);
    status = "Opened \"" + engine.getDocument(docId).title + "\".";
}

// Cuts the open document into lines
void App::wrapDocument() {
    if (!engine.exists(openId))
        return;
    lineCount = wrapText(engine.getDocument(openId).content, 17, MAIN_W - RIGHT_W - 62, lines, MAX_LINES);
    lineScroll = limitScroll(lineScroll, lineCount, ROWS_LINES);
}

void App::goBack() {
    status = "";
    if (previousScreen == STRUCTURES)
        openTab(tab);
    else
        screen = previousScreen;
}

void App::saveNewDocument() {
    if (!engine.addDocument(titleBox.text, topicBox.text, contentBox.text, status))
        return;

    string title = titleBox.text;
    titleBox.text = "";
    topicBox.text = "";
    contentBox.text = "";
    filterBox.text = "";
    refreshTitles();

    // Show the new document straight away, with its recommendations
    string message = status;
    int found[1];
    if (engine.getTitles(title, found, 1) == 1)
        openDocument(found[0]);
    status = message;
}

void App::deleteOpenDocument() {
    if (!confirmDelete) {
        confirmDelete = true;
        status = "Click \"Yes, delete\" to delete this document permanently.";
        return;
    }
    engine.deleteDocument(openId, status);
    openId = -1;
    confirmDelete = false;
    refreshTitles();
    if (previousScreen == RESULTS) {        // the old results may contain the deleted document
        resultCount = engine.search(lastQuery, results, MAX_DOCUMENTS);
        resultScroll = 0;
    }
    string message = status;
    goBack();
    status = message;
}

void App::reload() {
    if (engine.loadFromFile(dataPath, status)) {
        screen = HOME;
        openId = -1;
        selectedId = -1;
        resultCount = 0;
        filterBox.text = "";
        refreshTitles();
    }
}

// ---------- Text measuring ----------

// Letters are measured in the size in which they are really drawn
float App::letterWidth(char letter, int size, bool bold) {
    int realSize = (int)(size * scale + 0.5f);
    if (realSize < 1)
        realSize = 1;
    sf::Font& f = bold ? boldFont : font;
    return f.getGlyph((unsigned char)letter, realSize, false).advance * size / realSize;
}

float App::textWidth(const string& text, int size, bool bold) {
    float width = 0;
    for (int i = 0; i < (int)text.length(); i++)
        width += letterWidth(text[i], size, bold);
    return width;
}

// Cuts the text and adds "..." if it is wider than the space.
// It goes forward and stops when the space is full, so a long text is not slow.
string App::fitText(const string& text, int size, float width, bool bold) {
    float dots = textWidth("...", size, bold);
    float used = 0;
    int fits = 0;       // how many letters fit together with the dots

    for (int i = 0; i < (int)text.length(); i++) {
        used += letterWidth(text[i], size, bold);
        if (used > width)
            return text.substr(0, fits) + "...";
        if (used + dots <= width)
            fits = i + 1;
    }
    return text;        // everything fits
}

// Splits a long text into lines. Returns the number of lines.
int App::wrapText(const string& text, int size, float width, string result[], int maxLines) {
    int count = 0;
    string line;
    float lineWidth = 0;
    int i = 0;
    int length = (int)text.length();

    while (i < length && count < maxLines) {
        string word;                            // next word, including the space after it
        float wordWidth = 0;
        while (i < length && text[i] != ' ' && wordWidth < width - 20) {
            wordWidth += letterWidth(text[i], size);
            word += text[i++];
        }
        while (i < length && text[i] == ' ') {
            wordWidth += letterWidth(' ', size);
            word += text[i++];
        }

        if (!line.empty() && lineWidth + wordWidth > width) {
            result[count++] = line;
            line = "";
            lineWidth = 0;
        }
        line += word;
        lineWidth += wordWidth;
    }
    if (!line.empty() && count < maxLines)
        result[count++] = line;
    return count;
}

// ---------- Drawing helpers ----------

bool App::isHover(sf::FloatRect r) {
    return r.contains(mouse);
}

bool App::isClicked(sf::FloatRect r) {
    if (!clicked || !r.contains(mouse))
        return false;
    clicked = false;        // one click does only one thing
    return true;
}

void App::drawRect(sf::FloatRect r, sf::Color fill, sf::Color border) {
    sf::RectangleShape shape(sf::Vector2f(r.width, r.height));
    shape.setPosition(r.left, r.top);
    shape.setFillColor(fill);
    shape.setOutlineColor(border);
    shape.setOutlineThickness(-1);
    window.draw(shape);
}

// A rectangle with round corners: every corner is a quarter circle made of 6 points
void App::drawCard(sf::FloatRect r, sf::Color fill, sf::Color border, float radius) {
    if (radius > r.height / 2)
        radius = r.height / 2;
    if (radius > r.width / 2)
        radius = r.width / 2;

    float centerX[4] = { r.left + r.width - radius, r.left + radius, r.left + radius, r.left + r.width - radius };
    float centerY[4] = { r.top + r.height - radius, r.top + r.height - radius, r.top + radius, r.top + radius };

    sf::ConvexShape shape(24);
    for (int corner = 0; corner < 4; corner++) {
        for (int i = 0; i < 6; i++) {
            float angle = (corner * 90 + i * 18) * 3.14159f / 180;
            shape.setPoint(corner * 6 + i, sf::Vector2f(centerX[corner] + radius * cos(angle),
                                                        centerY[corner] + radius * sin(angle)));
        }
    }
    shape.setFillColor(fill);
    shape.setOutlineColor(border);
    shape.setOutlineThickness(fill == border ? 0.f : -1.f);
    window.draw(shape);
}

void App::drawCircle(float x, float y, float radius, sf::Color fill, sf::Color border) {
    sf::CircleShape circle(radius);
    circle.setOrigin(radius, radius);
    circle.setPosition(x, y);
    circle.setFillColor(fill);
    circle.setOutlineColor(border);
    circle.setOutlineThickness(2);
    window.draw(circle);
}

// A line is a thin rectangle that is turned in the right direction
void App::drawLine(sf::Vector2f a, sf::Vector2f b, float thickness, sf::Color color) {
    float dx = b.x - a.x;
    float dy = b.y - a.y;
    sf::RectangleShape line(sf::Vector2f(sqrt(dx * dx + dy * dy), thickness));
    line.setOrigin(0, thickness / 2);
    line.setPosition(a);
    line.setRotation(atan2(dy, dx) * 180 / 3.14159f);
    line.setFillColor(color);
    window.draw(line);
}

void App::drawArrow(float x1, float x2, float y, sf::Color color) {
    drawLine(sf::Vector2f(x1, y), sf::Vector2f(x2 - 5, y), 2, color);
    sf::ConvexShape head(3);
    head.setPoint(0, sf::Vector2f(x2, y));
    head.setPoint(1, sf::Vector2f(x2 - 7, y - 5));
    head.setPoint(2, sf::Vector2f(x2 - 7, y + 5));
    head.setFillColor(color);
    window.draw(head);
}

void App::drawText(const string& text, float x, float y, int size, sf::Color color, bool bold) {
    // In a bigger window real bigger letters are used, because stretched letters look blurry
    int realSize = (int)(size * scale + 0.5f);
    if (realSize < 1)
        realSize = 1;
    sf::Text t(text, bold ? boldFont : font, realSize);
    t.setScale((float)size / realSize, (float)size / realSize);

    // Whole pixels keep the text sharp
    float pixelX = floor((x - viewCorner.x) * scale + 0.01f);
    float pixelY = floor((y - viewCorner.y) * scale + 0.01f);
    t.setPosition(viewCorner.x + pixelX / scale, viewCorner.y + pixelY / scale);
    t.setFillColor(color);
    window.draw(t);
}

void App::drawCentered(const string& text, float centerX, float y, int size, sf::Color color, bool bold) {
    drawText(text, centerX - textWidth(text, size, bold) / 2, y, size, color, bold);
}

// Draws one line of a document with the search words highlighted
void App::drawMarkedLine(const string& line, float x, float y, int size) {
    string word;
    int pos = 0;
    while (markedCount > 0 && nextRawWord(line, pos, word)) {
        int start = pos - (int)word.length();
        string original = line.substr(start, word.length());
        removePlural(word);
        for (int i = 0; i < markedCount; i++) {
            if (markedWords[i] == word) {
                float left = x + textWidth(line.substr(0, start), size);
                drawCard(sf::FloatRect(left - 2, y, textWidth(original, size) + 4, size + 7.f), theme.highlight, theme.highlight, 4);
                break;
            }
        }
    }
    drawText(line, x, y, size, theme.text);
}

// Small box beside the mouse
void App::drawTooltip(const string& text) {
    float w = textWidth(text, 14) + 20;
    float x = mouse.x + 14;
    if (x + w > WIDTH - 10)
        x = WIDTH - 10 - w;
    drawCard(sf::FloatRect(x, mouse.y - 34, w, 28), NAVY, theme.border, 6);
    drawText(text, x + 10, mouse.y - 30, 14, WHITE);
}

bool App::button(sf::FloatRect r, const string& label, sf::Color color) {
    sf::Color fill = color;
    if (isHover(r))
        fill = sf::Color((sf::Uint8)(color.r * 0.8), (sf::Uint8)(color.g * 0.8), (sf::Uint8)(color.b * 0.8));
    drawCard(r, fill, fill, 8);
    drawCentered(label, r.left + r.width / 2, r.top + r.height / 2 - 11, 15, WHITE, true);
    return isClicked(r);
}

void App::textBox(sf::FloatRect r, TextBox& box, bool multiLine) {
    if (isClicked(r))
        activeBox = &box;

    bool active = (activeBox == &box);
    drawCard(r, theme.input, active ? theme.link : theme.border, 8);

    if (box.text.empty() && !active) {
        drawText(box.placeholder, r.left + 12, multiLine ? r.top + 9 : r.top + r.height / 2 - 11, 16, theme.muted);
        return;
    }

    string cursor = active ? "|" : "";
    if (!multiLine) {
        // Show the end of the text if it is too long for the box
        string visible = box.text;
        while (textWidth(visible, 16) > r.width - 30)
            visible.erase(0, 1);
        drawText(visible + cursor, r.left + 12, r.top + r.height / 2 - 11, 16, theme.text);
        return;
    }

    static string wrapped[MAX_LINES];
    int count = wrapText(box.text + cursor, 16, r.width - 30, wrapped, MAX_LINES);
    int visibleLines = (int)((r.height - 16) / 22);
    int first = count > visibleLines ? count - visibleLines : 0;
    for (int i = first; i < count; i++)
        drawText(wrapped[i], r.left + 12, r.top + 9 + (i - first) * 22, 16, theme.text);
}

// ---------- Drawing the window ----------

void App::draw() {
    window.clear(theme.background);

    // The screen can change while drawing (a button was clicked),
    // so it is decided once, after the header and the list.
    drawHeader();
    drawTitleList();
    switch (screen) {
    case HOME:        drawHome();        break;
    case RESULTS:     drawResults();     break;
    case DOCUMENT:    drawDocument();    break;
    case ADD:         drawAddForm();     break;
    case STRUCTURES:  drawStructures();  break;
    }
    drawStatus();
    window.display();
}

void App::drawHeader() {
    // Goes up to the edge of the window, also when the window is wider than the layout
    drawRect(sf::FloatRect(viewCorner.x, viewCorner.y, WIDTH - 2 * viewCorner.x, HEADER_H - viewCorner.y), theme.header, theme.header);
    drawText("DocSearch AI", 20, 13, 23, WHITE, true);
    drawText("Search and recommendation system", 20, 43, 13, sf::Color(170, 185, 215));
    if (isClicked(sf::FloatRect(0, 0, 280, HEADER_H)))
        screen = HOME;

    textBox(sf::FloatRect(MAIN_X, 18, 372, 40), searchBox);
    if (button(sf::FloatRect(MAIN_X + 380, 18, 78, 40), "Search", BLUE))
        runSearch();
    if (button(sf::FloatRect(MAIN_X + 466, 18, 130, 40), "How it works", sf::Color(106, 76, 226)))
        openTab(tab);
    if (button(sf::FloatRect(MAIN_X + 604, 18, 76, 40), "+ Add", GREEN)) {
        screen = ADD;
        activeBox = &titleBox;
        status = "Fill in the form and click Save.";
    }
    if (button(sf::FloatRect(MAIN_X + 688, 18, 80, 40), "Reload", GREY))
        reload();
    if (button(sf::FloatRect(MAIN_X + 776, 18, 72, 40), theme.dark ? "Light" : "Dark", GREY))
        theme.setDark(!theme.dark);
}

void App::drawTitleList() {
    drawCard(sf::FloatRect(14, PANEL_Y, LEFT_W, PANEL_H), theme.panel, theme.border);
    drawText("All documents (A-Z)", 28, PANEL_Y + 12, 17, theme.text, true);
    textBox(sf::FloatRect(28, PANEL_Y + 44, LEFT_W - 28, 38), filterBox);

    float y = PANEL_Y + 94;
    if (titleCount == 0)
        drawText("No title starts with this.", 28, y + 6, 15, theme.muted);

    bool choosing = screen == STRUCTURES && (tab == TAB_GRAPH || tab == TAB_TREE);
    for (int i = titleScroll; i < titleCount && i < titleScroll + ROWS_TITLES; i++) {
        const Document& doc = engine.getDocument(titles[i]);
        sf::FloatRect row(20, y, LEFT_W - 12, 32);
        bool isOpen = (screen == DOCUMENT && titles[i] == openId) || (choosing && titles[i] == selectedId);
        if (isOpen || isHover(row))
            drawCard(row, theme.hover, theme.hover, 7);
        drawCircle(35, y + 16, 3, theme.topicColor(doc.topic), theme.topicColor(doc.topic));
        drawText(fitText(doc.title, 15, LEFT_W - 54), 48, y + 6, 15, isOpen ? theme.link : theme.text);
        if (isClicked(row)) {
            chooseTitle(titles[i]);
            return;
        }
        y += 33;
    }
    if (titleCount > ROWS_TITLES)
        drawText("Scroll for more  (" + to_string(titleCount) + " in total)", 28, PANEL_Y + PANEL_H - 25, 13, theme.muted);
}

void App::drawHome() {
    drawCard(sf::FloatRect(MAIN_X, PANEL_Y, MAIN_W, PANEL_H), theme.panel, theme.border);
    float x = MAIN_X + 28;
    drawText("Welcome", x, PANEL_Y + 20, 28, theme.text, true);
    drawText("Search by words, open a document, and similar documents will be recommended.", x, PANEL_Y + 62, 16, theme.muted);
    drawText("Data structures working now  (click one to see it)", x, PANEL_Y + 106, 19, theme.text, true);

    string names[5] = { "Hash Table", "Linked List", "Max Heap", "Graph + BFS", "Binary Search Tree" };
    string jobs[5] = {
        "Finds a word and the documents that contain it",
        "Holds the documents of every word",
        "Gives the search results with the best score first",
        "Connects similar documents for recommendations",
        "Keeps the titles from A to Z and finds titles as you type"
    };
    string numbers[5] = {
        to_string(engine.getWordCount()) + " words, " + to_string(engine.getCollisionCount()) + " collisions",
        "1 list per word",
        to_string(resultCount) + " results in last search",
        to_string(engine.getDocumentCount()) + " vertices, " + to_string(engine.getEdgeCount()) + " edges",
        to_string(engine.getDocumentCount()) + " nodes, height " + to_string(engine.getTreeHeight())
    };
    Tab tabs[5] = { TAB_HASH, TAB_HASH, TAB_HEAP, TAB_GRAPH, TAB_TREE };

    float y = PANEL_Y + 142;
    for (int i = 0; i < 5; i++) {
        sf::FloatRect card(x, y, MAIN_W - 56, 68);
        drawCard(card, isHover(card) ? theme.hover : theme.card, theme.border);
        drawCard(sf::FloatRect(x + 9, y + 12, 5, 44), theme.link, theme.link, 2);
        drawText(names[i], x + 28, y + 10, 17, theme.text, true);
        drawText(jobs[i], x + 28, y + 36, 15, theme.muted);
        drawText(numbers[i], x + MAIN_W - 76 - textWidth(numbers[i], 15, true), y + 23, 15, theme.link, true);
        if (isClicked(card)) {
            openTab(tabs[i]);
            return;
        }
        y += 78;
    }
}

void App::drawResults() {
    drawCard(sf::FloatRect(MAIN_X, PANEL_Y, MAIN_W, PANEL_H), theme.panel, theme.border);
    float x = MAIN_X + 20;
    drawText(fitText("Results for \"" + lastQuery + "\"", 20, MAIN_W - 250, true), x, PANEL_Y + 14, 20, theme.text, true);
    string info = to_string(resultCount) + " found, best match first";
    drawText(info, MAIN_X + MAIN_W - 20 - textWidth(info, 14), PANEL_Y + 20, 14, theme.muted);

    if (resultCount == 0) {
        drawText("Nothing found. Try other words, for example: planet, heart, algorithm.", x, PANEL_Y + 64, 16, theme.muted);
        return;
    }

    float y = PANEL_Y + 52;
    for (int i = resultScroll; i < resultCount && i < resultScroll + ROWS_RESULTS; i++) {
        const Document& doc = engine.getDocument(results[i].docId);
        sf::FloatRect card(x, y, MAIN_W - 40, 88);
        drawCard(card, isHover(card) ? theme.hover : theme.card, theme.border);

        string number = to_string(i + 1) + ".";
        drawText(number, x + 14, y + 8, 17, theme.muted, true);
        drawText(fitText(doc.title, 17, 400, true), x + 44, y + 8, 17, theme.link, true);
        float topicX = x + 60 + textWidth(fitText(doc.title, 17, 400, true), 17, true);
        drawCircle(topicX + 4, y + 20, 3, theme.topicColor(doc.topic), theme.topicColor(doc.topic));
        drawText(fitText(doc.topic, 13, 150), topicX + 14, y + 11, 13, theme.muted);

        // Match bar: the best result is full, the others are compared with it
        float barX = x + MAIN_W - 40 - 134;
        string score = "Score " + to_string(results[i].score);
        drawText(score, barX + 120 - textWidth(score, 15, true), y + 8, 15, theme.good, true);
        drawCard(sf::FloatRect(barX, y + 32, 120, 7), theme.edge, theme.edge, 4);
        drawCard(sf::FloatRect(barX, y + 32, 120.f * results[i].score / results[0].score, 7), theme.good, theme.good, 4);

        drawText(fitText(doc.content, 14, MAIN_W - 246), x + 44, y + 36, 14, theme.muted);

        // Why this result?
        WordMatch matches[MAX_QUERY_WORDS];
        int matchCount = engine.explainScore(lastQuery, results[i].docId, matches, MAX_QUERY_WORDS);
        string why = "Why?  ";
        for (int m = 0; m < matchCount; m++) {
            if (m > 0)
                why += "   and   ";
            why += "\"" + matches[m].word + "\" " + to_string(matches[m].count) + (matches[m].count == 1 ? " time" : " times");
            if (matches[m].inTitle)
                why += " + " + to_string(TITLE_BONUS) + " for title";
        }
        drawText(fitText(why, 13, MAIN_W - 110), x + 44, y + 60, 13, theme.good);

        if (isClicked(card)) {
            openDocument(results[i].docId);
            return;
        }
        y += 94;
    }
    if (resultCount > ROWS_RESULTS)
        drawText("Scroll for more results", x, PANEL_Y + PANEL_H - 23, 13, theme.muted);
}

void App::drawDocument() {
    const Document& doc = engine.getDocument(openId);
    float mainW = MAIN_W - RIGHT_W - 14;
    float x = MAIN_X + 24;

    // The document
    drawCard(sf::FloatRect(MAIN_X, PANEL_Y, mainW, PANEL_H), theme.panel, theme.border);
    drawText(fitText(doc.title, 23, mainW - 48, true), x, PANEL_Y + 16, 23, theme.text, true);
    drawCircle(x + 6, PANEL_Y + 60, 4, theme.topicColor(doc.topic), theme.topicColor(doc.topic));
    drawText("Topic: " + doc.topic, x + 18, PANEL_Y + 50, 15, theme.muted);
    if (markedCount > 0) {
        string note = "Your search words are highlighted";
        drawText(note, MAIN_X + mainW - 24 - textWidth(note, 13), PANEL_Y + 52, 13, theme.muted);
    }

    float y = PANEL_Y + 84;
    for (int i = lineScroll; i < lineCount && i < lineScroll + ROWS_LINES; i++) {
        drawMarkedLine(lines[i], x, y, 17);
        y += 24;
    }
    if (lineCount > ROWS_LINES)
        drawText("Scroll to read more", MAIN_X + mainW - 140, PANEL_Y + PANEL_H - 40, 13, theme.muted);

    // "You may also like"
    float rightX = MAIN_X + mainW + 14;
    drawCard(sf::FloatRect(rightX, PANEL_Y, RIGHT_W, PANEL_H), theme.panel, theme.border);
    drawText("You may also like", rightX + 16, PANEL_Y + 14, 18, theme.text, true);
    if (similarCount == 0)
        drawText("No similar documents yet.", rightX + 16, PANEL_Y + 52, 15, theme.muted);

    y = PANEL_Y + 50;
    for (int i = 0; i < similarCount; i++) {
        const Document& other = engine.getDocument(similar[i].docId);
        sf::FloatRect card(rightX + 12, y, RIGHT_W - 24, 66);
        drawCard(card, isHover(card) ? theme.hover : theme.card, theme.border);
        string reason = "Similar to a related document";
        if (similar[i].level == 1)
            reason = to_string(similar[i].score) + " keywords in common";
        drawText(fitText(other.title, 15, RIGHT_W - 48, true), rightX + 24, y + 11, 15, theme.link, true);
        drawCircle(rightX + 29, y + 45, 3, theme.topicColor(other.topic), theme.topicColor(other.topic));
        drawText(reason, rightX + 40, y + 36, 13, theme.muted);
        if (isClicked(card)) {
            openDocument(similar[i].docId);
            return;
        }
        y += 74;
    }

    // Buttons last, because they can close the document
    float buttonY = PANEL_Y + PANEL_H - 52;
    if (button(sf::FloatRect(x, buttonY, 90, 36), "Back", GREY)) {
        goBack();
        return;
    }
    if (button(sf::FloatRect(x + 100, buttonY, 120, 36), confirmDelete ? "Yes, delete" : "Delete", RED)) {
        deleteOpenDocument();
        return;
    }
    if (confirmDelete) {
        if (button(sf::FloatRect(x + 230, buttonY, 90, 36), "Cancel", GREY)) {
            confirmDelete = false;
            status = "Nothing was deleted.";
        }
    }
    else if (button(sf::FloatRect(x + 230, buttonY, 130, 36), "Show in graph", BLUE))
        openTab(TAB_GRAPH);
}

void App::drawAddForm() {
    drawCard(sf::FloatRect(MAIN_X, PANEL_Y, MAIN_W, PANEL_H), theme.panel, theme.border);
    float x = MAIN_X + 28;
    float w = MAIN_W - 56;
    drawText("Add a new document", x, PANEL_Y + 16, 23, theme.text, true);

    drawText("Title", x, PANEL_Y + 58, 14, theme.muted);
    textBox(sf::FloatRect(x, PANEL_Y + 80, w * 0.65f, 40), titleBox);
    drawText("Topic", x + w * 0.65f + 14, PANEL_Y + 58, 14, theme.muted);
    textBox(sf::FloatRect(x + w * 0.65f + 14, PANEL_Y + 80, w * 0.35f - 14, 40), topicBox);

    drawText("Content", x, PANEL_Y + 132, 14, theme.muted);
    textBox(sf::FloatRect(x, PANEL_Y + 154, w, PANEL_H - 226), contentBox, true);

    string used = to_string(contentBox.text.length()) + " / " + to_string(contentBox.maxLength) + " characters";
    drawText(used, x + w - textWidth(used, 13), PANEL_Y + 134, 13, theme.muted);

    float buttonY = PANEL_Y + PANEL_H - 56;
    if (button(sf::FloatRect(x, buttonY, 110, 38), "Save", GREEN)) {
        saveNewDocument();
        return;
    }
    if (button(sf::FloatRect(x + 122, buttonY, 100, 38), "Cancel", GREY)) {
        screen = HOME;
        status = "Nothing was added.";
    }
}

void App::drawStatus() {
    float y = HEIGHT - STATUS_H;
    drawRect(sf::FloatRect(viewCorner.x, y, WIDTH - 2 * viewCorner.x, STATUS_H - viewCorner.y), theme.statusBar, theme.statusBar);
    drawText(fitText(status, 14, WIDTH - 40), 16, y + 5, 14, theme.text);
}
