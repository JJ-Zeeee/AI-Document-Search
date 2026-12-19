#pragma once
#include <string>
using namespace std;

// BINARY SEARCH TREE of document titles
// Smaller title -> left, bigger title -> right (alphabetical order).
// Inorder traversal (Left, Root, Right) gives the titles from A to Z.
// Titles are stored in lowercase so that "Deep" and "deep" are the same.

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

class BST {
private:
    TreeNode* root;

    TreeNode* insert(TreeNode* node, const string& title, int docId);
    TreeNode* deleteNode(TreeNode* node, const string& title);
    int search(TreeNode* node, const string& title);
    void inorder(TreeNode* node, int result[], int& count, int maxResults);
    void prefixSearch(TreeNode* node, const string& prefix, int result[], int& count, int maxResults);
    void deleteTree(TreeNode* node);
    int height(TreeNode* node);

    BST(const BST&);
    BST& operator=(const BST&);

public:
    BST();
    ~BST();

    void insert(const string& title, int docId);    // average O(log n), worst O(n)
    void remove(const string& title);               // average O(log n), worst O(n)
    int search(const string& title);                // docId, or -1 if not found

    // These fill result[] with document ids in A-Z order and return how many
    int getSorted(int result[], int maxResults);                            // O(n)
    int startsWith(const string& prefix, int result[], int maxResults);

    int getHeight() { return height(root); }
    void clear();
};
