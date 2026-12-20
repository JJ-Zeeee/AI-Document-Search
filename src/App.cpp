#include "App.h"
#include <cmath>
#include <iostream>
#include "../modules/TextUtils.h"

const int ROWS_TITLES = 13;
const int ROWS_RESULTS = 5;
const int ROWS_LINES = 16;

// Icons from the Windows icon font
const sf::Uint32 ICON_SEARCH = 0xE721;
const sf::Uint32 ICON_GO = 0xE72A;
const sf::Uint32 ICON_LIST = 0xE8FD;
const sf::Uint32 ICON_GRAPH = 0xE9D9;
const sf::Uint32 ICON_ADD = 0xE710;
const sf::Uint32 ICON_RELOAD = 0xE72C;
const sf::Uint32 ICON_SUN = 0xE706;
const sf::Uint32 ICON_MOON = 0xE708;

// Sets the starting values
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
    frameTime = 0;
    moving = true;
    fade = 1;
    homeShow = 1;
    sideShow = 0;
    tabLine = 0;
    drift = 0;
    driftSpeed = 0;
    nextHover = 0;
    libraryOpen = false;
    for (int i = 0; i < MAX_HOVERS; i++) {
        hoverKey[i] = -1;
        hoverValue[i] = 0;
    }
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

// Loads the fonts and the documents
bool App::start(const string& path) {
    bool fontsLoaded = font.loadFromFile("C:/Windows/Fonts/segoeui.ttf")
                       && boldFont.loadFromFile("C:/Windows/Fonts/bahnschrift.ttf");
    if (!fontsLoaded) {
        fontsLoaded = font.loadFromFile("C:/Windows/Fonts/arial.ttf")
                      && boldFont.loadFromFile("C:/Windows/Fonts/arialbd.ttf");
    }
    if (!fontsLoaded) {
        cout << "Could not load a font from C:/Windows/Fonts" << endl;
        return false;
    }

    iconFont.loadFromFile("C:/Windows/Fonts/segmdl2.ttf");

    // A soft round light, used for every glow
    sf::Image light;
    light.create(128, 128, sf::Color::Transparent);
    for (int y = 0; y < 128; y++) {
        for (int x = 0; x < 128; x++) {
            float distance = sqrt((x - 63.5f) * (x - 63.5f) + (y - 63.5f) * (y - 63.5f)) / 64;
            float power = distance < 1 ? (1 - distance) * (1 - distance) : 0;
            light.setPixel(x, y, sf::Color(255, 255, 255, (sf::Uint8)(255 * power)));
        }
    }
    glowTexture.loadFromImage(light);
    glowTexture.setSmooth(true);

    dataPath = path;
    bool loaded = engine.loadFromFile(dataPath, status);
    cout << status << endl;
    refreshTitles();
    return loaded;
}

// Main loop of the window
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
        if ((nextStep() || moving) && framesToDraw == 0)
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

// Reads the mouse and the keyboard
bool App::handleEvents() {
    bool anyEvent = false;
    sf::Event event;
    while (!clicked && window.pollEvent(event)) {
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
            activeBox = NULL;
        }
        else if (event.type == sf::Event::MouseWheelScrolled)
            scroll(event.mouseWheelScroll.delta > 0 ? -1 : 1);
        else if (event.type == sf::Event::TextEntered)
            typeCharacter(event.text.unicode);
        else if (event.type == sf::Event::KeyPressed && event.key.control && event.key.code == sf::Keyboard::V)
            pasteText();
    }
    if (anyEvent)
        idleClock.restart();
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
    wrapDocument();
}

// Puts the typed letter in the active text box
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
    else if (c >= 32 && c < 127) {
        if ((int)activeBox->text.length() < activeBox->maxLength)
            activeBox->text += (char)c;
    }

    if (activeBox == &filterBox)
        refreshTitles();
}

// Pastes the copied text with Ctrl + V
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

// Stops the scrolling at the start and the end
static int limitScroll(int value, int total, int visible) {
    if (value > total - visible)
        value = total - visible;
    if (value < 0)
        value = 0;
    return value;
}

// Scrolls the part that is under the mouse
void App::scroll(int amount) {
    if (mouse.x < LEFT_W + 14)
        titleScroll = limitScroll(titleScroll + amount, titleCount, ROWS_TITLES);
    else if (screen == RESULTS)
        resultScroll = limitScroll(resultScroll + amount, resultCount, ROWS_RESULTS);
    else if (screen == DOCUMENT)
        lineScroll = limitScroll(lineScroll + amount, lineCount, ROWS_LINES);
}

// Updates the list of titles on the left
void App::refreshTitles() {
    titleCount = engine.getTitles(filterBox.text, titles, MAX_DOCUMENTS);
    titleScroll = 0;
}

// Runs when a title on the left is clicked
void App::chooseTitle(int docId) {
    if (screen == STRUCTURES && (tab == TAB_GRAPH || tab == TAB_TREE))
        selectDocument(docId);
    else
        openDocument(docId);
}

