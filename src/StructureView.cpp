#include "App.h"
#include <cmath>

// THE "HOW IT WORKS" SCREEN
// It draws the real data structures of the program, with the real data inside them.

const float VIEW_X = MAIN_X + 24;               // the area where the drawing goes
const float VIEW_W = MAIN_W - 48;
const float VIEW_Y = PANEL_Y + 112;
const float VIEW_H = PANEL_H - 126;

const sf::Color PURPLE(106, 76, 226);
const int STEP_TIME = 450;                      // milliseconds between two animation steps

// ---------- Preparing the data ----------

void App::openTab(Tab newTab) {
    screen = STRUCTURES;
    tab = newTab;
    stepCount = 0;
    step = 0;

    // Use the last search. If there was none, use an example.
    shownQuery = lastQuery;
    shownWordCount = engine.getQueryWords(shownQuery, shownWords, MAX_QUERY_WORDS);
    if (shownWordCount == 0) {
        shownQuery = "computer data";
        shownWordCount = engine.getQueryWords(shownQuery, shownWords, MAX_QUERY_WORDS);
    }

    if (!engine.exists(selectedId)) {
        int first[1];
        selectedId = engine.getTitles("", first, 1) == 1 ? first[0] : -1;
    }

    switch (tab) {
    case TAB_GRAPH:
    case TAB_TREE:
        selectDocument(selectedId);
        break;
    case TAB_HEAP:
        refillHeap();
        break;
    case TAB_HASH:
        selectedSlot = engine.getSlot(shownWords[0]);
        status = "Click any square to see what is inside that slot.";
        break;
    case TAB_SPEED:
        measureSpeed();
        break;
    }
}

// Starts the BFS or the BST search again for this document
void App::selectDocument(int docId) {
    selectedId = docId;
    step = 0;
    if (tab == TAB_GRAPH)
        stepCount = engine.recommend(docId, visits, MAX_DOCUMENTS);
    else
        stepCount = engine.getTreePath(docId, path, MAX_DOCUMENTS);
    stepClock.restart();
    status = "Click any document in the drawing or in the list on the left.";
}

void App::refillHeap() {
    heap = MaxHeap();
    engine.fillHeap(shownQuery, heap);
    takenCount = 0;
    status = "Click \"Take out best\" to remove the root, the same way the search does it.";
}

// Both ways do the same job. They are repeated many times, because one run is too short to measure.
void App::measureSpeed() {
    const int HASH_RUNS = 1000;
    const int READ_RUNS = 10;
    sf::Clock clock;

    for (int i = 0; i < HASH_RUNS; i++)
        wordsFound = engine.countWithHashTable(shownQuery);
    hashTime = clock.restart().asMicroseconds() / (float)HASH_RUNS;

    for (int i = 0; i < READ_RUNS; i++)
        engine.countByReading(shownQuery, wordsRead);
    readTime = clock.restart().asMicroseconds() / (float)READ_RUNS;
    status = "Measured now on this computer.";
}

bool App::nextStep() {
    if (screen != STRUCTURES || step >= stepCount)
        return false;
    if (stepClock.getElapsedTime().asMilliseconds() < STEP_TIME)
        return false;
    step++;
    stepClock.restart();
    return true;
}

// ---------- The screen ----------

void App::drawStructures() {
    drawCard(sf::FloatRect(MAIN_X, PANEL_Y, MAIN_W, PANEL_H), theme.panel, theme.border);

    string names[5] = { "Graph + BFS", "Search Tree", "Max Heap", "Hash Table", "Speed" };
    float w = VIEW_W / 5;
    for (int i = 0; i < 5; i++) {
        sf::FloatRect r(VIEW_X + i * w, PANEL_Y + 12, w - 8, 34);
        bool active = (tab == i);
        drawCard(r, active ? PURPLE : (isHover(r) ? theme.hover : theme.card), active ? PURPLE : theme.border, 8);
        drawCentered(names[i], r.left + r.width / 2, r.top + 6, 15, active ? WHITE : theme.text, true);
        if (isClicked(r)) {
            openTab((Tab)i);
            return;
        }
    }

    if (engine.getDocumentCount() == 0) {
        drawInfo("There are no documents yet", "Add a document first.", VIEW_W);
        return;
    }
    switch (tab) {
    case TAB_GRAPH:  drawGraphTab();  break;
    case TAB_TREE:   drawTreeTab();   break;
    case TAB_HEAP:   drawHeapTab();   break;
    case TAB_HASH:   drawHashTab();   break;
    case TAB_SPEED:  drawSpeedTab();  break;
    }
}

