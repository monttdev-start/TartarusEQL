#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define MAX_TABLE_COLS 100

typedef struct {
    uint64_t ID;
    unsigned char pivot_Data[MAX_TABLE_COLS][256];
} NodeRow;

typedef struct TreeNode {
    uint64_t PRIMARY_KEY;

    NodeRow *node;
    struct TreeNode *left;
    struct TreeNode *right;
} TreeNode;

TreeNode* createTreeNode(uint64_t primaryKey, NodeRow *node);
TreeNode* insertTreeNode(TreeNode *root, uint64_t primaryKey, NodeRow *node);
TreeNode* searchTreeNode(TreeNode *root, uint64_t primaryKey);