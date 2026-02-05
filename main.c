#include<stdio.h>
#include<stdlib.h>

enum Color {
    RED,
    BLACK
};

struct Node {
    enum Color color;
    int value;
    struct Node* parent;
    struct Node* left;
    struct Node* right;
};

static struct Node* root;

struct Node* create_node(enum Color color, int value) {
    struct Node* n = (struct Node*) malloc(sizeof(struct Node));

    n -> color = color;
    n -> value = value;

    return n;
}

void print_tree(struct Node* node, int height) {
    if (node == NULL) {
        printf("NULL\n");
        return;
    }
    char* color_str;
    switch(node -> color) {
        case RED:
            color_str = "RED";
            break;
        case BLACK:
            color_str = "BLACK";
            break;
        default:
            color_str = "UNKNOWN_COLOR";
    }

    printf("color: %s, value: %d, height: %d\n", color_str, node -> value, height);
    print_tree(node -> left, height + 1);
    print_tree(node -> right, height + 1);
}

void print_node(struct Node* node) {
    if (node == NULL) {
        printf("NULL\n");
        return;
    }
    char* color_str;
    switch(node -> color) {
        case RED:
            color_str = "RED";
            break;
        case BLACK:
            color_str = "BLACK";
            break;
        default:
            color_str = "UNKNOWN_COLOR";
    }
    printf("color: %s, value: %d\n", color_str, node -> value);
}

bool validate_rec(struct Node* node, int black_agg_cnt, int* black_total_cnt) {
    if (node == NULL) {
        if (*black_total_cnt == 0) {
            *black_total_cnt = black_agg_cnt;
        }
        return black_agg_cnt == *black_total_cnt;
    }
    int new_black_agg_cnt = black_agg_cnt;
    if (node -> color == BLACK) {
        new_black_agg_cnt += 1;
    }
    if (node -> parent != NULL 
        && node -> parent -> color == RED 
        && node -> color == RED) {
        printf("validate by red 2 times\n");
        return false;
    }
    return 
        validate_rec(node -> left, new_black_agg_cnt, black_total_cnt) 
        && validate_rec(node -> right, new_black_agg_cnt, black_total_cnt);
}

bool validate(struct Node* root) {
    if (root -> color != BLACK) {
        return false;
    }
    int* temp = (int*) malloc(sizeof(int));
    return validate_rec(root, 0, temp);
}

void link_left(struct Node* parent, struct Node* node) {
    parent -> left = node;
    if (node != NULL) {
        node -> parent = parent;
    }
}

void link_right(struct Node* parent, struct Node* node) {
    parent -> right = node;
    if (node != NULL) {
        node -> parent = parent;
    }
}

struct Node* insert_new(struct Node* root, struct Node* node) {
    if (root == NULL) {
        return node;
    }
    struct Node** curr = &root;

    struct Node* prev;
    while (*curr != NULL) {
        prev = *curr;
        if ((*curr) -> value > node -> value) {
            curr = &((*curr) -> left);
        } else {
            curr = &((*curr) -> right);
        }
    }
    *curr = node;
    node -> parent = prev;

    return root;
}

struct Node* get_uncle(struct Node* node) {
    if (node == NULL) {
        return NULL;
    }
    if (node -> parent == NULL) {
        return NULL;
    }
    if (node -> parent -> parent == NULL) {
        return NULL;
    }
    if (node -> parent -> parent -> left != node -> parent) {
        return node -> parent -> parent -> left;
    }
    if (node -> parent -> parent -> right != node -> parent) {
        return node -> parent -> parent -> right;
    }
}

void ll_rotate(struct Node* node) {
    struct Node* uncle = get_uncle(node);
    struct Node* parent = node -> parent;
    struct Node* gparent = parent -> parent;
    struct Node* ggparent = gparent != NULL ? gparent -> parent : NULL;

    link_left(gparent, parent -> right);
    link_right(parent, gparent);

    if (ggparent != NULL) {
        if (ggparent -> right == gparent) {
            link_right(ggparent, parent);
        } else {
            link_left(ggparent, parent);
        }
    } else {
        parent -> parent = NULL;
        root = parent;
    }

    gparent -> color = RED;
    parent -> color = BLACK;
}