// The two lines of text above every drawing
void App::drawInfo(const string& title, const string& info, float width) {
    drawText(fitText(title, 17, width, true), VIEW_X, PANEL_Y + 56, 17, theme.text, true);
    drawText(fitText(info, 14, width), VIEW_X, PANEL_Y + 82, 14, theme.muted);
}

// ---------- Graph ----------

void App::drawGraphTab() {
    // 1. Put documents with the same topic beside each other
    int sorted[MAX_DOCUMENTS];
    int ids[MAX_DOCUMENTS];
    string topics[MAX_DOCUMENTS];
    int topicCount = 0;
    int total = engine.getTitles("", sorted, MAX_DOCUMENTS);
    int count = 0;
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

    // 2. Place them on an ellipse: first half on the right side, second half on the left side
    sf::Vector2f place[MAX_DOCUMENTS];      // index = docId
    float centerX = VIEW_X + VIEW_W / 2;
    float radiusX = 205;
    float radiusY = (VIEW_H - 26) / 2;
    float centerY = VIEW_Y + radiusY;
    int half = (total + 1) / 2;
    for (int i = 0; i < total; i++) {
        bool right = i < half;
        int row = right ? i : total - 1 - i;
        int rows = right ? half : total - half;
        float t = -1 + 2 * (row + 0.5f) / rows;             // -1 = top, 1 = bottom
        float x = radiusX * sqrt(1 - t * t);
        place[ids[i]] = sf::Vector2f(right ? centerX + x : centerX - x, centerY + radiusY * t);
    }

    // 3. Which documents has BFS reached so far?
    int number[MAX_DOCUMENTS];              // 0 = not reached, 1 = reached first, ...
    for (int i = 0; i < MAX_DOCUMENTS; i++)
        number[i] = 0;
    for (int i = 0; i < step; i++)
        number[visits[i].docId] = i + 1;

    // 4. All edges as thin lines, then the edges that BFS used
    for (int i = 0; i < total; i++) {
        for (ListNode* n = engine.getNeighbours(ids[i]); n != NULL; n = n->next) {
            if (ids[i] < n->docId)          // every edge is stored twice, draw it once
                drawLine(place[ids[i]], place[n->docId], 1, theme.edge);
        }
    }
    for (int i = 0; i < step; i++) {
        // BFS came from the first visited document that is a neighbour
        int from = selectedId;
        if (visits[i].level > 1) {
            for (int k = 0; k < i; k++) {
                bool isNeighbour = false;
                for (ListNode* n = engine.getNeighbours(visits[k].docId); n != NULL; n = n->next) {
                    if (n->docId == visits[i].docId)
                        isNeighbour = true;
                }
                if (isNeighbour) {
                    from = visits[k].docId;
                    break;
                }
            }
        }
        drawLine(place[from], place[visits[i].docId], visits[i].level == 1 ? 3.f : 2.f,
                 visits[i].level == 1 ? theme.link : theme.muted);
    }

    // 5. The documents
    int hovered = -1;
    int clickedId = -1;
    for (int i = 0; i < total; i++) {
        int id = ids[i];
        const Document& doc = engine.getDocument(id);
        sf::Color color = theme.topicColor(doc.topic);
        bool right = i < half;
        bool reached = number[id] > 0;
        float x = place[id].x;
        float y = place[id].y;

        float labelX = right ? x + 18 : x - 18 - 175;
        float rowH = 2 * radiusY / half;
        sf::FloatRect area(right ? x - 12 : labelX, y - rowH / 2, 205, rowH);

        if (id == selectedId)
            drawCircle(x, y, 12, color, theme.text);
        else
            drawCircle(x, y, reached ? 10.f : 6.f, color, theme.panel);
        if (reached)
            drawCentered(to_string(number[id]), x, y - 8, 12, doc.topic == "Health" ? sf::Color(20, 20, 20) : WHITE, true);

        if (total <= 50) {
            bool strong = id == selectedId || (reached && number[id] <= 5);
            string label = fitText(doc.title, 13, 175, strong);
            float shift = right ? 0 : 175 - textWidth(label, 13, strong);
            drawText(label, labelX + shift, y - 9, 13, strong || isHover(area) ? theme.text : theme.muted, strong);
        }
        if (isHover(area))
            hovered = id;
        if (isClicked(area))
            clickedId = id;
    }

    // 6. Meaning of the colours
    float x = VIEW_X;
    for (int i = 0; i < topicCount && x < VIEW_X + VIEW_W - 110; i++) {
        string label = fitText(topics[i], 13, 100);
        drawCircle(x + 5, PANEL_Y + PANEL_H - 15, 4, theme.topicColor(topics[i]), theme.panel);
        drawText(label, x + 16, PANEL_Y + PANEL_H - 24, 13, theme.muted);
        x += 34 + textWidth(label, 13);
    }

    int direct = 0;
    for (int i = 0; i < stepCount; i++) {
        if (visits[i].level == 1)
            direct++;
    }
    drawInfo("BFS from \"" + engine.getDocument(selectedId).title + "\"",
             "Level 1: " + to_string(direct) + " similar documents.  Level 2: " + to_string(stepCount - direct)
             + " more.  Numbers 1 to 5 become \"You may also like\".", VIEW_W - 230);
    if (button(sf::FloatRect(VIEW_X + VIEW_W - 218, PANEL_Y + 60, 100, 34), "Play again", GREY))
        clickedId = selectedId;
    if (button(sf::FloatRect(VIEW_X + VIEW_W - 108, PANEL_Y + 60, 108, 34), "Open article", BLUE)) {
        openDocument(selectedId);
        return;
    }

    if (hovered != -1) {
        int edges = 0;
        for (ListNode* n = engine.getNeighbours(hovered); n != NULL; n = n->next)
            edges++;
        drawTooltip(engine.getDocument(hovered).title + "  (" + to_string(edges) + " edges)");
    }
    if (clickedId != -1)
        selectDocument(clickedId);
}

