#include "SearchEngine.h"
#include <fstream>
#include "MaxHeap.h"
#include "TextUtils.h"

SearchEngine::SearchEngine() {
    documentCount = 0;
}

int SearchEngine::findFreeSlot() {
    for (int i = 0; i < MAX_DOCUMENTS; i++) {
        if (!documents[i].used)
            return i;
    }
    return -1;
}

bool SearchEngine::exists(int docId) {
    return docId >= 0 && docId < MAX_DOCUMENTS && documents[docId].used;
}

void SearchEngine::storeDocument(int docId, const string& title, const string& topic, const string& content) {
    documents[docId].title = title;
    documents[docId].topic = topic.empty() ? "General" : topic;
    documents[docId].content = content;
    documents[docId].used = true;
    documentCount++;
    indexDocument(docId);
}

// Puts one document into the hash table, the BST and the graph
void SearchEngine::indexDocument(int docId) {
    titleTree.insert(toLowerCase(documents[docId].title), docId);

    int shared[MAX_DOCUMENTS];          // shared[i] = keywords in common with document i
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

    for (int i = 0; i < MAX_DOCUMENTS; i++) {
        if (shared[i] >= MIN_SHARED_WORDS)
            similarity.addEdge(docId, i, shared[i]);
    }
}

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

// score = how many times the query words appear + bonus if a word is in the title
int SearchEngine::search(const string& query, SearchResult results[], int maxResults) {
    int scores[MAX_DOCUMENTS];
    for (int i = 0; i < MAX_DOCUMENTS; i++)
        scores[i] = 0;

    // Step 1: the hash table finds the documents of every query word
    string word;
    string alreadyUsed = " ";           // so that "data data" is not counted twice
    int pos = 0;
    while (nextWord(query, pos, word)) {
        if (alreadyUsed.find(" " + word + " ") != string::npos)
            continue;
        alreadyUsed += word + " ";

        LinkedList* list = wordIndex.search(word);
        if (list == NULL)
            continue;

        ListNode* entry = list->getHead();
        while (entry != NULL) {
            scores[entry->docId] += entry->value;

            string titleWord;
            int titlePos = 0;
            while (nextWord(documents[entry->docId].title, titlePos, titleWord)) {
                if (titleWord == word) {
                    scores[entry->docId] += TITLE_BONUS;
                    break;
                }
            }
            entry = entry->next;
        }
    }

    // Step 2: the max heap gives them back with the best score first
    MaxHeap heap;
    for (int i = 0; i < MAX_DOCUMENTS; i++) {
        if (scores[i] > 0)
            heap.insert(i, scores[i]);
    }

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

// BFS visits the most similar documents first, then the documents similar to those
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

int SearchEngine::getTitles(const string& prefix, int result[], int maxResults) {
    string cleanPrefix = toLowerCase(trim(prefix));
    if (cleanPrefix.empty())
        return titleTree.getSorted(result, maxResults);
    return titleTree.startsWith(cleanPrefix, result, maxResults);
}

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
