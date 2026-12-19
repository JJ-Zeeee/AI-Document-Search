# AI-Powered Document Search and Recommendation System

A small search engine for documents, written in C++ with an SFML window. You search by words, get the best matches first, and see similar documents beside the one you open. All data structures are written by hand, without STL containers.

CS-216 Data Structures, Air University, Fall 2026

![Document with recommendations](docs/screenshots/document.png)

## Features

- Search inside the full text of all documents, best match first
- "You may also like": up to 5 similar documents
- A-Z list of titles, with suggestions while typing
- Add and delete documents inside the app, saved to a file
- Reload button for documents edited outside the app
- Home screen with live numbers from the data structures
- 63 automatic test checks

## Screenshots

| Search results | Home screen |
|---|---|
| ![Search results](docs/screenshots/results.png) | ![Home screen](docs/screenshots/home.png) |

## DSA Concepts Used

| Structure | Type | Used for |
|---|---|---|
| Linked list | Linear | Holds the documents that contain a word, and the neighbours in the graph |
| Hash table with chaining | Non-linear | Finds a word in O(1) on average |
| Binary search tree | Non-linear | Keeps titles in A-Z order and finds titles by their first letters |
| Max heap | Non-linear | Gives the results with the highest score first |
| Weighted graph with BFS | Non-linear | Connects similar documents for recommendations |

A small linked queue is also used as a helper for BFS.

## How It Works

1. Every word of every document goes into the hash table, with a linked list of the documents that contain it.
2. A search looks up each word and adds up the scores.
3. The max heap gives the results back with the best score first.
4. Documents that share at least 4 keywords are connected in the graph, and BFS uses these connections to recommend similar documents.

## Installation / How to Run

Needs Windows and Visual Studio with "Desktop development with C++". SFML 2.5.1 is already included in `external/SFML`.

1. Open `DSA_project.slnx` in Visual Studio.
2. Select **Debug** and **x64** at the top.
3. Press **Ctrl + F5**.

The project uses the Visual Studio 2026 toolset (v145). In an older version, right-click the project and choose *Retarget Projects* first.

To run the test cases, open a terminal in the project folder after building:

```
x64\Debug\DSA_project.exe --test
```

## Input Format

Documents are stored in `data/documents.txt`:

```
TITLE: Black Holes
TOPIC: Space
CONTENT: A black hole is a region of space where gravity is so strong ...
END
```

A search is just words, for example `neural network`.

## Output Format

Results for `neural network`:

```
1. Neural Networks Explained      Score 18
2. Computer Vision                Score 2
3. Natural Language Processing    Score 2
4. Black Holes                    Score 1
5. Graph Algorithms               Score 1
```

Score = how many times the words appear in the document, plus 5 for each word that is in the title.

## Code Highlights

The hash function turns a word into a position in the table:

```cpp
int HashTable::hashFunction(const string& word) {
    int hash = 0;
    for (int i = 0; i < (int)word.length(); i++) {
        hash = (hash * 31 + (unsigned char)word[i]) % TABLE_SIZE;
    }
    return hash;
}
```

The max heap gives the results back with the best score first:

```cpp
while (count < maxResults && heap.deleteRoot(best)) {
    results[count].docId = best.docId;
    results[count].score = best.score;
    results[count].level = 0;
    count++;
}
```

## Folder Structure

```
/src        main program, window (App) and test cases
/modules    data structures and the search engine
/data       the documents
/docs       project report and screenshots
/external   SFML library
```

## Future Improvements

- AVL tree instead of the BST, so it can never become skewed
- Better scoring that gives rare words more weight (TF-IDF)
- Understanding words with the same meaning, such as "car" and "automobile"
- Editing documents inside the app

## Group Members

- Zohaib Mazhar
- M. Ali Raza
- Mushaf Rehan
- Adan Ali
