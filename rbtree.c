#include <stdlib.h>
#include "rbtree.h"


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


/**
 * This function returns a pointer which needs to be rebalanced.
 * The double-black node should be rebalanced.
 */
struct rb_node* rb_erase_get_rebalance(struct rb_node* node, struct rb_root* root) {
    // if one child exists
    // if node is black and child is red -> no rebalance

    struct rb_node* rebalance;
    struct rb_node* parent = rb_parent(node);
    struct rb_node* child = node -> rb_right;
    struct rb_node* tmp = node -> rb_left;

    if (!tmp) {
        // left child does not exists
        rb_change_child(node, child, parent, root);
        if (child) {
            rb_set_parent_color(child, parent, RB_BLACK);
            rebalance = NULL;
        } else {
            rebalance = rb_is_black(node) ? parent : NULL;
        }
    } else if (!child) {
        // left child exists but right does not exists
        rb_change_child(node, tmp, parent, root);
        rb_set_parent_color(tmp, parent, RB_BLACK);
        rebalance = NULL;
    } else {
        // both children exists
        struct rb_node *successor = child, *child2;
        tmp = child -> rb_left;
        if (!tmp) {
            // child is left most successor
            parent = successor;
            child2 = successor -> rb_right;
        } else {
            // there will be successor
            do {
                parent = successor;
                successor = tmp;
                tmp = tmp -> rb_left;
            } while (tmp != NULL);
            child2 = successor -> rb_right;
            parent -> rb_left = child2;
            successor -> rb_right = child;
            rb_set_parent(child, successor);
        }
        successor -> rb_left = node -> rb_left;
        rb_set_parent(node -> rb_left, successor);

        rb_change_child(node, successor, rb_parent(node), root);
        if (child2) {
            rb_set_parent_color(child2, parent, RB_BLACK);
            rebalance = NULL;
        } else {
            rebalance = rb_is_black(successor) ? parent : NULL;
        }
        successor -> __rb_parent_color = node -> __rb_parent_color;
    }

    return rebalance;
}


static inline void
__rb_rotate_set_parents(struct rb_node *old, struct rb_node *new,
                        struct rb_root *root, int color)
{
    struct rb_node *parent = rb_parent(old);
    new -> __rb_parent_color = old -> __rb_parent_color;
    rb_set_parent_color(old, new, color);
    rb_change_child(old, new, parent, root);
}


