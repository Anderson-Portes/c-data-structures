#include <stdio.h>
#include <stdlib.h>
#include "bst.h"

BST *bst_create(void) {
    BST *tree = malloc(sizeof(BST));
    tree->root = NULL;
    tree->size = 0;
    return tree;
}

static void destroy_node(BSTNode *node) {
    if (!node) return;
    destroy_node(node->left);
    destroy_node(node->right);
    free(node);
}

void bst_destroy(BST *tree) {
    destroy_node(tree->root);
    free(tree);
}

static BSTNode *insert_node(BSTNode *node, int data) {
    if (!node) {
        BSTNode *n = malloc(sizeof(BSTNode));
        n->data = data;
        n->left = n->right = NULL;
        return n;
    }
    if (data < node->data)       node->left  = insert_node(node->left, data);
    else if (data > node->data)  node->right = insert_node(node->right, data);
    return node;
}

void bst_insert(BST *tree, int data) {
    tree->root = insert_node(tree->root, data);
    tree->size++;
}

static BSTNode *min_node(BSTNode *node) {
    while (node->left) node = node->left;
    return node;
}

static BSTNode *remove_node(BSTNode *node, int data, int *removed) {
    if (!node) return NULL;

    if (data < node->data) {
        node->left = remove_node(node->left, data, removed);
    } else if (data > node->data) {
        node->right = remove_node(node->right, data, removed);
    } else {
        *removed = 1;
        if (!node->left) {
            BSTNode *tmp = node->right;
            free(node);
            return tmp;
        }
        if (!node->right) {
            BSTNode *tmp = node->left;
            free(node);
            return tmp;
        }
        /* Two children: replace with in-order successor */
        BSTNode *successor = min_node(node->right);
        node->data = successor->data;
        int dummy = 0;
        node->right = remove_node(node->right, successor->data, &dummy);
    }
    return node;
}

int bst_remove(BST *tree, int data) {
    int removed = 0;
    tree->root = remove_node(tree->root, data, &removed);
    if (removed) tree->size--;
    return removed;
}

int bst_contains(BST *tree, int data) {
    BSTNode *cur = tree->root;
    while (cur) {
        if      (data < cur->data) cur = cur->left;
        else if (data > cur->data) cur = cur->right;
        else                       return 1;
    }
    return 0;
}

int bst_min(BST *tree) {
    if (!tree->root) { fprintf(stderr, "bst_min: empty tree\n"); return -1; }
    return min_node(tree->root)->data;
}

int bst_max(BST *tree) {
    if (!tree->root) { fprintf(stderr, "bst_max: empty tree\n"); return -1; }
    BSTNode *cur = tree->root;
    while (cur->right) cur = cur->right;
    return cur->data;
}

static void inorder(BSTNode *node) {
    if (!node) return;
    inorder(node->left);
    printf("%d ", node->data);
    inorder(node->right);
}

static void preorder(BSTNode *node) {
    if (!node) return;
    printf("%d ", node->data);
    preorder(node->left);
    preorder(node->right);
}

static void postorder(BSTNode *node) {
    if (!node) return;
    postorder(node->left);
    postorder(node->right);
    printf("%d ", node->data);
}

void bst_inorder(BST *tree)   { printf("Inorder:   "); inorder(tree->root);   printf("\n"); }
void bst_preorder(BST *tree)  { printf("Preorder:  "); preorder(tree->root);  printf("\n"); }
void bst_postorder(BST *tree) { printf("Postorder: "); postorder(tree->root); printf("\n"); }