// ---------- Binary search tree ----------

void App::drawTreeTab() {
    TreePosition nodes[MAX_DOCUMENTS];
    int count = engine.getTreePositions(nodes, MAX_DOCUMENTS);

    // A-Z order gives x, the level gives y
    sf::Vector2f place[MAX_DOCUMENTS];      // index = docId
    float gapX = VIEW_W / count;
    float gapY = 74;
    int height = engine.getTreeHeight();
    if (height > 0 && gapY > (VIEW_H - 44) / height)
        gapY = (VIEW_H - 44) / height;
    for (int i = 0; i < count; i++)
        place[nodes[i].docId] = sf::Vector2f(VIEW_X + (nodes[i].column + 0.5f) * gapX, VIEW_Y + 20 + nodes[i].level * gapY);

    bool onPath[MAX_DOCUMENTS];
    for (int i = 0; i < MAX_DOCUMENTS; i++)
        onPath[i] = false;
    for (int i = 0; i < step; i++)
        onPath[path[i]] = true;

    for (int i = 0; i < count; i++) {
        if (nodes[i].parentId == -1)
            continue;
        bool used = onPath[nodes[i].docId];
        drawLine(place[nodes[i].parentId], place[nodes[i].docId], used ? 4.f : 2.f, used ? theme.link : theme.edge);
    }

    int hovered = -1;
    int clickedId = -1;
    for (int i = 0; i < count; i++) {
        int id = nodes[i].docId;
        const Document& doc = engine.getDocument(id);

        // The box may be as wide as the free space to the next node on the same level
        float w = 124;
        for (int k = 0; k < count; k++) {
            float distance = abs(place[nodes[k].docId].x - place[id].x);
            if (k != i && nodes[k].level == nodes[i].level && distance - 6 < w)
                w = distance - 6;
        }
        float h = gapY < 44 ? gapY - 6 : 38;
        sf::FloatRect r(place[id].x - w / 2, place[id].y - h / 2, w, h);
        if (r.left < MAIN_X + 4)
            r.left = MAIN_X + 4;
        if (r.left + w > MAIN_X + MAIN_W - 4)
            r.left = MAIN_X + MAIN_W - 4 - w;

        if (w < 40 || h < 38) {             // too many nodes for text
            float radius = 5;
            drawCircle(place[id].x, place[id].y, radius, onPath[id] ? BLUE : theme.topicColor(doc.topic), theme.panel);
            r = sf::FloatRect(place[id].x - 7, place[id].y - 7, 14, 14);
        }
        else {
            sf::Color fill = onPath[id] ? BLUE : (isHover(r) ? theme.hover : theme.card);
            drawCard(r, fill, onPath[id] ? BLUE : theme.border, 8);
            sf::Color textColor = onPath[id] ? WHITE : theme.text;

            // Long titles get two lines: break at the last space that still fits
            int cut = 0;
            float used = 0;
            for (int c = 0; c < (int)doc.title.length() && used <= w - 8; c++) {
                if (doc.title[c] == ' ')
                    cut = c;
                used += font.getGlyph((unsigned char)doc.title[c], 12, false).advance;
            }
            if (cut == 0 || used <= w - 8)
                drawCentered(fitText(doc.title, 12, w - 6), r.left + w / 2, r.top + 11, 12, textColor);
            else {
                drawCentered(doc.title.substr(0, cut), r.left + w / 2, r.top + 3, 12, textColor);
                drawCentered(fitText(doc.title.substr(cut + 1), 12, w - 6), r.left + w / 2, r.top + 18, 12, textColor);
            }
        }
        if (isHover(r))
            hovered = id;
        if (isClicked(r))
            clickedId = id;
    }

    string info = "Found with " + to_string(stepCount) + (stepCount == 1 ? " comparison." : " comparisons.")
                  + "  Going through a list could need " + to_string(count) + ".  Smaller title: left.  Bigger title: right.";
    drawInfo("Searching for \"" + engine.getDocument(selectedId).title + "\"", info, VIEW_W - 120);
    if (button(sf::FloatRect(VIEW_X + VIEW_W - 100, PANEL_Y + 60, 100, 34), "Play again", GREY))
        clickedId = selectedId;

    if (hovered != -1)
        drawTooltip(engine.getDocument(hovered).title);
    if (clickedId != -1)
        selectDocument(clickedId);
}

