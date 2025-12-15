#pragma once
#include <iostream>
#include "raylib.h"
#include "../Other/Style.h"
#include <fstream>
#include <cmath>

struct NodeTree {
    NodeTree *parent;
    int key;
    NodeTree *left;
    NodeTree *right;
};

void CreateTree();

void PrintTree();

void InsertNode(NodeTree *root, int value);

int GetHeightTree(NodeTree *root);

void RightRotate(NodeTree *localRoot);

void LeftRotate(NodeTree *L);

void Balance(NodeTree *node);

int GetAmountLeaves(NodeTree *node, int level, int currentLevel);

void DeleteTree(NodeTree *root);

void DeleteTree();
