#ifndef BST_H
#define BST_H

/* Binary search tree. Height is counted in nodes: a single node has
   height 1 and an empty tree has height 0. Duplicate values are ignored
   on insert. */

typedef struct BstNode {
    int value;
    struct BstNode *left, *right;
} BstNode;

BstNode *bst_insert(BstNode *root, int value);       /* returns the new root */
BstNode *bst_search(BstNode *root, int value);
int bst_min(BstNode *root, int *out);                 /* 0 if the tree is empty */
int bst_max(BstNode *root, int *out);
int bst_height(BstNode *root);
void bst_inorder(BstNode *root, int *out, int *n);    /* fills out with ascending values */
void bst_preorder(BstNode *root, int *out, int *n);
void bst_postorder(BstNode *root, int *out, int *n);
void bst_free(BstNode *root);

#endif