// Searches and shows the results
void App::runSearch() {
    lastQuery = searchBox.text;
    resultCount = engine.search(lastQuery, results, MAX_DOCUMENTS);
    resultScroll = 0;
    showScreen(RESULTS);
    status = "Found " + to_string(resultCount) + " documents for \"" + lastQuery + "\".";
}

// Opens a document and finds similar ones
void App::openDocument(int docId) {
    if (!engine.exists(docId))
        return;
    if (screen == RESULTS || screen == STRUCTURES)
        previousScreen = screen;
    else if (screen != DOCUMENT)
        previousScreen = HOME;

    markedCount = 0;
    if (previousScreen == RESULTS)
        markedCount = engine.getQueryWords(lastQuery, markedWords, MAX_QUERY_WORDS);

    openId = docId;
    selectedId = docId;
    showScreen(DOCUMENT);
    confirmDelete = false;
    lineScroll = 0;
    wrapDocument();
    similarCount = engine.recommend(docId, similar, 5);
    status = "Opened \"" + engine.getDocument(docId).title + "\".";
}

// Divides the open document into lines
void App::wrapDocument() {
    if (!engine.exists(openId))
        return;
    lineCount = wrapText(engine.getDocument(openId).content, 17, MAIN_W - RIGHT_W - 62, lines, MAX_LINES);
    lineScroll = limitScroll(lineScroll, lineCount, ROWS_LINES);
}

// Goes back to the last screen
void App::goBack() {
    status = "";
    if (previousScreen == STRUCTURES)
        openTab(tab);
    else
        showScreen(previousScreen);
}

// Saves the document from the add form
void App::saveNewDocument() {
    if (!engine.addDocument(titleBox.text, topicBox.text, contentBox.text, status))
        return;

    string title = titleBox.text;
    titleBox.text = "";
    topicBox.text = "";
    contentBox.text = "";
    filterBox.text = "";
    refreshTitles();

    string message = status;
    int found[1];
    if (engine.getTitles(title, found, 1) == 1)
        openDocument(found[0]);
    status = message;
}

// Asks first, then deletes the open document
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
    if (previousScreen == RESULTS) {
        resultCount = engine.search(lastQuery, results, MAX_DOCUMENTS);
        resultScroll = 0;
    }
    string message = status;
    goBack();
    status = message;
}

// Reads the file again
void App::reload() {
    if (engine.loadFromFile(dataPath, status)) {
        showScreen(HOME);
        openId = -1;
        selectedId = -1;
        resultCount = 0;
        filterBox.text = "";
        refreshTitles();
    }
}

// Opens a screen and starts its animation
void App::showScreen(Screen newScreen) {
    screen = newScreen;
    screenClock.restart();
    if (newScreen != HOME)
        libraryOpen = false;
}

// Moves a value smoothly to its target, a little in every frame
void App::approach(float& value, float target, float speed) {
    value += (target - value) * (1 - exp(-speed * frameTime));
    if (abs(target - value) < 0.004f)
        value = target;
    else
        moving = true;
}

// Goes from 0 to 1 after the screen is opened: fast at first, then slower
float App::appear(float delay) {
    float t = (screenClock.getElapsedTime().asSeconds() - delay) / 0.5f;
    if (t >= 1)
        return 1;
    moving = true;
    if (t < 0)
        return 0;
    return 1 - (1 - t) * (1 - t) * (1 - t);
}

// Remembers for every button how much it is lit up by the mouse
float App::hoverGlow(sf::FloatRect r) {
    int key = (int)r.left * 1000 + (int)r.top;
    int place = -1;
    for (int i = 0; i < MAX_HOVERS; i++) {
        if (hoverKey[i] == key)
            place = i;
    }
    if (place == -1) {
        if (!isHover(r))
            return 0;
        place = nextHover;
        nextHover = (nextHover + 1) % MAX_HOVERS;
        hoverKey[place] = key;
        hoverValue[place] = 0;
    }
    approach(hoverValue[place], isHover(r) ? 1.f : 0.f, 14);
    return hoverValue[place];
}

// Puts documents with the same topic beside each other
int App::groupByTopic(int ids[], string topics[], int& topicCount) {
    int sorted[MAX_DOCUMENTS];
    int total = engine.getTitles("", sorted, MAX_DOCUMENTS);
    int count = 0;
    topicCount = 0;
    for (int i = 0; i < total; i++) {
        const string& topic = engine.getDocument(sorted[i]).topic;
        bool known = false;
        for (int t = 0; t < topicCount; t++) {
            if (topics[t] == topic)
                known = true;
        }
        if (known)
            continue;
        topics[topicCount++] = topic;
        for (int k = i; k < total; k++) {
            if (engine.getDocument(sorted[k]).topic == topic)
                ids[count++] = sorted[k];
        }
    }
    return total;
}

// Width of one letter
float App::letterWidth(char letter, int size, bool bold) {
    int realSize = (int)(size * scale + 0.5f);
    if (realSize < 1)
        realSize = 1;
    sf::Font& f = bold ? boldFont : font;
    return f.getGlyph((unsigned char)letter, realSize, false).advance * size / realSize;
}

// Width of a whole text
float App::textWidth(const string& text, int size, bool bold) {
    float width = 0;
    for (int i = 0; i < (int)text.length(); i++)
        width += letterWidth(text[i], size, bold);
    return width;
}

