#include "App.h"
#include <iostream>

// ---------- Sizes and colours ----------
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

const int ROWS_TITLES = 13;
const int ROWS_RESULTS = 6;
const int ROWS_LINES = 17;

const sf::Color BACKGROUND(241, 244, 249);
const sf::Color NAVY(24, 36, 61);
const sf::Color BLUE(37, 99, 235);
const sf::Color GREEN(22, 140, 90);
const sf::Color RED(200, 50, 50);
const sf::Color GREY(100, 112, 133);
const sf::Color DARK(28, 35, 50);
const sf::Color BORDER(212, 219, 231);
const sf::Color LIGHT_BLUE(229, 238, 255);
const sf::Color WHITE(255, 255, 255);

App::App()
    : searchBox("Search inside documents, e.g. neural network", 80),
      filterBox("Type a title...", 40),
      titleBox("Title", 60),
      topicBox("Topic, e.g. AI", 30),
      contentBox("Type or paste (Ctrl+V) the text here", 3000) {
    screen = HOME;
    previousScreen = HOME;
    running = true;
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
    window.create(sf::VideoMode(WIDTH, HEIGHT), "AI-Powered Document Search and Recommendation System",
                  sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(60);

    // Draw only when something happened, so the program does not work for nothing.
    // Two frames are drawn because a click can change the screen while drawing.
    int framesToDraw = 2;
    while (running) {
        clicked = false;
        if (handleEvents())
            framesToDraw = 2;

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
        else if (event.type == sf::Event::MouseMoved)
            mouse = sf::Vector2f((float)event.mouseMove.x, (float)event.mouseMove.y);
        else if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
            mouse = sf::Vector2f((float)event.mouseButton.x, (float)event.mouseButton.y);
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
            openDocument(titles[0]);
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
    if (screen != DOCUMENT)
        previousScreen = (screen == RESULTS) ? RESULTS : HOME;

    openId = docId;
    screen = DOCUMENT;
    confirmDelete = false;
    lineScroll = 0;
    lineCount = wrapText(engine.getDocument(docId).content, 17, MAIN_W - RIGHT_W - 62, lines, MAX_LINES);
    similarCount = engine.recommend(docId, similar, 5);
    status = "Opened \"" + engine.getDocument(docId).title + "\".";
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
    screen = previousScreen;
}

void App::reload() {
    if (engine.loadFromFile(dataPath, status)) {
        screen = HOME;
        openId = -1;
        resultCount = 0;
        filterBox.text = "";
        refreshTitles();
    }
}

// ---------- Text measuring ----------

float App::textWidth(const string& text, int size, bool bold) {
    sf::Font& f = bold ? boldFont : font;
    float width = 0;
    for (int i = 0; i < (int)text.length(); i++)
        width += f.getGlyph((unsigned char)text[i], size, false).advance;
    return width;
}

// Cuts the text and adds "..." if it is wider than the space.
// It goes forward and stops when the space is full, so a long text is not slow.
string App::fitText(const string& text, int size, float width, bool bold) {
    sf::Font& f = bold ? boldFont : font;
    float dots = textWidth("...", size, bold);
    float used = 0;
    int fits = 0;       // how many letters fit together with the dots

    for (int i = 0; i < (int)text.length(); i++) {
        used += f.getGlyph((unsigned char)text[i], size, false).advance;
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
            wordWidth += font.getGlyph((unsigned char)text[i], size, false).advance;
            word += text[i++];
        }
        while (i < length && text[i] == ' ') {
            wordWidth += font.getGlyph(' ', size, false).advance;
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

void App::drawText(const string& text, float x, float y, int size, sf::Color color, bool bold) {
    sf::Text t(text, bold ? boldFont : font, size);
    t.setPosition((float)(int)x, (float)(int)y);    // whole pixels keep the text sharp
    t.setFillColor(color);
    window.draw(t);
}

bool App::button(sf::FloatRect r, const string& label, sf::Color color) {
    sf::Color fill = color;
    if (isHover(r))
        fill = sf::Color((sf::Uint8)(color.r * 0.8), (sf::Uint8)(color.g * 0.8), (sf::Uint8)(color.b * 0.8));
    drawRect(r, fill, fill);
    float x = r.left + (r.width - textWidth(label, 15, true)) / 2;
    drawText(label, x, r.top + r.height / 2 - 11, 15, WHITE, true);
    return isClicked(r);
}

void App::textBox(sf::FloatRect r, TextBox& box, bool multiLine) {
    if (isClicked(r))
        activeBox = &box;

    bool active = (activeBox == &box);
    drawRect(r, WHITE, active ? BLUE : BORDER);

    if (box.text.empty() && !active) {
        drawText(box.placeholder, r.left + 12, r.top + 9, 16, sf::Color(150, 160, 178));
        return;
    }

    string cursor = active ? "|" : "";
    if (!multiLine) {
        // Show the end of the text if it is too long for the box
        string visible = box.text;
        while (textWidth(visible, 16) > r.width - 30)
            visible.erase(0, 1);
        drawText(visible + cursor, r.left + 12, r.top + 9, 16, DARK);
        return;
    }

    static string wrapped[MAX_LINES];
    int count = wrapText(box.text + cursor, 16, r.width - 30, wrapped, MAX_LINES);
    int visibleLines = (int)((r.height - 16) / 22);
    int first = count > visibleLines ? count - visibleLines : 0;
    for (int i = first; i < count; i++)
        drawText(wrapped[i], r.left + 12, r.top + 9 + (i - first) * 22, 16, DARK);
}

// ---------- Drawing the window ----------

void App::draw() {
    window.clear(BACKGROUND);

    // The screen can change while drawing (a button was clicked),
    // so it is decided once, after the header and the list.
    drawHeader();
    drawTitleList();
    switch (screen) {
    case HOME:      drawHome();      break;
    case RESULTS:   drawResults();   break;
    case DOCUMENT:  drawDocument();  break;
    case ADD:       drawAddForm();   break;
    }
    drawStatus();
    window.display();
}

void App::drawHeader() {
    drawRect(sf::FloatRect(0, 0, (float)WIDTH, HEADER_H), NAVY, NAVY);
    drawText("DocSearch AI", 20, 13, 23, WHITE, true);
    drawText("Search and recommendation system", 20, 43, 13, sf::Color(170, 185, 215));
    if (isClicked(sf::FloatRect(0, 0, 280, HEADER_H)))
        screen = HOME;

    textBox(sf::FloatRect(MAIN_X, 18, 480, 40), searchBox);
    if (button(sf::FloatRect(MAIN_X + 490, 18, 90, 40), "Search", BLUE))
        runSearch();
    if (button(sf::FloatRect(WIDTH - 264, 18, 154, 40), "+ Add document", GREEN)) {
        screen = ADD;
        activeBox = &titleBox;
        status = "Fill in the form and click Save.";
    }
    if (button(sf::FloatRect(WIDTH - 100, 18, 86, 40), "Reload", GREY))
        reload();
}

void App::drawTitleList() {
    drawRect(sf::FloatRect(14, PANEL_Y, LEFT_W, PANEL_H), WHITE, BORDER);
    drawText("All documents (A-Z)", 28, PANEL_Y + 12, 17, DARK, true);
    textBox(sf::FloatRect(28, PANEL_Y + 44, LEFT_W - 28, 38), filterBox);

    float y = PANEL_Y + 94;
    if (titleCount == 0)
        drawText("No title starts with this.", 28, y + 6, 15, GREY);

    for (int i = titleScroll; i < titleCount && i < titleScroll + ROWS_TITLES; i++) {
        sf::FloatRect row(20, y, LEFT_W - 12, 32);
        bool isOpen = (screen == DOCUMENT && titles[i] == openId);
        if (isOpen || isHover(row))
            drawRect(row, LIGHT_BLUE, LIGHT_BLUE);
        drawText(fitText(engine.getDocument(titles[i]).title, 15, LEFT_W - 34), 28, y + 6, 15, isOpen ? BLUE : DARK);
        if (isClicked(row)) {
            openDocument(titles[i]);
            return;
        }
        y += 33;
    }
    if (titleCount > ROWS_TITLES)
        drawText("Scroll for more  (" + to_string(titleCount) + " in total)", 28, PANEL_Y + PANEL_H - 25, 13, GREY);
}

void App::drawHome() {
    drawRect(sf::FloatRect(MAIN_X, PANEL_Y, MAIN_W, PANEL_H), WHITE, BORDER);
    float x = MAIN_X + 28;
    drawText("Welcome", x, PANEL_Y + 20, 28, DARK, true);
    drawText("Search by words, open a document, and similar documents will be recommended.", x, PANEL_Y + 62, 16, GREY);
    drawText("Data structures working now", x, PANEL_Y + 106, 19, DARK, true);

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

    float y = PANEL_Y + 142;
    for (int i = 0; i < 5; i++) {
        sf::FloatRect card(x, y, MAIN_W - 56, 68);
        drawRect(card, sf::Color(248, 250, 253), BORDER);
        drawRect(sf::FloatRect(x, y, 5, 68), BLUE, BLUE);
        drawText(names[i], x + 22, y + 10, 17, DARK, true);
        drawText(jobs[i], x + 22, y + 36, 15, GREY);
        drawText(numbers[i], x + MAIN_W - 76 - textWidth(numbers[i], 15, true), y + 23, 15, BLUE, true);
        y += 78;
    }
}

void App::drawResults() {
    drawRect(sf::FloatRect(MAIN_X, PANEL_Y, MAIN_W, PANEL_H), WHITE, BORDER);
    float x = MAIN_X + 20;
    drawText(fitText("Results for \"" + lastQuery + "\"", 20, MAIN_W - 250, true), x, PANEL_Y + 14, 20, DARK, true);
    string info = to_string(resultCount) + " found, best match first";
    drawText(info, MAIN_X + MAIN_W - 20 - textWidth(info, 14), PANEL_Y + 20, 14, GREY);

    if (resultCount == 0) {
        drawText("Nothing found. Try other words, for example: planet, heart, algorithm.", x, PANEL_Y + 64, 16, GREY);
        return;
    }

    float y = PANEL_Y + 54;
    for (int i = resultScroll; i < resultCount && i < resultScroll + ROWS_RESULTS; i++) {
        const Document& doc = engine.getDocument(results[i].docId);
        sf::FloatRect card(x, y, MAIN_W - 40, 74);
        drawRect(card, isHover(card) ? LIGHT_BLUE : sf::Color(248, 250, 253), BORDER);

        drawText(to_string(i + 1) + ".  " + doc.title, x + 14, y + 8, 17, BLUE, true);
        string score = "Score " + to_string(results[i].score);
        drawText(score, x + MAIN_W - 56 - textWidth(score, 15, true), y + 10, 15, GREEN, true);
        drawText(fitText(doc.topic + "  -  " + doc.content, 14, MAIN_W - 76), x + 14, y + 42, 14, GREY);

        if (isClicked(card)) {
            openDocument(results[i].docId);
            return;
        }
        y += 81;
    }
    if (resultCount > ROWS_RESULTS)
        drawText("Scroll for more results", x, PANEL_Y + PANEL_H - 24, 13, GREY);
}

void App::drawDocument() {
    const Document& doc = engine.getDocument(openId);
    float mainW = MAIN_W - RIGHT_W - 14;
    float x = MAIN_X + 24;

    // The document
    drawRect(sf::FloatRect(MAIN_X, PANEL_Y, mainW, PANEL_H), WHITE, BORDER);
    drawText(fitText(doc.title, 23, mainW - 48, true), x, PANEL_Y + 16, 23, DARK, true);
    drawText("Topic: " + doc.topic, x, PANEL_Y + 50, 15, BLUE);

    float y = PANEL_Y + 84;
    for (int i = lineScroll; i < lineCount && i < lineScroll + ROWS_LINES; i++) {
        drawText(lines[i], x, y, 17, DARK);
        y += 24;
    }
    if (lineCount > ROWS_LINES)
        drawText("Scroll to read more", x + mainW - 180, PANEL_Y + PANEL_H - 40, 13, GREY);

    // "You may also like"
    float rightX = MAIN_X + mainW + 14;
    drawRect(sf::FloatRect(rightX, PANEL_Y, RIGHT_W, PANEL_H), WHITE, BORDER);
    drawText("You may also like", rightX + 16, PANEL_Y + 14, 18, DARK, true);
    if (similarCount == 0)
        drawText("No similar documents yet.", rightX + 16, PANEL_Y + 52, 15, GREY);

    y = PANEL_Y + 50;
    for (int i = 0; i < similarCount; i++) {
        sf::FloatRect card(rightX + 12, y, RIGHT_W - 24, 66);
        drawRect(card, isHover(card) ? LIGHT_BLUE : sf::Color(248, 250, 253), BORDER);
        string reason = "Similar to a related document";
        if (similar[i].level == 1)
            reason = to_string(similar[i].score) + " keywords in common";
        drawText(fitText(engine.getDocument(similar[i].docId).title, 15, RIGHT_W - 48, true), rightX + 24, y + 11, 15, BLUE, true);
        drawText(reason, rightX + 24, y + 36, 13, GREY);
        if (isClicked(card)) {
            openDocument(similar[i].docId);
            return;
        }
        y += 74;
    }

    // Buttons last, because they can close the document
    float buttonY = PANEL_Y + PANEL_H - 52;
    if (button(sf::FloatRect(x, buttonY, 90, 36), "Back", GREY)) {
        screen = previousScreen;
        status = "";
        return;
    }
    if (button(sf::FloatRect(x + 100, buttonY, 120, 36), confirmDelete ? "Yes, delete" : "Delete", RED)) {
        deleteOpenDocument();
        return;
    }
    if (confirmDelete && button(sf::FloatRect(x + 230, buttonY, 90, 36), "Cancel", GREY)) {
        confirmDelete = false;
        status = "Nothing was deleted.";
    }
}

void App::drawAddForm() {
    drawRect(sf::FloatRect(MAIN_X, PANEL_Y, MAIN_W, PANEL_H), WHITE, BORDER);
    float x = MAIN_X + 28;
    float w = MAIN_W - 56;
    drawText("Add a new document", x, PANEL_Y + 16, 23, DARK, true);

    drawText("Title", x, PANEL_Y + 58, 14, GREY);
    textBox(sf::FloatRect(x, PANEL_Y + 80, w * 0.65f, 40), titleBox);
    drawText("Topic", x + w * 0.65f + 14, PANEL_Y + 58, 14, GREY);
    textBox(sf::FloatRect(x + w * 0.65f + 14, PANEL_Y + 80, w * 0.35f - 14, 40), topicBox);

    drawText("Content", x, PANEL_Y + 132, 14, GREY);
    textBox(sf::FloatRect(x, PANEL_Y + 154, w, PANEL_H - 226), contentBox, true);

    string used = to_string(contentBox.text.length()) + " / " + to_string(contentBox.maxLength) + " characters";
    drawText(used, x + w - textWidth(used, 13), PANEL_Y + 134, 13, GREY);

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
    drawRect(sf::FloatRect(0, y, (float)WIDTH, STATUS_H), sf::Color(226, 232, 242), sf::Color(226, 232, 242));
    drawText(fitText(status, 14, WIDTH - 40), 16, y + 5, 14, DARK);
}
