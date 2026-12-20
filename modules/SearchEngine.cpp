#include "SearchEngine.h"
#include <fstream>
#include "TextUtils.h"

// Starts with no documents
SearchEngine::SearchEngine() {
    documentCount = 0;
}

// Finds an empty place for a new document, -1 if full
int SearchEngine::findFreeSlot() {
    for (int i = 0; i < MAX_DOCUMENTS; i++) {
        if (!documents[i].used)
            return i;
    }
    return -1;
}

// Checks if a document is there
bool SearchEngine::exists(int docId) {
    return docId >= 0 && docId < MAX_DOCUMENTS && documents[docId].used;
}

// Saves a document in the array and indexes it
void SearchEngine::storeDocument(int docId, const string& title, const string& topic, const string& content) {
    documents[docId].title = title;
    documents[docId].topic = topic.empty() ? "General" : topic;
    documents[docId].content = content;
    documents[docId].used = true;
    documentCount++;
    indexDocument(docId);
}

// Puts a document in the BST, hash table and graph
void SearchEngine::indexDocument(int docId) {
    titleTree.insert(toLowerCase(documents[docId].title), docId);

    int shared[MAX_DOCUMENTS];
    for (int i = 0; i < MAX_DOCUMENTS; i++)
        shared[i] = 0;

    string text = documents[docId].title + " " + documents[docId].topic + " " + documents[docId].content;
    string word;
    int pos = 0;
    while (nextWord(text, pos, word)) {
        bool firstTime = wordIndex.insert(word, docId);
        if (!firstTime)
            continue;

        // Every other document in this word's list shares the word with us
        ListNode* entry = wordIndex.search(word)->getHead();
        while (entry != NULL) {
            if (entry->docId != docId)
                shared[entry->docId]++;
            entry = entry->next;
        }
    }

    // Connect documents that share enough words
    for (int i = 0; i < MAX_DOCUMENTS; i++) {
        if (shared[i] >= MIN_SHARED_WORDS)
            similarity.addEdge(docId, i, shared[i]);
    }
}

// Checks a new document, then adds and saves it
bool SearchEngine::addDocument(string title, string topic, string content, string& message) {
    title = trim(title);
    topic = trim(topic);
    content = trim(content);

    if (title.empty() || content.empty()) {
        message = "Title and content cannot be empty.";
        return false;
    }
    if (titleTree.search(toLowerCase(title)) != -1) {
        message = "A document with this title already exists.";
        return false;
    }
    int docId = findFreeSlot();
    if (docId == -1) {
        message = "The library is full.";
        return false;
    }

    storeDocument(docId, title, topic, content);

    if (saveToFile())
        message = "Added \"" + title + "\".";
    else
        message = "Added, but the file could not be saved.";
    return true;
}

// Deletes a document from all the structures and the file
bool SearchEngine::deleteDocument(int docId, string& message) {
    if (!exists(docId)) {
        message = "Document not found.";
        return false;
    }

    string title = documents[docId].title;
    string text = title + " " + documents[docId].topic + " " + documents[docId].content;
    string word;
    int pos = 0;
    while (nextWord(text, pos, word))
        wordIndex.remove(word, docId);

    titleTree.remove(toLowerCase(title));
    similarity.removeVertex(docId);
    documents[docId] = Document();
    documentCount--;

    if (saveToFile())
        message = "Deleted \"" + title + "\".";
    else
        message = "Deleted, but the file could not be saved.";
    return true;
}

// Cleans the search words and removes repeated ones
int SearchEngine::getQueryWords(const string& query, string words[], int maxWords) {
    int count = 0;
    int pos = 0;
    string word;
    while (count < maxWords && nextWord(query, pos, word)) {
        bool repeated = false;
        for (int i = 0; i < count; i++) {
            if (words[i] == word)
                repeated = true;
        }
        if (!repeated) {
            words[count] = word;
            count++;
        }
    }
    return count;
}

// Checks if a word is in the title
bool SearchEngine::isInTitle(const string& word, int docId) {
    string titleWord;
    int pos = 0;
    while (nextWord(documents[docId].title, pos, titleWord)) {
        if (titleWord == word)
            return true;
    }
    return false;
}

// score = how many times the query words appear + bonus if a word is in the title
void SearchEngine::fillHeap(const string& query, MaxHeap& heap) {
    int scores[MAX_DOCUMENTS];
    for (int i = 0; i < MAX_DOCUMENTS; i++)
        scores[i] = 0;

    string words[MAX_QUERY_WORDS];
    int wordCount = getQueryWords(query, words, MAX_QUERY_WORDS);
    for (int i = 0; i < wordCount; i++) {
        LinkedList* list = wordIndex.search(words[i]);
        if (list == NULL)
            continue;

        ListNode* entry = list->getHead();
        while (entry != NULL) {
            scores[entry->docId] += entry->value;
            if (isInTitle(words[i], entry->docId))
                scores[entry->docId] += TITLE_BONUS;
            entry = entry->next;
        }
    }

    // Put every document that has a score in the heap
    for (int i = 0; i < MAX_DOCUMENTS; i++) {
        if (scores[i] > 0)
            heap.insert(i, scores[i]);
    }
}

// Takes the results out of the heap, best score first
int SearchEngine::search(const string& query, SearchResult results[], int maxResults) {
    MaxHeap heap;
    fillHeap(query, heap);

    int count = 0;
    HeapItem best;
    while (count < maxResults && heap.deleteRoot(best)) {
        results[count].docId = best.docId;
        results[count].score = best.score;
        results[count].level = 0;
        count++;
    }
    return count;
}