void rb_erase_rebalance(struct rb_node* parent, struct rb_root* root) {
    struct rb_node *node = NULL, *sibling, *tmp1, *tmp2;

    while (true) {
        /*
         * Loop invariants:
         * - node is black (or NULL on first iteration)
         * - node is not the root (parent is not NULL)
         * - All leaf paths going through parent and node have a 
         *   black node count that is 1 lower than other leaf paths.
         */

        sibling = parent -> rb_right;
        if (node != sibling) { /* node == parent -> rb_left */
            if (rb_is_red(sibling)) {
                /*
                 * Case 1 - left rotate at parent
                 *
                 *     P               S
                 *    / \             / \
                 *   N   s    -->    p   Sr
                 *      / \         / \
                 *     Sl  Sr      N   Sl
                 */
                tmp1 = sibling -> rb_left;
                parent -> rb_right = tmp1;
                sibling -> rb_left = parent;
                rb_set_parent_color(tmp1, parent, RB_BLACK);
                __rb_rotate_set_parents(parent, sibling, root, RB_RED);
                sibling = tmp1;
            }
            tmp1 = sibling -> rb_right;
            if (!tmp1 || rb_is_black(tmp1)) {
                tmp2 = sibling -> rb_left;
                if (!tmp2 || rb_is_black(tmp2)) {
                    /*
					 * Case 2 - sibling color flip
					 * (p could be either color here)
					 *
					 *    (p)           (p)
					 *    / \           / \
					 *   N   S    -->  N   s
					 *      / \           / \
					 *     Sl  Sr        Sl  Sr
					 *
					 * This leaves us violating 5) which
					 * can be fixed by flipping p to black
					 * if it was red, or by recursing at p.
					 * p is red when coming from Case 1.
					 */
                    rb_set_parent_color(sibling, parent, RB_RED);
                    if (rb_is_red(parent)) {
                        parent -> __rb_parent_color += RB_BLACK;
                    } else {
                        node = parent;
                        parent = rb_parent(node);
                        if (parent) {
                            continue;
                        }
                        // The parent is a root node no need more rebalancing
                    }
                    break;
                }
                /*
				 * Case 3 - right rotate at sibling
				 * (p could be either color here)
				 *
				 *   (p)           (p)
				 *   / \           / \
				 *  N   S    -->  N   sl
				 *     / \             \
				 *    sl  Sr            S
				 *                       \
				 *                        Sr
				 *
				 * Note: p might be red, and then both
				 * p and sl are red after rotation(which
				 * breaks property 4). This is fixed in
				 * Case 4 (in __rb_rotate_set_parents()
				 *         which set sl the color of p
				 *         and set p RB_BLACK)
				 *
				 *   (p)            (sl)
				 *   / \            /  \
				 *  N   sl   -->   P    S
				 *       \        /      \
				 *        S      N        Sr
				 *         \
				 *          Sr
				 */
                tmp1 = tmp2 -> rb_right;
                sibling -> rb_left = tmp1;
                tmp2 -> rb_right = sibling;
                parent -> rb_right = tmp2;
                if (tmp1) {
                    rb_set_parent_color(tmp1, sibling, RB_BLACK);
                }
                tmp1 = sibling;
                sibling = tmp2;
            }
            /*
			 * Case 4 - left rotate at parent + color flips
			 * (p and sl could be either color here.
			 *  After rotation, p becomes black, s acquires
			 *  p's color, and sl keeps its color)
			 *
			 *      (p)             (s)
			 *      / \             / \
			 *     N   S     -->   P   Sr
			 *        / \         / \
			 *      (sl) sr      N  (sl)
			 */
            tmp2 = sibling -> rb_left;
            parent -> rb_right = tmp2;
            sibling -> rb_left = parent;
            rb_set_parent_color(tmp1, sibling, RB_BLACK);
            if (tmp2) {
                rb_set_parent(tmp2, parent);
            }
            __rb_rotate_set_parents(parent, sibling, root, RB_BLACK);
            break;
        } else {
            sibling = parent -> rb_left;
            if (rb_is_red(sibling)) {
                tmp1 = sibling -> rb_right;
                parent -> rb_left = tmp1;
                sibling -> rb_right = parent;
                rb_set_parent_color(tmp1, parent, RB_BLACK);
                __rb_rotate_set_parents(parent, sibling, root, RB_RED);
                sibling = tmp1;
            }
            tmp1 = sibling -> rb_left;
            if (!tmp1 || rb_is_black(tmp1)) {
                tmp2 = sibling -> rb_right;
                if (!tmp2 || rb_is_black(tmp2)) {
                    rb_set_parent_color(sibling, parent, RB_RED);
                    if (rb_is_red(parent)) {
                        parent -> __rb_parent_color += RB_BLACK;
                    } else {
                        node = parent;
                        parent = rb_parent(node);
                        if (parent) {
                            continue;
                        }
                    }
                    break;
                }
                tmp1 = tmp2 -> rb_left;
                sibling -> rb_right = tmp1;
                tmp2 -> rb_left = sibling;
                parent -> rb_left = tmp2;
                if (tmp1) {
                    rb_set_parent_color(tmp1, sibling, RB_BLACK);
                }
                tmp1 = sibling;
                sibling = tmp2;
            }

            tmp2 = sibling -> rb_right;
            parent -> rb_left = tmp2;
            sibling -> rb_right = parent;
            rb_set_parent_color(tmp1, sibling, RB_BLACK);
            if (tmp2) {
                rb_set_parent(tmp2, parent);
            }
            __rb_rotate_set_parents(parent, sibling, root, RB_BLACK);
            break;
        }
    }
}

void rb_erase(struct rb_node *node, struct rb_root *root) {
    struct rb_node *rebalance;
    rebalance = rb_erase_get_rebalance(node, root);
    if (rebalance) {
        rb_erase_rebalance(rebalance, root);
    }
}






