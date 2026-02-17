#include <stdio.h>
#include <stdlib.h>

#define	RB_RED		0
#define	RB_BLACK	1

struct rb_node {
	unsigned long  __rb_parent_color;
	struct rb_node *rb_right;
	struct rb_node *rb_left;
} __attribute__((aligned(sizeof(long))));


// We don't need __attribute__((aligned(sizeof(long))))
// becuase rb_node does not need to be aligned in memory.
struct rb_root {
    struct rb_node* node;
};



static inline int rb_color(struct rb_node* node) {
    return node -> __rb_parent_color & 1;
}

static inline bool rb_is_black(struct rb_node* node) {
    return rb_color(node);
}

static inline bool rb_is_red(struct rb_node* node) {
    return !rb_color(node);
}

static inline void 
rb_set_parent_color(struct rb_node* node, struct rb_node* p, int color) {
    node -> __rb_parent_color = (unsigned long) p + color;
}

static inline void rb_set_parent(struct rb_node* node, struct rb_node* p) {
    node -> __rb_parent_color = (unsigned long) p + rb_color(node);
}

static inline struct rb_node* rb_parent(struct rb_node* node) {
    return (struct rb_node*) (node -> __rb_parent_color & ~3);
}

static inline void 
rb_change_child(struct rb_node* old, struct rb_node* new, 
             struct rb_node* parent, struct rb_root* root) {
    if (parent) {
        if (parent -> rb_left == old) {
            parent -> rb_left = new;
        } else {
            parent -> rb_right = new;
        }
    } else {
        root -> node = new;
    }
}

void rb_insert(struct rb_node* node, struct rb_root* root) {
    struct rb_node *parent = rb_parent(node), *tmp, *gparent;

    while (true) {
        if (!parent) {
            root -> node = node;
            rb_set_parent_color(node, NULL, RB_BLACK);
            break;
        }

        if (rb_is_black(parent)) {
            return;
        }

        gparent = rb_parent(parent);
        tmp = gparent -> rb_right;

        if (parent != tmp) { // parent is left child of gparent
            if (tmp && rb_is_red(tmp)) {
                // case 1
                rb_set_parent_color(tmp, gparent, RB_BLACK);
                rb_set_parent_color(parent, gparent, RB_BLACK);
                node = gparent;
                parent = rb_parent(node);
                rb_set_parent_color(node, parent, RB_RED);
                continue;
            }

            if (parent -> rb_right == node) {
                // case 2 LR case
                gparent -> rb_left = node;
                tmp = node -> rb_left;
                node -> rb_left = parent;
                rb_set_parent(parent, node);
                rb_set_parent(node, gparent);
                parent -> rb_right = tmp;
                if (tmp) {
                    rb_set_parent(tmp, parent);
                }

                parent = node;
            }

            // case 3 LL case
            tmp = parent -> rb_right;
            gparent -> rb_left = tmp;
            parent -> rb_right = gparent;

            struct rb_node* ggparent = rb_parent(gparent);
            if (tmp)
                rb_set_parent_color(tmp, gparent, RB_BLACK);
            rb_set_parent_color(parent, ggparent, RB_BLACK);
            rb_set_parent_color(gparent, parent, RB_RED);
            rb_change_child(gparent, parent, ggparent, root); 
            break;
        } else { // parent is right child of gparent
            tmp = gparent -> rb_left;
            if (tmp && rb_is_red(tmp)) {
                // case 1
                rb_set_parent_color(tmp, gparent, RB_BLACK);
                rb_set_parent_color(parent, gparent, RB_BLACK);
                node = gparent;
                parent = rb_parent(node);
                rb_set_parent_color(node, parent, RB_RED);
                continue;
            }

            if (parent -> rb_left == node) {
                // case 2 RL case
                gparent -> rb_right = node;
                tmp = node -> rb_right;
                node -> rb_right = parent;
                rb_set_parent(parent, node);
                rb_set_parent(node, gparent);
                parent -> rb_left = tmp;
                if (tmp) {
                    rb_set_parent(tmp, parent);
                }

                parent = node;
            }

            // case 3 RR case
            tmp = parent -> rb_left;
            gparent -> rb_right = tmp;
            parent -> rb_left = gparent;

            struct rb_node* ggparent = rb_parent(gparent);
            if (tmp)
                rb_set_parent_color(tmp, gparent, RB_BLACK);
            rb_set_parent_color(parent, ggparent, RB_BLACK);
            rb_set_parent_color(gparent, parent, RB_RED);
            rb_change_child(gparent, parent, ggparent, root); 
            break;
        }
    }
}

