#pragma once
#include <string>
using namespace std;

// BINARY SEARCH TREE of document titles

// One node of the tree
class TreeNode {
public:
    string title;
    int docId;
    TreeNode* left;
    TreeNode* right;

    TreeNode(string t, int id) {
        title = t;
        docId = id;
        left = NULL;
        right = NULL;
    }
};

// Place of a node in the drawing
class TreePosition {
public:
    int docId;
    int parentId;       // -1 for the root
    int level;
    int column;
};

class BST {
private:
    TreeNode* root;

    TreeNode* insert(TreeNode* node, const string& title, int docId);
    TreeNode* deleteNode(TreeNode* node, const string& title);
    int search(TreeNode* node, const string& title);
    void inorder(TreeNode* node, int result[], int& count, int maxResults);
    void prefixSearch(TreeNode* node, const string& prefix, int result[], int& count, int maxResults);
    void findPositions(TreeNode* node, int parentId, int level, TreePosition result[], int& count, int maxResults);
    void deleteTree(TreeNode* node);
    int height(TreeNode* node);

    BST(const BST&);
    BST& operator=(const BST&);

public:
    BST();
    ~BST();

    void insert(const string& title, int docId);
    void remove(const string& title);
    int search(const string& title);                // docId, or -1 if not found

    int getSorted(int result[], int maxResults);
    int startsWith(const string& prefix, int result[], int maxResults);

    int getPositions(TreePosition result[], int maxResults);
    int getPath(const string& title, int path[], int maxResults);

    int getHeight() { return height(root); }
    void clear();
};
