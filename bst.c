#include "bst.h"

#include <stdlib.h>

BstNode *bst_insert(BstNode *root, int value)
{
    if (!root) {
        BstNode *node = (BstNode *)malloc(sizeof(BstNode));
        if (!node)
            return root;             /* out of memory: tree unchanged */
        node->value = value;
        node->left = NULL;
        node->right = NULL;
        return node;
    }
    if (value < root->value)
        root->left = bst_insert(root->left, value);
    else if (value > root->value)
        root->right = bst_insert(root->right, value);
    /* equal values are already present - ignored */
    return root;
}

BstNode *bst_search(BstNode *root, int value)
{
    while (root) {
        if (value == root->value)
            return root;
        root = (value < root->value) ? root->left : root->right;
    }
    return NULL;
}

int bst_min(BstNode *root, int *out)
{
    if (!root)
        return 0;
    while (root->left)
        root = root->left;
    *out = root->value;
    return 1;
}

int bst_max(BstNode *root, int *out)
{
    if (!root)
        return 0;
    while (root->right)
        root = root->right;
    *out = root->value;
    return 1;
}

int bst_height(BstNode *root)
{
    if (!root)
        return 0;
    int hl = bst_height(root->left);
    int hr = bst_height(root->right);
    return (hl > hr ? hl : hr) + 1;
}

void bst_inorder(BstNode *root, int *out, int *n)
{
    if (!root)
        return;
    bst_inorder(root->left, out, n);
    out[(*n)++] = root->value;
    bst_inorder(root->right, out, n);
}

void bst_preorder(BstNode *root, int *out, int *n)
{
    if (!root)
        return;
    out[(*n)++] = root->value;
    bst_preorder(root->left, out, n);
    bst_preorder(root->right, out, n);
}

void bst_postorder(BstNode *root, int *out, int *n)
{
    if (!root)
        return;
    bst_postorder(root->left, out, n);
    bst_postorder(root->right, out, n);
    out[(*n)++] = root->value;
}

void bst_free(BstNode *root)
{
    if (!root)
        return;
    bst_free(root->left);
    bst_free(root->right);
    free(root);
}
