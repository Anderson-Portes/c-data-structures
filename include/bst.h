#ifndef BST_H
#define BST_H

typedef struct BSTNode {
    int data;
    struct BSTNode *left;
    struct BSTNode *right;
} BSTNode;

typedef struct {
    BSTNode *root;
    int size;
} BST;

BST     *bst_create(void);
void     bst_destroy(BST *tree);
void     bst_insert(BST *tree, int data);
int      bst_remove(BST *tree, int data);
int      bst_contains(BST *tree, int data);
int      bst_min(BST *tree);
int      bst_max(BST *tree);
void     bst_inorder(BST *tree);
void     bst_preorder(BST *tree);
void     bst_postorder(BST *tree);

#endif