void rr_rotate(struct Node* node) {
    struct Node* uncle = get_uncle(node);
    struct Node* parent = node -> parent;
    struct Node* gparent = parent -> parent;
    struct Node* ggparent = gparent != NULL ? gparent -> parent : NULL;

    link_right(gparent, parent -> left);
    link_left(parent, gparent);

    if (ggparent != NULL) {
        if (ggparent -> right == gparent) {
            link_right(ggparent, parent);
        } else {
            link_left(ggparent, parent);
        }
    } else {
        parent -> parent = NULL;
        root = parent;
    }

    gparent -> color = RED;
    parent -> color = BLACK;
}

void balance_tree(struct Node* node) {
    if (node == NULL || node -> color == BLACK) {
        return;
    }

    if (node -> parent == NULL) {
        node -> color = BLACK;
        return;
    }
    struct Node* parent = node -> parent;
    struct Node* gparent = parent -> parent;
    struct Node* uncle = get_uncle(node);

    if (parent -> color == RED) {
        if (uncle != NULL && uncle -> color == RED) {
            uncle -> color = BLACK;
            parent -> color = BLACK;
            gparent -> color = RED;
            balance_tree(gparent);
        } else if (uncle == NULL || uncle -> color == BLACK) {
            if (gparent != NULL && gparent -> left == parent) { // L
                if (parent -> left == node) { // L
                    ll_rotate(node);
                } else { // R
                    link_left(gparent, node);
                    link_right(parent, node -> left);
                    link_left(node, parent);
                    ll_rotate(parent);
                }
            } else if (gparent != NULL && gparent -> right == parent) { // R
                if (parent -> left == node) { // L
                    link_right(gparent, node);
                    link_left(parent, node -> right);
                    link_right(node, parent);
                    rr_rotate(parent);
                } else { // R
                    rr_rotate(node);
                }
            }
        }
    }
}

void visualize() {
    print_tree(root, 0);
    printf("is valid tree: %d\n", validate(root));
}

void insert_node(struct Node* node) {
    root = insert_new(root, node);
    balance_tree(node);
    visualize();
}

void left_rotate(struct Node* node) {
    if (node == NULL) {
        return;
    }

    struct Node* right_child = node -> right;
    if (right_child == NULL) {
        return;
    }

    struct Node* parent = node -> parent;
    link_right(node, right_child -> left);

    if (parent == NULL) {
        root = right_child;
        right_child -> parent = NULL;
    } else if (parent -> right == node) {
        link_right(parent, right_child);
    } else {
        link_left(parent, right_child);
    }

    link_left(right_child, node);
}

void right_rotate(struct Node* node) {
    if (node == NULL) {
        return;
    }

    struct Node* left_child = node -> left;
    if (left_child == NULL) {
        return;
    }

    struct Node* parent = node -> parent;
    link_left(node, left_child -> right);

    if (parent == NULL) {
        root = left_child;
        left_child -> parent = NULL;
    } else if (parent -> right == node) {
        link_right(parent, left_child);
    } else {
        link_left(parent, left_child);
    }
    
    link_right(left_child, node);
}

struct Node* successor(struct Node* node) {
    struct Node* curr = node;
    while (curr -> left != NULL) {
        curr = curr -> left;
    }
    return curr;
}

struct Node* get_bst_replace(struct Node* node) {
    if (node -> right != NULL && node -> left != NULL) {
        return successor(node -> right);
    }

    if (node -> right == NULL && node -> left == NULL) {
        return NULL;
    }

    // In red black tree, we can assure the child is single node here.
    if (node -> right != NULL) {
        return node -> right;
    } else {
        return node -> left;
    }
}

struct Node* search(int value) {
    struct Node* curr = root;

    while (curr != NULL) {
        if (curr -> value == value) {
            return curr;
        }
        if (curr -> value > value) {
            curr = curr -> left;
        } else if (curr -> value < value) {
            curr = curr -> right;
        }
    }

    return NULL;
}

struct Node* sibling(struct Node* node) {
    struct Node* p = node -> parent;

    if (p == NULL) {
        return NULL;
    }