// ---------- Max heap ----------

void App::drawHeapTab() {
    const int MAX_DRAWN = 31;               // 5 full levels
    const float TREE_W = 560;
    int size = heap.getSize();
    int drawn = size < MAX_DRAWN ? size : MAX_DRAWN;

    // Level 0 has 1 place, level 1 has 2, level 2 has 4, ...
    sf::Vector2f place[MAX_DRAWN];
    float space[MAX_DRAWN];
    int placesInLevel = 1;
    int first = 0;                          // index of the first item of this level
    float y = VIEW_Y + 22;
    while (first < drawn) {
        for (int k = 0; k < placesInLevel && first + k < drawn; k++) {
            space[first + k] = TREE_W / placesInLevel;
            place[first + k] = sf::Vector2f(VIEW_X + (k + 0.5f) * space[first + k], y);
        }
        first += placesInLevel;
        placesInLevel *= 2;
        y += 68;
    }

    for (int i = 1; i < drawn; i++)
        drawLine(place[(i - 1) / 2], place[i], 2, theme.edge);

    int hovered = -1;
    for (int i = 0; i < drawn; i++) {
        float radius = space[i] < 50 ? 14.f : 19.f;
        HeapItem item = heap.getItem(i);
        drawCircle(place[i].x, place[i].y, radius, i == 0 ? GREEN : BLUE, theme.panel);
        drawCentered(to_string(item.score), place[i].x, place[i].y - 10, 15, WHITE, true);
        if (space[i] >= 60) {
            string title = fitText(engine.getDocument(item.docId).title, 12, space[i] - 8 < 180 ? space[i] - 8 : 180);
            float w = textWidth(title, 12) + 8;
            drawRect(sf::FloatRect(place[i].x - w / 2, place[i].y + 21, w, 16), theme.panel, theme.panel);  // hides the line
            drawCentered(title, place[i].x, place[i].y + 20, 12, theme.muted);
        }
        if (isHover(sf::FloatRect(place[i].x - radius, place[i].y - radius, 2 * radius, 2 * radius)))
            hovered = item.docId;
    }
    if (size == 0)
        drawText(takenCount == 0 ? "Nothing was found for this search, so the heap is empty." : "The heap is empty. Every result has been taken out.",
                 VIEW_X, VIEW_Y + 20, 15, theme.muted);

    // The same heap as it is really stored: an array
    const int CELLS = 14;
    float arrayY = PANEL_Y + PANEL_H - 56;
    drawText("Stored in an array" + string(size > CELLS ? " (first 14)" : "") + ":", VIEW_X, arrayY - 22, 13, theme.muted);
    for (int i = 0; i < CELLS; i++) {
        sf::FloatRect cell(VIEW_X + i * 40, arrayY, 38, 26);
        drawCard(cell, i < size ? theme.hover : theme.card, theme.border, 4);
        if (i < size)
            drawCentered(to_string(heap.getItem(i).score), cell.left + 19, arrayY + 3, 14, theme.text, true);
        drawCentered(to_string(i), cell.left + 19, arrayY + 27, 11, theme.muted);
    }

    // Items in the order they came out
    float listX = VIEW_X + TREE_W + 20;
    float listW = VIEW_W - TREE_W - 20;
    drawCard(sf::FloatRect(listX, VIEW_Y, listW, VIEW_H), theme.card, theme.border);
    drawText("Taken out, best first", listX + 12, VIEW_Y + 10, 15, theme.text, true);
    if (takenCount == 0)
        drawText("Nothing yet", listX + 12, VIEW_Y + 38, 14, theme.muted);
    const int ROWS = 15;
    int start = takenCount > ROWS ? takenCount - ROWS : 0;      // the newest ones
    for (int i = start; i < takenCount; i++) {
        string line = to_string(i + 1) + ".  " + engine.getDocument(taken[i].docId).title;
        float lineY = VIEW_Y + 38 + (i - start) * 24;
        string score = to_string(taken[i].score);
        drawText(fitText(line, 13, listW - 60), listX + 12, lineY, 13, theme.text);
        drawText(score, listX + listW - 12 - textWidth(score, 13, true), lineY, 13, theme.good, true);
    }

    string info = "Every parent is bigger than its children, so the best result is always at the top.";
    if (size > MAX_DRAWN)
        info = to_string(size) + " results. The first 31 are drawn. The best one is always at the top.";
    drawInfo("Heap for the search \"" + shownQuery + "\"", info, VIEW_W - 250);
    if (button(sf::FloatRect(VIEW_X + VIEW_W - 236, PANEL_Y + 60, 130, 34), "Take out best", GREEN)) {
        HeapItem best;
        if (heap.deleteRoot(best)) {
            taken[takenCount++] = best;
            status = "Took out \"" + engine.getDocument(best.docId).title + "\". The last item moved to the root, then heapify down.";
        }
        else
            status = "The heap is empty. Click \"Start again\".";
    }
    if (button(sf::FloatRect(VIEW_X + VIEW_W - 98, PANEL_Y + 60, 98, 34), "Start again", GREY))
        refillHeap();

    if (hovered != -1)
        drawTooltip(engine.getDocument(hovered).title);
}

