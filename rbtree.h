#ifndef _RB_TREE_H_
#define _RB_TREE_H_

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

void rb_insert(struct rb_node* node, struct rb_root* root);
void rb_erase(struct rb_node *node, struct rb_root *root);

#endif