    if (p -> right == node) {
        return p -> left;
    } else {
        return p -> right;
    }
}

void fix_double_black(struct Node* x) {
    if (x == root) {
        return;
    }

    if (x -> color == RED) {
        x -> color = BLACK;
        return;
    }

    struct Node* p = x -> parent;
    struct Node* s = sibling(x);

    if (s == NULL) {
        fix_double_black(p);
    } else {
        if (s -> color == RED) {
            if (p -> right == s) {
                // Right case
                left_rotate(p);
            } else {
                // Left case
                right_rotate(p);
            }
            p -> color = !(p -> color);
            s -> color = !(s -> color);
            fix_double_black(p);
        } else {
            if (
                (s -> right == NULL && s -> left == NULL)
                || ((s -> right && s -> right -> color == BLACK)
                && (s -> left && s -> left -> color == BLACK))
            ) {
                // sibling has two black children
                s -> color = RED;
                fix_double_black(p);
            } else if (s -> right && s -> right -> color == RED) {
                if (p -> right == s) {
                    // RR case
                    s -> right -> color = s -> color;
                    s -> color = p -> color;
                    left_rotate(p);
                } else {
                    // LR case
                    s -> right -> color = p -> color;
                    left_rotate(s);
                    right_rotate(p);
                }
                p -> color = BLACK;
            } else if (s -> left && s -> left -> color == RED) {
                if (p -> left == s) {
                    // LL case
                    s -> left -> color = s -> color;
                    s -> color = p -> color;
                    right_rotate(p);
                } else {
                    // RL case
                    s -> left -> color = p -> color;
                    right_rotate(s);
                    left_rotate(p);
                }
                p -> color = BLACK;
            }
        }
    }
}

void delete_node(struct Node* v) {
    struct Node* u = get_bst_replace(v);
    struct Node* p = v -> parent;

    // when v is leaf
    if (u == NULL) {
        // if v is root
        if (root == v) {
            root = NULL;
        } else {
            if (v -> color == BLACK) {
                fix_double_black(v);
            } else {
                // TODO: ?
                // v is red and it is leaf. What should I do more here?
            }

            if (p -> right == v) {
                p -> right = NULL;
            } else {
                p -> left = NULL;
            }
        }

        return;
    }

    // when v has one child
    if (v -> right == NULL || v -> left == NULL) {
        if (v == root) {
            v -> value = u -> value;
            v -> left = NULL;
            v -> right = NULL;
        } else {
            if (p -> right == v) {
                p -> right = u;
            } else if (p -> left == v) {
                p -> left = u;
            }
            u -> parent = p;

            if (v -> color == BLACK && u -> color == BLACK) {
                fix_double_black(u);
            } else {
                u -> color = BLACK;
            }
        }
        return;
    }

    // when v has two child
    if (v -> right != NULL && v -> left != NULL) {
        int temp = v -> value;
        v -> value = u -> value;
        u -> value = temp;
        delete_node(u);
    }
}


void delete_node_by_value(int value) {
    struct Node* v = search(value);
    if (v == NULL) {
        return;
    }
    delete_node(v);
}

int main() {
    printf("hello world\n");
    insert_node(create_node(RED, 60));
    insert_node(create_node(RED, 30));
    insert_node(create_node(RED, 90));
    insert_node(create_node(RED, 15));
    insert_node(create_node(RED, 45));
    insert_node(create_node(RED, 75));
    insert_node(create_node(RED, 105));
    insert_node(create_node(RED, 10));
    insert_node(create_node(RED, 20));
    insert_node(create_node(RED, 40));
    insert_node(create_node(RED, 50));
    insert_node(create_node(RED, 70));
    insert_node(create_node(RED, 80));
    insert_node(create_node(RED, 100));
    insert_node(create_node(RED, 110));
    delete_node_by_value(10);
    delete_node_by_value(20);
    delete_node_by_value(15);
    delete_node_by_value(110);
    delete_node_by_value(100);
    delete_node_by_value(105);
    delete_node_by_value(60);
    delete_node_by_value(40);
    delete_node_by_value(30);
    visualize();
    return 0;
}