// ---------- Hash table ----------

void App::drawHashTab() {
    // 1. A map of all slots: one small square for every slot
    const int COLUMNS = 72;
    const float CELL = 11;
    sf::VertexArray squares(sf::Quads);
    int hoveredSlot = -1;
    for (int i = 0; i < TABLE_SIZE; i++) {
        int words = 0;
        for (WordNode* w = engine.getChain(i); w != NULL && words < 3; w = w->next)
            words++;
        float x = VIEW_X + (i % COLUMNS) * CELL;
        float y = VIEW_Y + (i / COLUMNS) * CELL;
        squares.append(sf::Vertex(sf::Vector2f(x, y), theme.slots[words]));
        squares.append(sf::Vertex(sf::Vector2f(x + CELL - 2, y), theme.slots[words]));
        squares.append(sf::Vertex(sf::Vector2f(x + CELL - 2, y + CELL - 2), theme.slots[words]));
        squares.append(sf::Vertex(sf::Vector2f(x, y + CELL - 2), theme.slots[words]));

        sf::FloatRect area(x, y, CELL, CELL);
        if (isHover(area))
            hoveredSlot = i;
        if (isClicked(area))
            selectedSlot = i;
    }
    window.draw(squares);
    const sf::Color ORANGE(244, 114, 48);
    drawCircle(VIEW_X + (selectedSlot % COLUMNS) * CELL + 4.5f, VIEW_Y + (selectedSlot / COLUMNS) * CELL + 4.5f, 8,
               sf::Color::Transparent, ORANGE);

    float y = VIEW_Y + 15 * CELL + 6;
    string meaning[4] = { "empty slot", "1 word", "2 words", "3 or more words" };
    float x = VIEW_X;
    for (int i = 0; i < 4; i++) {
        drawRect(sf::FloatRect(x, y + 4, 10, 10), theme.slots[i], theme.slots[i]);
        drawText(meaning[i], x + 16, y, 13, theme.muted);
        x += 40 + textWidth(meaning[i], 13);
    }

    // 2. Buttons for the words of the search
    x = VIEW_X + VIEW_W;
    for (int i = shownWordCount < 4 ? shownWordCount - 1 : 3; i >= 0; i--) {
        string label = fitText(shownWords[i], 15, 110, true);
        float w = textWidth(label, 15, true) + 24;
        x -= w + 8;
        if (button(sf::FloatRect(x + 8, PANEL_Y + 60, w, 34), label, PURPLE))
            selectedSlot = engine.getSlot(shownWords[i]);
    }

    // 3. What is inside the chosen slot
    int words = 0;
    for (WordNode* w = engine.getChain(selectedSlot); w != NULL; w = w->next)
        words++;
    y += 30;
    string text = "Slot " + to_string(selectedSlot) + ": ";
    if (words == 0)
        text += "empty";
    else if (words == 1)
        text += "1 word, no collision";
    else
        text += to_string(words) + " words share this slot (collision), so they are chained";
    drawText(text, VIEW_X, y, 16, theme.text, true);
    y += 32;

    const int MAX_ROWS = 4;
    int row = 0;
    for (WordNode* w = engine.getChain(selectedSlot); w != NULL && row < MAX_ROWS; w = w->next) {
        bool searched = false;
        for (int i = 0; i < shownWordCount; i++) {
            if (shownWords[i] == w->word)
                searched = true;
        }
        if (row > 0)                        // the chain goes down
            drawLine(sf::Vector2f(VIEW_X + 60, y - 12), sf::Vector2f(VIEW_X + 60, y), 2, theme.muted);
        drawCard(sf::FloatRect(VIEW_X, y, 120, 32), searched ? PURPLE : theme.card, searched ? PURPLE : theme.border, 7);
        drawCentered(fitText(w->word, 14, 108, true), VIEW_X + 60, y + 6, 14, searched ? WHITE : theme.text, true);

        // Linked list of the documents that contain the word
        float nodeX = VIEW_X + 120;
        int shown = 0;
        for (ListNode* n = w->documents.getHead(); n != NULL && shown < 4; n = n->next) {
            drawArrow(nodeX + 2, nodeX + 22, y + 16, theme.muted);
            nodeX += 24;
            drawCard(sf::FloatRect(nodeX, y, 126, 32), theme.card, theme.border, 7);
            string times = " x" + to_string(n->value);
            string title = fitText(engine.getDocument(n->docId).title, 12, 112 - textWidth(times, 12, true));
            drawText(title, nodeX + 7, y + 8, 12, theme.text);
            drawText(times, nodeX + 119 - textWidth(times, 12, true), y + 8, 12, theme.good, true);
            nodeX += 126;
            shown++;
        }
        int more = w->documents.getSize() - shown;
        drawArrow(nodeX + 2, nodeX + 22, y + 16, theme.muted);
        drawText(more > 0 ? "+" + to_string(more) + " more" : "NULL", nodeX + 26, y + 7, 13, theme.muted);
        y += 44;
        row++;
    }

    string hashed = shownWords[0];          // the search word of the chosen slot
    for (int i = 0; i < shownWordCount; i++) {
        if (engine.getSlot(shownWords[i]) == selectedSlot)
            hashed = shownWords[i];
    }
    int collisions = engine.getCollisionCount();
    drawInfo("hash(\"" + hashed + "\") = " + to_string(engine.getSlot(hashed)),
             to_string(engine.getWordCount()) + " words in " + to_string(TABLE_SIZE) + " slots, "
             + to_string(collisions) + " collisions.  x2 = the word appears 2 times.", VIEW_W - (VIEW_X + VIEW_W - x) - 16);

    if (hoveredSlot != -1) {
        string inside = "Slot " + to_string(hoveredSlot) + ": ";
        if (engine.getChain(hoveredSlot) == NULL)
            inside += "empty";
        for (WordNode* w = engine.getChain(hoveredSlot); w != NULL; w = w->next)
            inside += w->word + (w->next != NULL ? ", " : "");
        drawTooltip(fitText(inside, 14, 400));
    }
}

