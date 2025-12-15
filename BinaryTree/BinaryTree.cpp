#include "BinaryTree.h"

int sideLastInsert = 0;
int radiusCircle = 15;
Vector2 distanceBetweenNodes{50, 100};
int startYDraw = 150;
NodeTree *mainRoot;

NodeTree *UpdateMainRoot(NodeTree *root) {
    while (root->parent != nullptr) {
        root = root->parent;
    }
    mainRoot = root;
    return root;
}

void PrintTree(Vector2 currentPosition, NodeTree *node, int level) {
    if (node->left != nullptr) {
        int maxAmountLeaves = 1;
        for (int i = 1;; i++) {
            int amountLeaves = GetAmountLeaves(node->left, i, 1);
            if (amountLeaves == 0) {
                break;
            }
            if (maxAmountLeaves < amountLeaves) {
                maxAmountLeaves = amountLeaves;
            }
        }
        int distanceX = maxAmountLeaves * radiusCircle * 2 + (maxAmountLeaves - 1) * distanceBetweenNodes.x;
        Vector2 newPosition{currentPosition.x - distanceX, static_cast<float>(level) * distanceBetweenNodes.y};
        DrawCircle(newPosition.x, newPosition.y, radiusCircle, textColor);
        DrawCenterText(std::to_string(node->left->key).c_str(), 18, newPosition, backgroundColor);
        DrawLineArrow(currentPosition, newPosition, 2, textColor, 12, radiusCircle);
        PrintTree(newPosition, node->left, level + 1);
    }
    if (node->right != nullptr) {
        int maxAmountLeaves = 1;
        for (int i = 1;; i++) {
            int amountLeaves = GetAmountLeaves(node->right, i, 1);
            if (maxAmountLeaves < amountLeaves) {
                maxAmountLeaves = amountLeaves;
            }
            if (amountLeaves == 0) {
                break;
            }
        }
        int distanceX = maxAmountLeaves * radiusCircle * 2 + (maxAmountLeaves - 1) * distanceBetweenNodes.x;
        Vector2 newPosition{currentPosition.x + distanceX, static_cast<float>(level) * distanceBetweenNodes.y};
        DrawCircle(newPosition.x, newPosition.y, radiusCircle, textColor);
        DrawCenterText(std::to_string(node->right->key).c_str(), 18, newPosition, backgroundColor);
        DrawLineArrow(currentPosition, newPosition, 2, textColor, 12, radiusCircle);
        PrintTree(newPosition, node->right, level + 1);
    }
}

void PrintTree() {
    Vector2 startPositionNode{950, static_cast<float>(startYDraw)};
    DrawCircle(startPositionNode.x, startPositionNode.y, radiusCircle, textColor);
    DrawCenterText(std::to_string(mainRoot->key).c_str(), 18, startPositionNode, backgroundColor);
    PrintTree(startPositionNode, mainRoot, 2);
}

void CreateTree() {
    std::ifstream in("../tree");
    NodeTree *root = new NodeTree{nullptr, 0, nullptr, nullptr};
    mainRoot = root;
    int temp;
    in >> temp;
    root->key = temp;
    if (in.is_open()) {
        int value;
        while (in >> value) {
            InsertNode(root, value);
            root = UpdateMainRoot(root);
        }
    }
    in.close();
}

void InsertNode(NodeTree *root, int value) {
    NodeTree *currentNode = root;
    NodeTree *parentNode;
    int lastSide = 0;
    while (true) {
        if (currentNode == nullptr) {
            currentNode = new NodeTree{parentNode, 0, nullptr, nullptr};
            if (currentNode->parent != nullptr) {
                if (lastSide == 0) {
                    currentNode->parent->left = currentNode;
                    sideLastInsert = 0;
                } else {
                    currentNode->parent->right = currentNode;
                    sideLastInsert = 1;
                }
            }
            currentNode->key = value;
            break;
        }
        if (value < currentNode->key) {
            parentNode = currentNode;
            currentNode = currentNode->left;
            lastSide = 0;
        } else {
            parentNode = currentNode;
            currentNode = currentNode->right;
            lastSide = 1;
        }
    }
    Balance(currentNode);
}

int GetHeightTree(NodeTree *root) {
    if (root == nullptr) {
        return 0;
    }
    int leftHeight = 0;
    int rightHeight = 0;
    if (root->left == nullptr) {
        leftHeight = 0;
    } else {
        leftHeight = GetHeightTree(root->left);
    }
    if (root->right == nullptr) {
        rightHeight = 0;
    } else {
        rightHeight = GetHeightTree(root->right);
    }
    return (leftHeight >= rightHeight ? leftHeight : rightHeight) + 1;
}

void RightRotate(NodeTree *L) {
    if (L == nullptr) {
        return;
    }
    if (L->left == nullptr) {
        return;
    }
    NodeTree *M = L->parent;
    NodeTree *N = L->left;
    NodeTree *P = N->right;
    if (M != nullptr) {
        if (M->left == L) {
            M->left = N;
        } else {
            M->right = N;
        }
    }
    if (P != nullptr) {
        P->parent = L;
    }
    L->parent = N;
    if (P != nullptr) {
        L->left = P;
    } else {
        L->left = nullptr;
    }
    N->parent = M;
    N->right = L;
}

void LeftRotate(NodeTree *L) {
    if (L == nullptr) {
        return;
    }
    if (L->right == nullptr) {
        return;
    }
    NodeTree *M = L->parent;
    NodeTree *N = L->right;
    NodeTree *P = N->left;
    if (M != nullptr) {
        if (M->left == L) {
            M->left = N;
        } else {
            M->right = N;
        }
    }
    if (P != nullptr) {
        P->parent = L;
    }
    L->parent = N;
    if (P != nullptr) {
        L->right = P;
    } else {
        L->right = nullptr;
    }
    N->parent = M;
    N->left = L;
}

void Balance(NodeTree *node) {
    int leftHeight = GetHeightTree(node->left);
    int rightHeight = GetHeightTree(node->right);
    int difference = leftHeight - rightHeight;
    if (difference > 1) {
        // Левое дерево больше
        if (sideLastInsert == 0) {
            RightRotate(node);
        } else {
            LeftRotate(node->left);
            RightRotate(node);
        }
    } else if (difference < -1) {
        // Правое дерево больше.
        if (sideLastInsert == 1) {
            LeftRotate(node);
        } else {
            RightRotate(node->right);
            LeftRotate(node);
        }
    }
    if (node->parent != nullptr) {
        Balance(node->parent);
    }
}

int GetAmountLeaves(NodeTree *node, int level, int currentLevel) {
    if (node == nullptr) {
        return 0;
    }
    if (currentLevel == level) {
        return 1;
    }
    if (currentLevel > level) {
        return 0;
    }
    return GetAmountLeaves(node->left, level, currentLevel + 1) +
           GetAmountLeaves(node->right, level, currentLevel + 1);
}

void DeleteTree(NodeTree *root) {
    if (root->left != nullptr) {
        DeleteTree(root->left);
    }
    if (root->right != nullptr) {
        DeleteTree(root->right);
    }
    delete root;
}

void DeleteTree() {
    if (mainRoot->left != nullptr) {
        DeleteTree(mainRoot->left);
    }
    if (mainRoot->right != nullptr) {
        DeleteTree(mainRoot->right);
    }
    delete mainRoot;
}
