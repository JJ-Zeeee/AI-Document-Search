# AI-Powered Intelligent Search and Recommendation System

Our project is a small search engine for documents. The user types some words and the program shows the documents that match best. When the user opens a document, similar documents are also shown beside it. We made it in C++ with an SFML window, and we wrote all the data structures ourselves without STL containers.

Data Structures Semester Project, BS AI (Fall 2025 Batch), 3rd Semester, Section A, Air University, Fall 2026

![Document with recommendations](docs/screenshots/document.png)

## Features

- Search inside the full text of all documents, with the best match first
- "You may also like" shows up to 5 similar documents
- All titles from A to Z, with suggestions while typing
- Add and delete documents in the window. The changes are saved in a file.
- "Why?" line that shows how the score of each result was made
- Search words are highlighted inside the document
- "How it works" screen that draws the graph, tree, heap and hash table
- Speed test that compares the hash table with reading every document
- Reload button, for when the file was changed outside the program
- Home screen that shows the graph as moving stars. Click a star to open its document.
- Dark mode, light mode, and a window that can be resized or maximized
- 70 automatic tests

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

| Max heap | Light mode |
|---|---|
| ![Max heap](docs/screenshots/heap.png) | ![Light mode](docs/screenshots/light_mode.png) |

## DSA Concepts Used

| Structure | Type | What it does | Why we chose it |
|---|---|---|---|
| Linked list | Linear | Stores the documents that have a word | It can grow when needed |
| Hash table (with chaining) | Non-linear | Finds a word and its list of documents | It finds a word in O(1) on average |
| Binary search tree | Non-linear | Shows titles from A to Z and gives suggestions | Inorder traversal gives sorted titles |
| Max heap | Non-linear | Puts the search results in order | The highest score is always at the root |
| Weighted graph | Non-linear | Connects similar documents | BFS uses it to find similar documents |

We also used a small queue to help BFS.

## How It Works

1. When the program starts, it reads all the documents from the file.
2. The words go into the hash table and the titles go into the BST.
3. If two documents share 4 or more words, they are connected in the graph.
4. When the user searches, the hash table finds the documents for each word and the program gives them a score.
5. The max heap gives the result with the best score first.
6. When the user opens a document, BFS finds similar documents in the graph.

## Installation / How to Run

You need Windows and Visual Studio with "Desktop development with C++". SFML 2.5.1 is already in the `external/SFML` folder, so you do not have to install it.

1. Open `DSA_project.slnx` in Visual Studio.
2. Select **Debug** and **x64** at the top.
3. Press **Ctrl + F5**.

We used Visual Studio 2026. If you have an older version, right-click the project and choose *Retarget Projects* first.

To run the tests, build the project first. Then open a terminal in the project folder and type:

```
x64\Debug\DSA_project.exe --test
```

## Input Format

All documents are stored in the file `data/documents.txt`. Each document is written like this:

```
TITLE: Black Holes
TOPIC: Space
CONTENT: A black hole is a region of space where gravity is so strong ...
END
```

To search, the user just types some words, for example `neural network`.

## Output Format

These are the results for `neural network`:

```
1. Neural Networks Explained      Score 18
2. Computer Vision                Score 2
3. Natural Language Processing    Score 2
4. Black Holes                    Score 1
5. Graph Algorithms               Score 1
```

Score = how many times the words appear + 5 for each word that is in the title.

## Code Highlights

This hash function turns a word into a slot number in the hash table:

```cpp
int HashTable::hashFunction(const string& word) {
    int hash = 0;
    for (int i = 0; i < (int)word.length(); i++) {
        hash = (hash * 31 + (unsigned char)word[i]) % TABLE_SIZE;
    }
    return hash;
}
```

This loop takes the results out of the max heap, with the best score first:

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

- Use an AVL tree if there are thousands of documents, so the tree always stays balanced
- Give more weight to rare words, so the scoring becomes better (TF-IDF)
- Find words that have the same meaning, such as "car" and "automobile"
- Edit documents inside the program

## Group Members

- Zohaib Mazhar
- M. Ali Raza
- Mushaf Rehan
- Adan Ali
