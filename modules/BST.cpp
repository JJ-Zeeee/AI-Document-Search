#include "BST.h"

BST::BST() {
    root = NULL;
}

BST::~BST() {
    clear();
}

TreeNode* BST::insert(TreeNode* node, const string& title, int docId) {
    if (node == NULL)
        return new TreeNode(title, docId);

    if (title < node->title)
        node->left = insert(node->left, title, docId);
    else if (title > node->title)
        node->right = insert(node->right, title, docId);

    return node;        // same title: nothing is added
}

void BST::insert(const string& title, int docId) {
    root = insert(root, title, docId);
}

int BST::search(TreeNode* node, const string& title) {
    if (node == NULL)
        return -1;
    if (node->title == title)
        return node->docId;
    if (title < node->title)
        return search(node->left, title);
    return search(node->right, title);
}

int BST::search(const string& title) {
    return search(root, title);
}

TreeNode* BST::deleteNode(TreeNode* node, const string& title) {
    if (node == NULL)
        return NULL;

    if (title < node->title)
        node->left = deleteNode(node->left, title);
    else if (title > node->title)
        node->right = deleteNode(node->right, title);
    else {
        // No child, or only a right child
        if (node->left == NULL) {
            TreeNode* temp = node->right;
            delete node;
            return temp;
        }
        // Only a left child
        if (node->right == NULL) {
            TreeNode* temp = node->left;
            delete node;
            return temp;
        }
        // Two children: copy the inorder successor (smallest on the right side)
        TreeNode* successor = node->right;
        while (successor->left != NULL)
            successor = successor->left;

        string successorTitle = successor->title;
        node->docId = successor->docId;
        node->right = deleteNode(node->right, successorTitle);
        node->title = successorTitle;
    }
    return node;
}

void BST::remove(const string& title) {
    root = deleteNode(root, title);
}

void BST::inorder(TreeNode* node, int result[], int& count, int maxResults) {
    if (node == NULL)
        return;
    inorder(node->left, result, count, maxResults);
    if (count < maxResults) {
        result[count] = node->docId;
        count++;
    }
    inorder(node->right, result, count, maxResults);
}

int BST::getSorted(int result[], int maxResults) {
    int count = 0;
    inorder(root, result, count, maxResults);
    return count;
}

// Inorder traversal that skips the sides that cannot contain the prefix
void BST::prefixSearch(TreeNode* node, const string& prefix, int result[], int& count, int maxResults) {
    if (node == NULL)
        return;

    string start = node->title.substr(0, prefix.length());

    if (start >= prefix)
        prefixSearch(node->left, prefix, result, count, maxResults);
    if (start == prefix && count < maxResults) {
        result[count] = node->docId;
        count++;
    }
    if (start <= prefix)
        prefixSearch(node->right, prefix, result, count, maxResults);
}

int BST::startsWith(const string& prefix, int result[], int maxResults) {
    int count = 0;
    prefixSearch(root, prefix, result, count, maxResults);
    return count;
}

// Inorder traversal again: the visiting order is the column of the node
void BST::findPositions(TreeNode* node, int parentId, int level, TreePosition result[], int& count, int maxResults) {
    if (node == NULL)
        return;
    findPositions(node->left, node->docId, level + 1, result, count, maxResults);
    if (count < maxResults) {
        result[count].docId = node->docId;
        result[count].parentId = parentId;
        result[count].level = level;
        result[count].column = count;
        count++;
    }
    findPositions(node->right, node->docId, level + 1, result, count, maxResults);
}

int BST::getPositions(TreePosition result[], int maxResults) {
    int count = 0;
    findPositions(root, -1, 0, result, count, maxResults);
    return count;
}

// Same steps as search, but it writes down every node on the way
int BST::getPath(const string& title, int path[], int maxResults) {
    int count = 0;
    TreeNode* current = root;
    while (current != NULL && count < maxResults) {
        path[count] = current->docId;
        count++;
        if (title == current->title)
            break;
        if (title < current->title)
            current = current->left;
        else
            current = current->right;
    }
    return count;
}

int BST::height(TreeNode* node) {
    if (node == NULL)
        return -1;
    int leftHeight = height(node->left);
    int rightHeight = height(node->right);
    if (leftHeight > rightHeight)
        return leftHeight + 1;
    return rightHeight + 1;
}

// Postorder: delete both children first, then the parent
void BST::deleteTree(TreeNode* node) {
    if (node == NULL)
        return;
    deleteTree(node->left);
    deleteTree(node->right);
    delete node;
}

void BST::clear() {
    deleteTree(root);
    root = NULL;
}
