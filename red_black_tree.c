
#include <stdio.h>
#include <stdlib.h>
#include "red_black_tree.h"

static tree_t nil_node;
static tree_t *NIL = &nil_node;

void initialize_tree(tree_t **root)
{
    NIL->color = BLACK;
    NIL->left = NIL;
    NIL->right = NIL;
    NIL->parent = NIL;

    *root = NIL;
}

static tree_t *create_node(data_t item)
{
    tree_t *newnode = malloc(sizeof(tree_t));

    if (newnode == NULL)
    {
        return NULL;
    }

    newnode->data = item;
    newnode->color = RED;
    newnode->left = NIL;
    newnode->right = NIL;
    newnode->parent = NIL;

    return newnode;
}

/* Left Rotation */

static void left_rotate(tree_t **root, tree_t *x)
{
    tree_t *y = x->right;

    x->right = y->left;

    if (y->left != NIL)
    {
        y->left->parent = x;
    }

    y->parent = x->parent;

    if (x->parent == NIL)
    {
        *root = y;
    }
    else if (x == x->parent->left)
    {
        x->parent->left = y;
    }
    else
    {
        x->parent->right = y;
    }

    y->left = x;
    x->parent = y;
}

/* Right Rotation */

static void right_rotate(tree_t **root, tree_t *y)
{
    tree_t *x = y->left;

    y->left = x->right;

    if (x->right != NIL)
    {
        x->right->parent = y;
    }

    x->parent = y->parent;

    if (y->parent == NIL)
    {
        *root = x;
    }
    else if (y == y->parent->right)
    {
        y->parent->right = x;
    }
    else
    {
        y->parent->left = x;
    }

    x->right = y;
    y->parent = x;
}

/* Insertion Balancing */

static void insert_fixup(tree_t **root, tree_t *z)
{
    tree_t *y;

    while (z->parent->color == RED)
    {
        if (z->parent == z->parent->parent->left)
        {
            y = z->parent->parent->right;

            if (y->color == RED)
            {
                z->parent->color = BLACK;
                y->color = BLACK;
                z->parent->parent->color = RED;
                z = z->parent->parent;
            }
            else
            {
                if (z == z->parent->right)
                {
                    z = z->parent;
                    left_rotate(root, z);
                }

                z->parent->color = BLACK;
                z->parent->parent->color = RED;
                right_rotate(root, z->parent->parent);
            }
        }
        else
        {
            y = z->parent->parent->left;

            if (y->color == RED)
            {
                z->parent->color = BLACK;
                y->color = BLACK;
                z->parent->parent->color = RED;
                z = z->parent->parent;
            }
            else
            {
                if (z == z->parent->left)
                {
                    z = z->parent;
                    right_rotate(root, z);
                }

                z->parent->color = BLACK;
                z->parent->parent->color = RED;
                left_rotate(root, z->parent->parent);
            }
        }
    }

    (*root)->color = BLACK;
}

/* Insertion */

int insert(tree_t **root, data_t item)
{
    tree_t *z = create_node(item);

    if (z == NULL)
    {
        return FAILURE;
    }

    tree_t *y = NIL;
    tree_t *x = *root;

    while (x != NIL)
    {
        y = x;

        if (item < x->data)
        {
            x = x->left;
        }
        else if (item > x->data)
        {
            x = x->right;
        }
        else
        {
            free(z);
            return FAILURE;
        }
    }

    z->parent = y;

    if (y == NIL)
    {
        *root = z;
    }
    else if (item < y->data)
    {
        y->left = z;
    }
    else
    {
        y->right = z;
    }

    insert_fixup(root, z);

    return SUCCESS;
}

/* Search */

int search(tree_t *root, data_t item)
{
    while (root != NIL)
    {
        if (item == root->data)
        {
            return SUCCESS;
        }
        else if (item < root->data)
        {
            root = root->left;
        }
        else
        {
            root = root->right;
        }
    }

    return FAILURE;
}

/* Find Minimum Node */

static tree_t *minimum_node(tree_t *root)
{
    while (root->left != NIL)
    {
        root = root->left;
    }

    return root;
}

/* Find Maximum Node */

static tree_t *maximum_node(tree_t *root)
{
    while (root->right != NIL)
    {
        root = root->right;
    }

    return root;
}

/* Find Minimum */

int find_minimum(tree_t **root, data_t *min)
{
    if (*root == NIL)
    {
        return FAILURE;
    }

    tree_t *temp = minimum_node(*root);

    *min = temp->data;

    return SUCCESS;
}

/* Find Maximum */

