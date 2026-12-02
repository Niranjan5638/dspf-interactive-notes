/* 4.19-4.22  Binary search tree: search, insert, minimum, delete. */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node { int key; struct Node *left, *right; } Node;

Node *insert(Node *t, int key)
{
    if (t == NULL) {
        Node *n = malloc(sizeof *n);
        if (n == NULL) return NULL;
        n->key = key; n->left = n->right = NULL;
        return n;
    }
    if (key < t->key)      t->left  = insert(t->left, key);
    else if (key > t->key) t->right = insert(t->right, key);
    return t;                                  /* equal keys ignored */
}

Node *search(Node *t, int key)
{
    while (t != NULL && t->key != key)
        t = (key < t->key) ? t->left : t->right;
    return t;
}

Node *minimum(Node *t)
{
    while (t && t->left) t = t->left;
    return t;
}

Node *deleteKey(Node *t, int key)
{
    if (t == NULL) return NULL;
    if (key < t->key)      t->left  = deleteKey(t->left, key);
    else if (key > t->key) t->right = deleteKey(t->right, key);
    else {
        if (t->left == NULL)  { Node *r = t->right; free(t); return r; }
        if (t->right == NULL) { Node *l = t->left;  free(t); return l; }
        Node *succ = minimum(t->right);        /* two children */
        t->key = succ->key;
        t->right = deleteKey(t->right, succ->key);
    }
    return t;
}

void inorder(Node *t)
{
    if (!t) return;
    inorder(t->left); printf("%d ", t->key); inorder(t->right);
}

int height(Node *t)
{
    if (!t) return 0;
    int l = height(t->left), r = height(t->right);
    return 1 + (l > r ? l : r);
}

int main(void)
{
    int keys[] = {50, 30, 70, 20, 40, 60, 80};
    Node *root = NULL;
    for (int i = 0; i < 7; i++) root = insert(root, keys[i]);

    printf("inorder : "); inorder(root); printf("\n");
    printf("height  : %d\n", height(root));
    printf("min     : %d\n", minimum(root)->key);
    printf("search 40: %s\n", search(root, 40) ? "found" : "absent");
    printf("search 45: %s\n", search(root, 45) ? "found" : "absent");

    root = deleteKey(root, 20);      /* leaf */
    root = deleteKey(root, 30);      /* one child */
    root = deleteKey(root, 50);      /* two children */
    printf("after deletes: "); inorder(root); printf("\n");
    return 0;
}