// ---------- Speed ----------

// 3.456 -> "3.5 microseconds"
static string showTime(float microseconds) {
    int tenths = (int)(microseconds * 10 + 0.5f);
    return to_string(tenths / 10) + "." + to_string(tenths % 10) + " microseconds";
}

void App::drawSpeedTab() {
    drawInfo("Searching for \"" + shownQuery + "\" in two ways",
             "Both count the search words in all " + to_string(engine.getDocumentCount()) + " documents, and both get the same answer: "
             + to_string(wordsFound) + ".", VIEW_W - 140);
    if (button(sf::FloatRect(VIEW_X + VIEW_W - 128, PANEL_Y + 60, 128, 34), "Measure again", GREY))
        measureSpeed();

    float y = VIEW_Y + 14;
    if (hashTime > 0) {
        int times = (int)(readTime / hashTime + 0.5f);
        string big = to_string(times) + " times faster";
        drawText(big, VIEW_X, y, 38, theme.good, true);
        drawText("with the hash table", VIEW_X + textWidth(big, 38, true) + 14, y + 20, 18, theme.muted);
    }

    // Two bars with the same scale
    string names[2] = { "Hash table", "Reading every document (linear search)" };
    string notes[2] = {
        to_string(shownWordCount) + (shownWordCount == 1 ? " word looked up, then only its linked list" : " words looked up, then only their linked lists"),
        to_string(wordsRead) + " words read, one by one"
    };
    float values[2] = { hashTime, readTime };
    sf::Color colors[2] = { theme.good, theme.muted };
    float longest = readTime > hashTime ? readTime : hashTime;
    y += 80;
    for (int i = 0; i < 2; i++) {
        drawText(names[i], VIEW_X, y, 17, theme.text, true);
        float w = longest > 0 ? values[i] / longest * 580 : 0;
        if (w < 3)
            w = 3;                          // still visible
        drawCard(sf::FloatRect(VIEW_X, y + 30, w, 24), colors[i], colors[i], 4);
        drawText(showTime(values[i]), VIEW_X + w + 12, y + 31, 15, theme.text, true);
        drawText(notes[i], VIEW_X, y + 60, 14, theme.muted);
        y += 106;
    }

    drawCard(sf::FloatRect(VIEW_X, y + 4, VIEW_W, 76), theme.card, theme.border);
    drawText("Why?", VIEW_X + 16, y + 13, 15, theme.text, true);
    drawText("Reading is O(n): with twice as many documents it takes about twice as long.", VIEW_X + 70, y + 13, 15, theme.text);
    drawText("The hash table finds a word in O(1) on average, then it only follows that word's list.", VIEW_X + 70, y + 41, 15, theme.text);
}
