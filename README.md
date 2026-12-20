# AI-Powered Intelligent Search and Recommendation System

A small search engine for documents, written in C++ with an SFML window. You search by words, get the best matches first, and see similar documents beside the one you open. All data structures are written by hand, without STL containers.

CS-216 Data Structures, Air University, Fall 2026

![Document with recommendations](docs/screenshots/document.png)

## Features

- Search inside the full text of all documents, best match first
- "Why this result?": every result shows how its score was made, and the search words are highlighted in the document
- "You may also like": up to 5 similar documents
- "How it works" screen that draws the real data structures:
  - the graph, with BFS moving step by step
  - the binary search tree, with the path of a search
  - the max heap, where the best result can be taken out one by one
  - the hash table, with all 1009 slots, collisions and linked lists
- Speed test: the hash table against reading every document
- Light and dark mode, and a window that can be resized or maximized
- A-Z list of titles, with suggestions while typing
- Add and delete documents inside the app, saved to a file
- Reload button for documents edited outside the app
- Home screen with live numbers from the data structures
- 70 automatic test checks

## Screenshots

| Search results | Home screen |
|---|---|
| ![Search results](docs/screenshots/results.png) | ![Home screen](docs/screenshots/home.png) |

| Graph and BFS | Binary search tree |
|---|---|
| ![Graph and BFS](docs/screenshots/graph.png) | ![Binary search tree](docs/screenshots/tree.png) |

| Hash table | Speed test |
|---|---|
| ![Hash table](docs/screenshots/hash_table.png) | ![Speed test](docs/screenshots/speed.png) |

| Max heap | Dark mode |
|---|---|
| ![Max heap](docs/screenshots/heap.png) | ![Dark mode](docs/screenshots/dark_mode.png) |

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
/src        main program, window (App), drawings of the structures (StructureView) and test cases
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