// TODO: Add erase_node()
void rb_erase(struct rb_node* node, struct rb_root* root) {
}

// TODO: Add erase_rebalance()
void rb_erase_rebalance(struct rb_node* parent, struct rb_root* root) {
}


/* helper function to test implementation */
#define offsetof(type, member) (size_t) &((type *) 0) -> member
//#define container_of(ptr, type, member) (type *) ((char *)ptr - offsetof(type, member))
#define container_of(ptr, type, member) ({			\
	const typeof( ((type *)0)->member ) *__mptr = (ptr);	\
	(type *)( (char *)__mptr - offsetof(type,member) );})

/** int_node implementation for testing rbtree */
struct int_node_meta {
    struct rb_root root;
};

struct int_node {
    int val;
    struct rb_node node;
};

void print_int_node(struct rb_node* node) {
    if (node == NULL) {
        printf("NULL\n");
        return;
    }
    struct int_node* in = container_of(node, struct int_node, node);
    printf("%s, %d\n", rb_is_red(node) ? "R" : "B", in -> val);
}

void print_int_node_tree(struct rb_node* node) {
    print_int_node(node);
    if (node != NULL) {
        print_int_node_tree(node -> rb_left);
        print_int_node_tree(node -> rb_right);
    }
}

struct rb_node* search(struct rb_root* root, int val) {
    if (root == NULL || root -> node == NULL) {
        return NULL;
    }
    struct rb_node* node = root -> node;

    while (node != NULL) {
        struct int_node* in = container_of(node, struct int_node, node);
        if (in -> val == val) {
            return node;
        } else if (in -> val > val) {
            node = node -> rb_left;
        } else {
            node = node -> rb_right;
        }
    }
    return NULL;
}

void create_new_int_node(int val, struct int_node_meta* meta) {
    struct rb_root* root = &meta -> root;

    struct int_node* in = (struct int_node*) malloc(sizeof(struct int_node));
    in -> val = val;

    // TODO: link new node by standard bst insertion
    struct rb_node** link = NULL;
    struct rb_node* parent = NULL;

    struct rb_node* curr = root -> node;
    struct int_node* tmp;
    while (curr != NULL) {
        tmp = container_of(curr, struct int_node, node);
        parent = curr;
        if (tmp -> val >= val) {
            link = &curr -> rb_left;
            curr = curr -> rb_left;
        } else {
            link = &curr -> rb_right;
            curr = curr -> rb_right;
        }
    }
    if (parent) {
        if (&parent -> rb_left == link) {
            parent -> rb_left = &in -> node;
        } else {
            parent -> rb_right = &in -> node;
        }
        rb_set_parent_color(&in -> node, parent, RB_RED);
    }

    // perform rb tree insertion balancing
    rb_insert(&in -> node, root);
}


int main() {
    printf("hello world\n");

    struct int_node_meta im = {{NULL}};
    create_new_int_node(30, &im);
    create_new_int_node(40, &im);
    create_new_int_node(50, &im);
    create_new_int_node(20, &im);
    create_new_int_node(10, &im);
    create_new_int_node(45, &im);
    create_new_int_node(47, &im);
    create_new_int_node(70, &im);
    create_new_int_node(65, &im);

    print_int_node_tree(im.root.node);

    return 0;
}
