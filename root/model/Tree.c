#include "../include/Tree.h"

TreeNode* createTreeNode(uint64_t primaryKey, NodeRow *node) {
    TreeNode *newNode = (TreeNode*)malloc(sizeof(TreeNode));
    if (!newNode) {
        return NULL;
    }
    newNode->PRIMARY_KEY = primaryKey;
    newNode->node = node;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

TreeNode* insertTreeNode(TreeNode *root, uint64_t primaryKey, NodeRow *node) {
    if (root == NULL) {
        return createTreeNode(primaryKey, node);
    }

    if (primaryKey < root->PRIMARY_KEY) {
        root->left = insertTreeNode(root->left, primaryKey, node);
    } else if (primaryKey > root->PRIMARY_KEY) {
        root->right = insertTreeNode(root->right, primaryKey, node);
    } else {
        printf("Duplicate key: %llu\n", primaryKey);
    }

    return root;
}

TreeNode* searchTreeNode(TreeNode *root, uint64_t primaryKey) {
    if (root == NULL || root->PRIMARY_KEY == primaryKey) {
        return root;
    }

    if (primaryKey < root->PRIMARY_KEY) {
        return searchTreeNode(root->left, primaryKey);
    } else {
        return searchTreeNode(root->right, primaryKey);
    }

    return searchTreeNode(root->right, primaryKey);
}