// Shows how the score of a result was made
int SearchEngine::explainScore(const string& query, int docId, WordMatch matches[], int maxMatches) {
    string words[MAX_QUERY_WORDS];
    int wordCount = getQueryWords(query, words, MAX_QUERY_WORDS);
    int count = 0;
    for (int i = 0; i < wordCount && count < maxMatches; i++) {
        LinkedList* list = wordIndex.search(words[i]);
        if (list == NULL)
            continue;
        ListNode* entry = list->search(docId);
        if (entry == NULL)
            continue;
        matches[count].word = words[i];
        matches[count].count = entry->value;
        matches[count].inTitle = isInTitle(words[i], docId);
        count++;
    }
    return count;
}

// Fast way: counts the words using the hash table
int SearchEngine::countWithHashTable(const string& query) {
    string words[MAX_QUERY_WORDS];
    int wordCount = getQueryWords(query, words, MAX_QUERY_WORDS);
    int total = 0;
    for (int i = 0; i < wordCount; i++) {
        LinkedList* list = wordIndex.search(words[i]);
        if (list == NULL)
            continue;
        ListNode* entry = list->getHead();
        while (entry != NULL) {
            total += entry->value;
            entry = entry->next;
        }
    }
    return total;
}

// Slow way: counts the words by reading every document
int SearchEngine::countByReading(const string& query, int& wordsRead) {
    string words[MAX_QUERY_WORDS];
    int wordCount = getQueryWords(query, words, MAX_QUERY_WORDS);
    int total = 0;
    wordsRead = 0;

    for (int d = 0; d < MAX_DOCUMENTS; d++) {
        if (!documents[d].used)
            continue;
        string text = documents[d].title + " " + documents[d].topic + " " + documents[d].content;
        string word;
        int pos = 0;
        while (nextRawWord(text, pos, word)) {
            wordsRead++;
            removePlural(word);
            for (int i = 0; i < wordCount; i++) {
                if (words[i] == word)
                    total++;
            }
        }
    }
    return total;
}

// Gives the search path of a title in the BST
int SearchEngine::getTreePath(int docId, int path[], int maxResults) {
    if (!exists(docId))
        return 0;
    return titleTree.getPath(toLowerCase(documents[docId].title), path, maxResults);
}

// Finds similar documents using BFS, 2 levels deep
int SearchEngine::recommend(int docId, SearchResult results[], int maxResults) {
    if (!exists(docId))
        return 0;
    if (maxResults > MAX_DOCUMENTS)
        maxResults = MAX_DOCUMENTS;

    int ids[MAX_DOCUMENTS];
    int levels[MAX_DOCUMENTS];
    int count = similarity.BFS(docId, 2, ids, levels, maxResults);
    for (int i = 0; i < count; i++) {
        results[i].docId = ids[i];
        results[i].level = levels[i];
        results[i].score = similarity.getWeight(docId, ids[i]);
    }
    return count;
}

// Gives titles from A to Z, or only the ones that match the typed letters
int SearchEngine::getTitles(const string& prefix, int result[], int maxResults) {
    string cleanPrefix = toLowerCase(trim(prefix));
    if (cleanPrefix.empty())
        return titleTree.getSorted(result, maxResults);
    return titleTree.startsWith(cleanPrefix, result, maxResults);
}

// Empties all the structures
void SearchEngine::clearAll() {
    wordIndex.clear();
    titleTree.clear();
    similarity.clear();
    for (int i = 0; i < MAX_DOCUMENTS; i++)
        documents[i] = Document();
    documentCount = 0;
}

// File format, repeated for every document:
//   TITLE: ...
//   TOPIC: ...
//   CONTENT: ...   (may continue on the next lines)
//   END
bool SearchEngine::loadFromFile(const string& path, string& message) {
    ifstream file(path);
    if (!file) {
        message = "Could not open " + path;
        return false;
    }

    clearAll();
    filePath = path;

    string line, title, topic, content;
    int skipped = 0;
    while (getline(file, line)) {
        line = trim(line);
        if (line.substr(0, 6) == "TITLE:") {
            title = trim(line.substr(6));
            topic = "";
            content = "";
        }
        else if (line.substr(0, 6) == "TOPIC:")
            topic = trim(line.substr(6));
        else if (line.substr(0, 8) == "CONTENT:")
            content = trim(line.substr(8));
        else if (line == "END") {
            int docId = findFreeSlot();
            bool valid = !title.empty() && !content.empty() && docId != -1
                         && titleTree.search(toLowerCase(title)) == -1;
            if (valid)
                storeDocument(docId, title, topic, content);
            else
                skipped++;
            title = "";
            content = "";
        }
        else if (!line.empty())
            content += " " + line;
    }

    message = "Loaded " + to_string(documentCount) + " documents.";
    if (skipped > 0)
        message += " Skipped " + to_string(skipped) + " (empty, repeated title, or library full).";
    return true;
}

// Saved in docId order and NOT in A-Z order. If titles were loaded back in sorted
// order, every title would go to the right and the BST would become a straight line.
bool SearchEngine::saveToFile() {
    ofstream file(filePath);
    if (!file)
        return false;

    for (int i = 0; i < MAX_DOCUMENTS; i++) {
        if (!documents[i].used)
            continue;
        file << "TITLE: " << documents[i].title << "\n";
        file << "TOPIC: " << documents[i].topic << "\n";
        file << "CONTENT: " << documents[i].content << "\n";
        file << "END\n\n";
    }
    file.close();
    return !file.fail();
}
