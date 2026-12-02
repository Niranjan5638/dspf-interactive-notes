/* 4.24-4.26  An AVL tree: balance factors and the four rotation cases. */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node { int key, height; struct Node *left, *right; } Node;

static int height(Node *n) { return n ? n->height : 0; }
static int max(int a, int b) { return a > b ? a : b; }
static void fix(Node *n) { n->height = 1 + max(height(n->left), height(n->right)); }
static int balance(Node *n) { return n ? height(n->left) - height(n->right) : 0; }

static Node *rotateRight(Node *y)
{
    Node *x = y->left, *t2 = x->right;
    x->right = y; y->left = t2;
    fix(y); fix(x);
    return x;
}

static Node *rotateLeft(Node *x)
{
    Node *y = x->right, *t2 = y->left;
    y->left = x; x->right = t2;
    fix(x); fix(y);
    return y;
}

Node *insert(Node *t, int key)
{
    if (t == NULL) {
        Node *n = malloc(sizeof *n);
        if (n == NULL) return NULL;
        n->key = key; n->height = 1; n->left = n->right = NULL;
        return n;
    }
    if (key < t->key)      t->left  = insert(t->left, key);
    else if (key > t->key) t->right = insert(t->right, key);
    else return t;

    fix(t);
    int b = balance(t);

    if (b > 1  && key < t->left->key)  return rotateRight(t);           /* LL */
    if (b < -1 && key > t->right->key) return rotateLeft(t);            /* RR */
    if (b > 1  && key > t->left->key)  { t->left  = rotateLeft(t->left);  return rotateRight(t); } /* LR */
    if (b < -1 && key < t->right->key) { t->right = rotateRight(t->right); return rotateLeft(t); } /* RL */
    return t;
}

void inorder(Node *t)
{
    if (!t) return;
    inorder(t->left); printf("%d(b%d) ", t->key, balance(t)); inorder(t->right);
}

int main(void)
{
    /* Inserting ascending keys would make a plain BST a list. */
    int keys[] = {10, 20, 30, 40, 50, 25};
    Node *root = NULL;
    for (int i = 0; i < 6; i++) {
        root = insert(root, keys[i]);
        printf("after inserting %2d: height %d\n", keys[i], height(root));
    }
    printf("inorder: "); inorder(root); printf("\n");
    printf("a plain BST of 6 ascending keys would be 6 deep\n");
    return 0;
}
