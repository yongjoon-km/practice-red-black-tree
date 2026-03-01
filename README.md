# Red Black Tree Practice

I created red black tree as a practice here.
First I started to create red-black tree by learning from GeeksForGeeks.

[GeeksForGeeks red black tree](https://www.geeksforgeeks.org/dsa/introduction-to-red-black-tree/)

I implemented red black tree with recursive approach in C.
Insertion is easy but Deletion is quite hard and see code in the reference lot.

After implementing first version, I found red black tree implementation in linux.
I assume the code does not differ much but it does.

There are three things that I learned from linux codebase.

1. The rbtree node doesn't contain a value but only pointers.

My first implementation has int value in rbtree node for test purpose and simple
implementation. But in linux codebase, I couldn't find value of the node in struct.

The rbtree is contained by actual data structure rather include data structure in the node.
But developer like me (Java background) wonders how rbtree node is reference to actual
data instance who contains rbtree node? 

The linux uses container_of and offsetof macro. This macro allows us to find data
instance by calculating point arithmetic from rbtree node. for example, let's say
there is a data like the below.

```c
struct int_node {
    int val;
    struct rb_node node;
}
```

If I use container_of I can get int_node pointer from rb_node. See the below code.
The container_of gives us flexibility to extract data structure from rb_node structure.
The rb_node doesn't need to consider what is actual data referring to.

```c
struct int_node* find_int_node(struct rb_node* rb) {
    struct int_node* i_node = container_of(rb, struct int_node, node);
    return i_node;
}
```


2. The rbtree node color is compacted in the parent pointer value.

The below is rb_node structure defined in linux. Note that there is not single
color variable but __rb_parent_color. I thought it means color of parent node and
wondered why the hell rb_node has color of parent? It turns out it is variable
of parent pointer + node color.

```c
struct rb_node {
	unsigned long  __rb_parent_color;
	struct rb_node *rb_right;
	struct rb_node *rb_left;
} __attribute__((aligned(sizeof(long))));
```

This is possible because the memory of rb_node is aligned by size of long type.
So the parent pointer allows 00 or 000 ending in actual value. Since we need only
Red or Black we can represent this with 1 bit.


3. Insertion and Deletion is done with for loop.

In GeeksForGeeks implementation or other in internet uses recursive approach a lot.
But in linux they use for loop based approach. 

When I first see the code, It was really hard to understand even there is well
documented comment. Still I couldn't rewrite the code without seeing the actual logic.
Not only that, If I change the order of oneline (thought it can be extracted in the later logic)
would raise segmentation fault.