int find_maximum(tree_t **root, data_t *max)
{
    if (*root == NIL)
    {
        return FAILURE;
    }

    tree_t *temp = maximum_node(*root);

    *max = temp->data;

    return SUCCESS;
}

/* Transplant */

static void transplant(tree_t **root, tree_t *u, tree_t *v)
{
    if (u->parent == NIL)
    {
        *root = v;
    }
    else if (u == u->parent->left)
    {
        u->parent->left = v;
    }
    else
    {
        u->parent->right = v;
    }

    v->parent = u->parent;
}

/* Deletion Balancing */

static void delete_fixup(tree_t **root, tree_t *x)
{
    tree_t *w;

    while (x != *root && x->color == BLACK)
    {
        if (x == x->parent->left)
        {
            w = x->parent->right;

            if (w->color == RED)
            {
                w->color = BLACK;
                x->parent->color = RED;
                left_rotate(root, x->parent);
                w = x->parent->right;
            }

            if (w->left->color == BLACK &&
                w->right->color == BLACK)
            {
                if (w != NIL)
                {
                    w->color = RED;
                }

                x = x->parent;
            }
            else
            {
                if (w->right->color == BLACK)
                {
                    w->left->color = BLACK;
                    w->color = RED;
                    right_rotate(root, w);
                    w = x->parent->right;
                }

                w->color = x->parent->color;
                x->parent->color = BLACK;
                w->right->color = BLACK;
                left_rotate(root, x->parent);
                x = *root;
            }
        }
        else
        {
            w = x->parent->left;

            if (w->color == RED)
            {
                w->color = BLACK;
                x->parent->color = RED;
                right_rotate(root, x->parent);
                w = x->parent->left;
            }

            if (w->right->color == BLACK &&
                w->left->color == BLACK)
            {
                if (w != NIL)
                {
                    w->color = RED;
                }

                x = x->parent;
            }
            else
            {
                if (w->left->color == BLACK)
                {
                    w->right->color = BLACK;
                    w->color = RED;
                    left_rotate(root, w);
                    w = x->parent->left;
                }

                w->color = x->parent->color;
                x->parent->color = BLACK;
                w->left->color = BLACK;
                right_rotate(root, x->parent);
                x = *root;
            }
        }
    }

    x->color = BLACK;
}

/* Delete Node */

int delete(tree_t **root, data_t item)
{
    tree_t *z = *root;

    while (z != NIL && z->data != item)
    {
        if (item < z->data)
        {
            z = z->left;
        }
        else
        {
            z = z->right;
        }
    }

    if (z == NIL)
    {
        return FAILURE;
    }

    tree_t *y = z;
    tree_t *x;
    int original_color = y->color;

    if (z->left == NIL)
    {
        x = z->right;
        transplant(root, z, z->right);
    }
    else if (z->right == NIL)
    {
        x = z->left;
        transplant(root, z, z->left);
    }
    else
    {
        y = minimum_node(z->right);
        original_color = y->color;
        x = y->right;

        if (y->parent == z)
        {
            x->parent = y;
        }
        else
        {
            transplant(root, y, y->right);

            y->right = z->right;
            y->right->parent = y;
        }

        transplant(root, z, y);

        y->left = z->left;
        y->left->parent = y;
        y->color = z->color;
    }

    free(z);

    if (original_color == BLACK)
    {
        delete_fixup(root, x);
    }

    if (*root != NIL)
    {
        (*root)->color = BLACK;
        (*root)->parent = NIL;
    }

    return SUCCESS;
}

/* Delete Minimum */

int delete_minimum(tree_t **root)
{
    if (*root == NIL)
    {
        return FAILURE;
    }

    tree_t *temp = minimum_node(*root);

    return delete(root, temp->data);
}

/* Delete Maximum */

int delete_maximum(tree_t **root)
{
    if (*root == NIL)
    {
        return FAILURE;
    }

    tree_t *temp = maximum_node(*root);

    return delete(root, temp->data);
}

/* Display Tree */

static void display_nodes(tree_t *root)
{
    if (root == NIL)
    {
        return;
    }

    display_nodes(root->left);

    if (root->color == RED)
    {
        printf("(%d)--(RED) ", root->data);
    }
    else
    {
        printf("(%d)--(BLACK) ", root->data);
    }

    display_nodes(root->right);
}

void display(tree_t *root)
{
    if (root == NIL)
    {
        printf("Tree is empty\n");
        return;
    }

    printf("\nRed Black Tree:\n");
    display_nodes(root);
    printf("\n");
}