// Cuts a long text and adds "..."
string App::fitText(const string& text, int size, float width, bool bold) {
    float dots = textWidth("...", size, bold);
    float used = 0;
    int fits = 0;

    for (int i = 0; i < (int)text.length(); i++) {
        used += letterWidth(text[i], size, bold);
        if (used > width)
            return text.substr(0, fits) + "...";
        if (used + dots <= width)
            fits = i + 1;
    }
    return text;
}

// Breaks a text into lines and returns how many
int App::wrapText(const string& text, int size, float width, string result[], int maxLines) {
    int count = 0;
    string line;
    float lineWidth = 0;
    int i = 0;
    int length = (int)text.length();

    while (i < length && count < maxLines) {
        string word;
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

// Checks if the mouse is over an area
bool App::isHover(sf::FloatRect r) {
    return r.contains(mouse);
}

// Checks if an area was clicked
bool App::isClicked(sf::FloatRect r) {
    if (!clicked || !r.contains(mouse))
        return false;
    clicked = false;
    return true;
}

// Makes a color more transparent
sf::Color App::faded(sf::Color color, float amount) {
    color.a = (sf::Uint8)(color.a * amount * fade);
    return color;
}

// Draws a soft light
void App::drawGlow(float x, float y, float w, float h, sf::Color color, bool light) {
    sf::Sprite sprite(glowTexture);
    sprite.setPosition(x - w / 2, y - h / 2);
    sprite.setScale(w / 128, h / 128);
    sprite.setColor(faded(color));
    window.draw(sprite, light && theme.dark ? sf::BlendAdd : sf::BlendAlpha);
}

// Draws an icon with its center at x, y
void App::drawIcon(sf::Uint32 icon, float x, float y, int size, sf::Color color) {
    int realSize = (int)(size * scale + 0.5f);
    if (realSize < 1)
        realSize = 1;
    sf::Text t(sf::String(icon), iconFont, realSize);
    sf::FloatRect box = t.getLocalBounds();
    t.setOrigin(box.left + box.width / 2, box.top + box.height / 2);
    t.setScale((float)size / realSize, (float)size / realSize);
    t.setPosition(x, y);
    t.setFillColor(faded(color));
    window.draw(t);
}

// Draws a rectangle
void App::drawRect(sf::FloatRect r, sf::Color fill, sf::Color border) {
    sf::RectangleShape shape(sf::Vector2f(r.width, r.height));
    shape.setPosition(r.left, r.top);
    shape.setFillColor(faded(fill));
    shape.setOutlineColor(faded(border));
    shape.setOutlineThickness(fill == border ? 0.f : -1.f);
    window.draw(shape);
}

// Draws a box with round corners
void App::drawCard(sf::FloatRect r, sf::Color fill, sf::Color border, float radius) {
    if (radius > r.height / 2)
        radius = r.height / 2;
    if (radius > r.width / 2)
        radius = r.width / 2;

    float centerX[4] = { r.left + r.width - radius, r.left + radius, r.left + radius, r.left + r.width - radius };
    float centerY[4] = { r.top + r.height - radius, r.top + r.height - radius, r.top + radius, r.top + radius };

    // All points are put in one list and drawn together, which is much faster than a ConvexShape
    int points = radius > 12 ? 10 : 6;
    sf::VertexArray inside(sf::TriangleFan);
    sf::VertexArray edge(sf::TriangleStrip);
    for (int corner = 0; corner < 4; corner++) {
        for (int i = 0; i < points; i++) {
            float angle = (corner * 90 + i * 90.f / (points - 1)) * 3.14159f / 180;
            sf::Vector2f center(centerX[corner], centerY[corner]);
            sf::Vector2f direction(cos(angle), sin(angle));
            inside.append(sf::Vertex(center + direction * radius, faded(fill)));
            edge.append(sf::Vertex(center + direction * radius, faded(border)));
            edge.append(sf::Vertex(center + direction * (radius - 1), faded(border)));
        }
    }
    window.draw(inside);
    if (fill == border)
        return;
    edge.append(edge[0]);           // back to the start, so the edge is closed
    edge.append(edge[1]);
    window.draw(edge);
}

// Draws a circle
void App::drawCircle(float x, float y, float radius, sf::Color fill, sf::Color border) {
    sf::CircleShape circle(radius);
    circle.setOrigin(radius, radius);
    circle.setPosition(x, y);
    circle.setFillColor(faded(fill));
    circle.setOutlineColor(faded(border));
    circle.setOutlineThickness(2);
    window.draw(circle);
}

// Draws a line between two points
void App::drawLine(sf::Vector2f a, sf::Vector2f b, float thickness, sf::Color color) {
    float dx = b.x - a.x;
    float dy = b.y - a.y;
    sf::RectangleShape line(sf::Vector2f(sqrt(dx * dx + dy * dy), thickness));
    line.setOrigin(0, thickness / 2);
    line.setPosition(a);
    line.setRotation(atan2(dy, dx) * 180 / 3.14159f);
    line.setFillColor(faded(color));
    window.draw(line);
}

// Draws an arrow
void App::drawArrow(float x1, float x2, float y, sf::Color color) {
    drawLine(sf::Vector2f(x1, y), sf::Vector2f(x2 - 5, y), 2, color);
    sf::ConvexShape head(3);
    head.setPoint(0, sf::Vector2f(x2, y));
    head.setPoint(1, sf::Vector2f(x2 - 7, y - 5));
    head.setPoint(2, sf::Vector2f(x2 - 7, y + 5));
    head.setFillColor(faded(color));
    window.draw(head);
}

// Draws text on the screen
void App::drawText(const string& text, float x, float y, int size, sf::Color color, bool bold) {
    // In a bigger window real bigger letters are used, because stretched letters look blurry
    int realSize = (int)(size * scale + 0.5f);
    if (realSize < 1)
        realSize = 1;
    sf::Text t(text, bold ? boldFont : font, realSize);
    t.setScale((float)size / realSize, (float)size / realSize);

    float pixelX = floor((x - viewCorner.x) * scale + 0.01f);
    float pixelY = floor((y - viewCorner.y) * scale + 0.01f);
    t.setPosition(viewCorner.x + pixelX / scale, viewCorner.y + pixelY / scale);
    t.setFillColor(faded(color));
    window.draw(t);
}

// Draws text in the center
void App::drawCentered(const string& text, float centerX, float y, int size, sf::Color color, bool bold) {
    drawText(text, centerX - textWidth(text, size, bold) / 2, y, size, color, bold);
}

// Draws a line with the search words highlighted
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

// Draws a small label near the mouse
void App::drawTooltip(const string& text) {
    float w = textWidth(text, 14) + 20;
    float x = mouse.x + 14;
    if (x + w > WIDTH - 10)
        x = WIDTH - 10 - w;
    drawCard(sf::FloatRect(x, mouse.y - 34, w, 28), theme.card, theme.border, 8);
    drawText(text, x + 10, mouse.y - 30, 14, theme.text);
}

// Draws a button and returns true if it is clicked
bool App::button(sf::FloatRect r, const string& label, sf::Color color) {
    float glow = hoverGlow(r);
    sf::Color textColor = theme.ink;
    if (color == theme.accent) {
        drawGlow(r.left + r.width / 2, r.top + r.height / 2, r.width * 1.7f, r.height * 3, faded(color, 0.35f * glow));
        drawCard(r, color, color, r.height / 2);
    }
    else {
        drawCard(r, faded(theme.hover, glow), theme.border, r.height / 2);
        textColor = color == RED ? (theme.dark ? RED : sf::Color(190, 30, 30)) : theme.text;
    }
    drawCentered(label, r.left + r.width / 2, r.top + r.height / 2 - 10, 15, textColor, true);
    return isClicked(r);
}

// Draws a small button of the top bar, with an icon
bool App::navButton(sf::FloatRect r, sf::Uint32 icon, const string& label, const string& hint, bool active) {
    float glow = hoverGlow(r);
    drawCard(r, faded(theme.hover, glow), faded(theme.hover, glow), r.height / 2);
    sf::Color color = active ? theme.link : (glow > 0.5f ? theme.text : theme.muted);
    drawIcon(icon, label.empty() ? r.left + r.width / 2 : r.left + 18, r.top + r.height / 2, 14, color);
    drawText(label, r.left + 33, r.top + r.height / 2 - 10, 15, color, true);
    if (!hint.empty() && isHover(r)) {
        float w = textWidth(hint, 13);
        drawText(hint, r.left + r.width / 2 - w / 2, r.top + r.height + 4, 13, faded(theme.muted, glow));
    }
    return isClicked(r);
}

// Draws a box where the user can type
void App::textBox(sf::FloatRect r, TextBox& box, bool multiLine, int size, float left, float radius) {
    if (isClicked(r))
        activeBox = &box;

    bool active = (activeBox == &box);
    approach(box.focus, active ? 1.f : 0.f, 12);
    drawCard(r, theme.input, theme.border, radius);
    drawCard(r, sf::Color::Transparent, faded(theme.link, 0.8f * box.focus), radius);

    float textY = multiLine ? r.top + 9 : r.top + r.height / 2 - size * 0.68f;
    if (box.text.empty())
        drawText(box.placeholder, r.left + left + 4, textY, size, theme.muted);

    string cursor = active ? "|" : "";
    if (!multiLine) {
        string visible = box.text;
        while (textWidth(visible, size) > r.width - 2 * left - 4)
            visible.erase(0, 1);
        drawText(visible + cursor, r.left + left, textY, size, theme.text);
        return;
    }

    static string wrapped[MAX_LINES];
    int count = wrapText(box.text + cursor, size, r.width - 30, wrapped, MAX_LINES);
    int visibleLines = (int)((r.height - 16) / 22);
    int first = count > visibleLines ? count - visibleLines : 0;
    for (int i = first; i < count; i++)
        drawText(wrapped[i], r.left + left, r.top + 9 + (i - first) * 22, size, theme.text);
}

// Draws the whole window
void App::draw() {
    frameTime = frameClock.restart().asSeconds();
    if (frameTime > 0.04f)
        frameTime = 0.04f;
    moving = false;
    approach(homeShow, screen == HOME ? 1.f : 0.f, 9);
    approach(sideShow, screen != HOME || libraryOpen ? 1.f : 0.f, 9);

    window.clear(theme.background);
    drawGlow(WIDTH / 2, -40, 1300, 460, faded(theme.accent, theme.dark ? 0.07f : 0.25f));
    drawStars();

    // The screen can change while drawing (a button was clicked),
    // so it is decided once, after the header and the list.
    drawTitleList();
    drawHeader();
    switch (screen) {
    case HOME:        drawHome();        break;
    case RESULTS:     drawResults();     break;
    case DOCUMENT:    drawDocument();    break;
    case ADD:         drawAddForm();     break;
    case STRUCTURES:  drawStructures();  break;
    }
    fade = 1;
    drawStatus();
    window.display();
}

// Draws the real graph of the documents as stars behind the home screen
void App::drawStars() {
    // The stars rest when the window is not used, so the computer can rest too
    bool awake = screen == HOME && window.hasFocus() && idleClock.getElapsedTime().asSeconds() < 20;
    approach(driftSpeed, awake ? 1.f : 0.f, 2);
    drift += frameTime * driftSpeed;
    if (homeShow == 0)
        return;
    approach(look.x, (mouse.x - WIDTH / 2) * -0.02f, 4);
    approach(look.y, (mouse.y - HEIGHT / 2) * -0.02f, 4);

    int ids[MAX_DOCUMENTS];
    string topics[MAX_DOCUMENTS];
    int topicCount = 0;
    int total = groupByTopic(ids, topics, topicCount);

    sf::Vector2f place[MAX_DOCUMENTS];      // index = docId
    int hovered = -1;
    for (int i = 0; i < total; i++) {
        float angle = (i + 0.5f) / total * 6.2832f;
        float ring = 0.8f + 0.1f * (i % 3);
        float x = WIDTH / 2 + cos(angle) * 550 * ring + look.x * ring + 8 * sin(drift * 0.5f + i * 1.7f);
        float y = 366 + sin(angle) * 255 * ring + look.y * ring + 8 * cos(drift * 0.4f + i * 2.3f);
        place[ids[i]] = sf::Vector2f(x, y);
        if (screen == HOME && sideShow < 0.5f && isHover(sf::FloatRect(x - 14, y - 14, 28, 28)))
            hovered = ids[i];
    }

    fade = homeShow;
    sf::VertexArray lines(sf::Lines);
    sf::VertexArray lights(sf::Quads);
    const float corner[4][2] = { {0, 0}, {1, 0}, {1, 1}, {0, 1} };
    int edgeNumber = 0;
    for (int i = 0; i < total; i++) {
        sf::Vector2f a = place[ids[i]];
        for (ListNode* n = engine.getNeighbours(ids[i]); n != NULL; n = n->next) {
            if (ids[i] > n->docId)
                continue;
            sf::Vector2f b = place[n->docId];
            bool lit = ids[i] == hovered || n->docId == hovered;
            sf::Color color = lit ? faded(theme.link, 0.8f) : faded(theme.muted, 0.22f);
            lines.append(sf::Vertex(a, color));
            lines.append(sf::Vertex(b, color));

            // A small light travels along some of the edges
            if (edgeNumber++ % 6 == 0) {
                float t = drift * 0.12f + edgeNumber * 0.37f;
                t -= floor(t);
                sf::Vector2f middle = a + (b - a) * t;
                for (int c = 0; c < 4; c++)
                    lights.append(sf::Vertex(middle + sf::Vector2f(corner[c][0] * 14 - 7, corner[c][1] * 14 - 7),
                                             faded(theme.link, 0.9f), sf::Vector2f(corner[c][0] * 128, corner[c][1] * 128)));
            }
        }
        sf::Color star = theme.topicColor(engine.getDocument(ids[i]).topic);
        float sizes[2] = { ids[i] == hovered ? 90.f : 46.f, 15 };
        for (int s = 0; s < 2; s++) {
            for (int c = 0; c < 4; c++)
                lights.append(sf::Vertex(a + sf::Vector2f((corner[c][0] - 0.5f) * sizes[s], (corner[c][1] - 0.5f) * sizes[s]),
                                         faded(s == 0 ? star : (theme.dark ? WHITE : star), s == 0 ? 0.55f : 1.f),
                                         sf::Vector2f(corner[c][0] * 128, corner[c][1] * 128)));
        }
    }
    window.draw(lines);
    sf::RenderStates states(theme.dark ? sf::BlendAdd : sf::BlendAlpha);
    states.texture = &glowTexture;
    window.draw(lights, states);

    // Darker in the middle, so the text is easy to read
    for (int i = 0; i < 2; i++)
        drawGlow(WIDTH / 2, 350, 1000, 560, theme.background, false);

    if (hovered != -1) {
        drawTooltip(engine.getDocument(hovered).title);
        if (isClicked(sf::FloatRect(place[hovered].x - 14, place[hovered].y - 14, 28, 28)))
            openDocument(hovered);
    }
    fade = 1;
    if (driftSpeed > 0)
        moving = true;
}

// Draws the top bar with the search box and buttons
void App::drawHeader() {
    drawGlow(30, 38, 44, 44, faded(theme.accent, 0.6f));
    drawCircle(30, 38, 4, theme.link, theme.link);
    drawText("DocSearch", 46, 24, 21, theme.text, true);
    if (isClicked(sf::FloatRect(0, 0, 200, HEADER_H))) {
        showScreen(HOME);
        status = "Click a star to open its document.";
    }

    if (homeShow > 0.5f) {
        if (navButton(sf::FloatRect(724, 20, 102, 36), ICON_LIST, "Library", "", libraryOpen)) {
            libraryOpen = !libraryOpen;
            if (libraryOpen)
                activeBox = &filterBox;
        }
    }
    if (navButton(sf::FloatRect(834, 20, 136, 36), ICON_GRAPH, "How it works", "", screen == STRUCTURES))
        openTab(tab);
    if (navButton(sf::FloatRect(978, 20, 76, 36), ICON_ADD, "Add", "", screen == ADD)) {
        showScreen(ADD);
        activeBox = &titleBox;
        status = "Fill in the form and click Save.";
    }
    if (navButton(sf::FloatRect(1070, 20, 36, 36), ICON_RELOAD, "", "Reload", false))
        reload();
    if (navButton(sf::FloatRect(1114, 20, 36, 36), theme.dark ? ICON_SUN : ICON_MOON, "", theme.dark ? "Light" : "Dark", false))
        theme.setDark(!theme.dark);
    drawSearchBox();
}

// The search box is big on the home screen and moves to the top bar on the others
void App::drawSearchBox() {
    float big = homeShow;
    float centerX = WIDTH / 2 + 130 * sideShow * big;
    sf::FloatRect r;
    r.width = 400 + 220 * big;
    r.height = 42 + 18 * big;
    r.left = (centerX - r.width / 2) * big + MAIN_X * (1 - big);
    r.top = 17 + 265 * big;

    float circle = r.height / 2 - 7;
    sf::Vector2f go(r.left + r.width - r.height / 2, r.top + r.height / 2);
    sf::FloatRect goArea(go.x - circle, go.y - circle, 2 * circle, 2 * circle);
    bool start = isClicked(goArea);

    drawGlow(r.left + r.width / 2, go.y, r.width * 1.35f, r.height * 4, faded(theme.accent, 0.16f * big * searchBox.focus));
    textBox(r, searchBox, false, (int)(16 + 3 * big + 0.5f), 36 + 12 * big, r.height / 2);
    drawIcon(ICON_SEARCH, r.left + 20 + 6 * big, go.y, (int)(14 + 3 * big), theme.muted);

    float glow = hoverGlow(goArea);
    drawGlow(go.x, go.y, circle * 5, circle * 5, faded(theme.accent, 0.5f * glow));
    drawCircle(go.x, go.y, circle - 2, theme.accent, theme.accent);
    drawIcon(ICON_GO, go.x, go.y, (int)(13 + 2 * big), theme.ink);
    if (start)
        runSearch();
}

// Draws the A-Z list on the left
void App::drawTitleList() {
    if (sideShow == 0)
        return;
    float x = -(LEFT_W + 20) * (1 - sideShow);
    sf::Color back = faded(theme.panel, 0.92f);
    drawRect(sf::FloatRect(viewCorner.x, viewCorner.y, LEFT_W + 14 + x - viewCorner.x, HEIGHT - 2 * viewCorner.y), back, back);
    drawRect(sf::FloatRect(LEFT_W + 13 + x, viewCorner.y, 1, HEIGHT - 2 * viewCorner.y), theme.border, theme.border);

    x += 28;
    string info = to_string(titleCount) + " titles";
    drawText("Library", x, PANEL_Y + 8, 20, theme.text, true);
    drawText(info, x + LEFT_W - 36 - textWidth(info, 13), PANEL_Y + 15, 13, theme.muted);
    textBox(sf::FloatRect(x, PANEL_Y + 46, LEFT_W - 36, 38), filterBox, false, 15);

    float y = PANEL_Y + 98;
    if (titleCount == 0)
        drawText("No title starts with this.", x, y + 6, 15, theme.muted);

    bool choosing = screen == STRUCTURES && (tab == TAB_GRAPH || tab == TAB_TREE);
    for (int i = titleScroll; i < titleCount && i < titleScroll + ROWS_TITLES; i++) {
        const Document& doc = engine.getDocument(titles[i]);
        sf::FloatRect row(x - 8, y, LEFT_W - 20, 32);
        bool isOpen = (screen == DOCUMENT && titles[i] == openId) || (choosing && titles[i] == selectedId);
        float glow = hoverGlow(row);
        if (isOpen)
            drawCard(row, theme.hover, theme.hover, 8);
        sf::Color color = isOpen ? theme.link : (glow > 0.5f ? theme.text : theme.muted);
        sf::Color topic = theme.topicColor(doc.topic);
        drawCircle(x + 5, y + 16, 1.5f + glow, topic, topic);
        drawText(fitText(doc.title, 15, LEFT_W - 70), x + 18 + 5 * glow, y + 5, 15, color);
        if (sideShow > 0.5f && isClicked(row)) {
            chooseTitle(titles[i]);
            return;
        }
        y += 33;
    }
    if (titleCount > ROWS_TITLES)
        drawText("Scroll for more", x, PANEL_Y + PANEL_H - 6, 13, theme.muted);
}

// Draws the home screen
void App::drawHome() {
    float x = WIDTH / 2 + 130 * sideShow;

    fade = appear(0);
    drawCentered("Find the right document.", x, 168 + 16 * (1 - fade), 46, theme.text, true);
    drawCentered("Type a few words. The best match comes first.", x, 234 + 16 * (1 - fade), 17, theme.muted);

    fade = appear(0.12f);
    string examples[4] = { "neural network", "planet", "healthy heart", "sorting" };
    float total = 0;
    for (int i = 0; i < 4; i++)
        total += textWidth(examples[i], 15, true) + 42;
    float chipX = x - (total - 10) / 2;
    for (int i = 0; i < 4; i++) {
        float w = textWidth(examples[i], 15, true) + 32;
        if (button(sf::FloatRect(chipX, 364, w, 34), examples[i], GREY)) {
            searchBox.text = examples[i];
            runSearch();
            return;
        }
        chipX += w + 10;
    }

    // Live numbers of the data structures
    int numbers[4] = { engine.getWordCount(), engine.getDocumentCount(), engine.getEdgeCount(), resultCount };
    string names[4] = { "Hash table", "Search tree", "Graph", "Max heap" };
    string units[4] = { "words", "titles", "edges", "results" };
    Tab tabs[4] = { TAB_HASH, TAB_TREE, TAB_GRAPH, TAB_HEAP };
    for (int i = 0; i < 4; i++) {
        fade = appear(0.22f + 0.07f * i);
        sf::FloatRect area(x - 290 + i * 145, 466, 145, 92);
        float glow = hoverGlow(area);
        float middle = area.left + area.width / 2;
        drawCentered(to_string((int)(numbers[i] * fade + 0.5f)), middle, 470 - 4 * glow, 34, glow > 0.5f ? theme.link : theme.text, true);
        drawCentered(units[i], middle, 512, 13, theme.muted);
        drawCentered(names[i], middle, 530, 14, theme.text, true);
        if (isClicked(area)) {
            openTab(tabs[i]);
            return;
        }
    }
}

// Draws the search results
void App::drawResults() {
    float x = MAIN_X;
    float w = MAIN_W - 14;
    fade = appear(0);
    drawText(fitText(lastQuery, 28, w - 260, true), x + 14, PANEL_Y + 4, 28, theme.text, true);
    string info = to_string(resultCount) + (resultCount == 1 ? " document" : " documents, best match first");
    drawText(info, x + w - 14 - textWidth(info, 14), PANEL_Y + 18, 14, theme.muted);

    if (resultCount == 0) {
        drawText("Nothing found. Try other words, for example: planet, heart, algorithm.", x + 14, PANEL_Y + 64, 16, theme.muted);
        return;
    }

    float y = PANEL_Y + 56;
    for (int i = resultScroll; i < resultCount && i < resultScroll + ROWS_RESULTS; i++) {
        float shown = appear(0.06f * (i - resultScroll));
        fade = shown;
        const Document& doc = engine.getDocument(results[i].docId);
        sf::FloatRect card(x, y, w, 92);
        float glow = hoverGlow(card);
        float top = y + 22 * (1 - shown);
        float left = x + 14 + 8 * glow;
        drawCard(sf::FloatRect(x, top, w, 92), faded(theme.card, glow), faded(theme.border, glow), 14);
        if (i > resultScroll)
            drawRect(sf::FloatRect(x + 14, top - 2, w - 28, 1), faded(theme.border, 0.7f), faded(theme.border, 0.7f));

        drawText(to_string(i + 1), left, top + 12, 18, theme.muted, true);
        string title = fitText(doc.title, 19, 430, true);
        drawText(title, left + 34, top + 11, 19, glow > 0.5f ? theme.link : theme.text, true);
        float topicX = left + 50 + textWidth(title, 19, true);
        sf::Color topic = theme.topicColor(doc.topic);
        drawCircle(topicX + 4, top + 24, 2, topic, topic);
        drawText(fitText(doc.topic, 13, 130), topicX + 14, top + 15, 13, theme.muted);
        drawText(fitText(doc.content, 14, w - 250), left + 34, top + 38, 14, theme.muted);

        // The score counts up and its line grows
        string score = to_string((int)(results[i].score * shown + 0.5f));
        float barX = x + w - 134;
        bool best = results[i].score == results[0].score;
        drawText(score, barX + 120 - textWidth(score, 30, true), top + 14, 30, best ? theme.link : theme.text, true);
        drawText("score", barX, top + 30, 13, theme.muted);
        drawRect(sf::FloatRect(barX, top + 62, 120, 2), theme.border, theme.border);
        drawRect(sf::FloatRect(barX, top + 62, 120.f * results[i].score / results[0].score * shown, 2), theme.link, theme.link);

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
        drawText(fitText(why, 13, w - 250), left + 34, top + 62, 13, theme.text);

        if (isClicked(card)) {
            openDocument(results[i].docId);
            return;
        }
        y += 96;
    }
    if (resultCount > ROWS_RESULTS)
        drawText("Scroll for more results", x + 14, PANEL_Y + PANEL_H - 18, 13, theme.muted);
}

// Draws the open document and the similar ones
void App::drawDocument() {
    const Document& doc = engine.getDocument(openId);
    float mainW = MAIN_W - RIGHT_W - 14;
    float x = MAIN_X + 14;

    fade = appear(0);
    drawText(fitText(doc.title, 28, mainW - 30, true), x, PANEL_Y + 4, 28, theme.text, true);
    drawCircle(x + 4, PANEL_Y + 60, 2, theme.topicColor(doc.topic), theme.topicColor(doc.topic));
    drawText(doc.topic, x + 16, PANEL_Y + 50, 15, theme.muted);
    if (markedCount > 0) {
        string note = "Your search words are highlighted";
        drawText(note, MAIN_X + mainW - 24 - textWidth(note, 13), PANEL_Y + 52, 13, theme.muted);
    }

    float y = PANEL_Y + 92 + 14 * (1 - fade);
    for (int i = lineScroll; i < lineCount && i < lineScroll + ROWS_LINES; i++) {
        drawMarkedLine(lines[i], x, y, 17);
        y += 24;
    }
    if (lineCount > ROWS_LINES)
        drawText("Scroll to read more", MAIN_X + mainW - 140, PANEL_Y + PANEL_H - 40, 13, theme.muted);

    float rightX = MAIN_X + mainW + 14;
    drawText("You may also like", rightX + 16, PANEL_Y + 12, 18, theme.text, true);
    if (similarCount == 0)
        drawText("No similar documents yet.", rightX + 16, PANEL_Y + 52, 15, theme.muted);

    y = PANEL_Y + 50;
    for (int i = 0; i < similarCount; i++) {
        fade = appear(0.1f + 0.06f * i);
        const Document& other = engine.getDocument(similar[i].docId);
        sf::FloatRect card(rightX + 12, y, RIGHT_W - 24, 66);
        float glow = hoverGlow(card);
        sf::FloatRect drawn(card.left + 16 * (1 - fade), y, card.width, card.height);
        drawCard(drawn, theme.card, theme.card, 12);
        drawCard(drawn, faded(theme.hover, glow), faded(theme.link, 0.7f * glow), 12);
        string reason = "Similar to a related document";
        if (similar[i].level == 1)
            reason = to_string(similar[i].score) + " keywords in common";
        drawText(fitText(other.title, 15, RIGHT_W - 48, true), drawn.left + 14, y + 11, 15, theme.text, true);
        drawCircle(drawn.left + 18, y + 45, 2, theme.topicColor(other.topic), theme.topicColor(other.topic));
        drawText(reason, drawn.left + 30, y + 36, 13, theme.muted);
        if (isClicked(card)) {
            openDocument(similar[i].docId);
            return;
        }
        y += 74;
    }

    fade = appear(0.1f);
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
    else if (button(sf::FloatRect(x + 230, buttonY, 130, 36), "Show in graph", theme.accent))
        openTab(TAB_GRAPH);
}

// Draws the form to add a document
void App::drawAddForm() {
    fade = appear(0);
    float x = MAIN_X + 14;
    float w = MAIN_W - 28;
    drawText("Add a new document", x, PANEL_Y + 4, 28, theme.text, true);

    drawText("Title", x, PANEL_Y + 58, 14, theme.muted);
    textBox(sf::FloatRect(x, PANEL_Y + 80, w * 0.65f, 40), titleBox);
    drawText("Topic", x + w * 0.65f + 14, PANEL_Y + 58, 14, theme.muted);
    textBox(sf::FloatRect(x + w * 0.65f + 14, PANEL_Y + 80, w * 0.35f - 14, 40), topicBox);

    drawText("Content", x, PANEL_Y + 132, 14, theme.muted);
    textBox(sf::FloatRect(x, PANEL_Y + 154, w, PANEL_H - 226), contentBox, true);

    string used = to_string(contentBox.text.length()) + " / " + to_string(contentBox.maxLength) + " characters";
    drawText(used, x + w - textWidth(used, 13), PANEL_Y + 134, 13, theme.muted);

    float buttonY = PANEL_Y + PANEL_H - 56;
    if (button(sf::FloatRect(x, buttonY, 110, 38), "Save", theme.accent)) {
        saveNewDocument();
        return;
    }
    if (button(sf::FloatRect(x + 122, buttonY, 100, 38), "Cancel", GREY)) {
        showScreen(HOME);
        status = "Nothing was added.";
    }
}

// Draws the message at the bottom
void App::drawStatus() {
    float y = HEIGHT - STATUS_H;
    float x = 28 + (MAIN_X - 14) * sideShow;
    drawText(fitText(status, 13, WIDTH - 40 - x), x, y + 3, 13, theme.muted);
}
