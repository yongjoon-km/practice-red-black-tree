#include <stdio.h>
#include <stdlib.h>
#include "rbtree.h"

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
    printf("%s%d\n", rb_is_red(node) ? "R" : "B", in -> val);
}

void write_int_node(FILE* fptr, struct rb_node* node) {
    if (node == NULL) {
        fprintf(fptr, "NULL\n");
        return;
    }
    struct int_node* in = container_of(node, struct int_node, node);
    fprintf(fptr, "%s%d\n", rb_is_red(node) ? "R" : "B", in -> val);
}

void print_int_node_tree(struct rb_node* node) {
    print_int_node(node);
    if (node != NULL) {
        print_int_node_tree(node -> rb_left);
        print_int_node_tree(node -> rb_right);
    }
}

void write_int_node_tree(FILE* fptr, struct rb_node* node) {
    write_int_node(fptr, node);
    if (node != NULL) {
        write_int_node_tree(fptr, node -> rb_left);
        write_int_node_tree(fptr, node -> rb_right);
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

int main(int argc, char* argv[]) {
    printf("hello world\n");

    struct int_node_meta im = {{NULL}};

    char* file_num = argv[1];
    char input_file[100];
    char output_file[100];
    char actual_file[100];
    sprintf(input_file, "sample/%s.input", file_num);
    sprintf(output_file, "sample/%s.output", file_num);
    sprintf(actual_file, "sample/%s.actual", file_num);

    FILE *fptr = fopen(input_file, "r");

    if (fptr == NULL) {
        printf("sample file %s not found\n", file_num);
        return -1;
    }

    char instruction;
    int value;

    while (fscanf(fptr, "%c%d\n", &instruction, &value) == 2) {
        switch(instruction) {
            case 'I':
                create_new_int_node(value, &im);
            break;
            case 'D':
                rb_erase(search(&im.root, value), &im.root);
            break;
            default:
            break;
        }
    }
    fclose(fptr);

    // 1. store output tree inorder representation to the file and call diff (file == file)
    fptr = fopen(actual_file, "w");
    write_int_node_tree(fptr, im.root.node);
    fclose(fptr);

    char command[100];
    sprintf(command, "diff %s %s", output_file, actual_file);

    int status = system(command);

    if (status == 0) {
        printf("The tree is created correctly\n");
    } else {
        printf("Something wrong in your tree\n");
    }

    return 0;
}
