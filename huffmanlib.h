#ifndef HUFFMANLIB_H
#define HUFFMANLIB_H

#include <stdio.h>
#include <stddef.h>

typedef struct {
    char key;
    size_t val;        //like int; cannot be <0; best use for sizes/counts
} Entry;

typedef struct {
    Entry *alphabet;
    size_t size;
    size_t capacity;
} Dictionary;

typedef struct Node Node;

struct Node {
    int is_leaf;
    size_t freq;
    char chara;    //leaves only
    Node *left;
    Node *right;
};

typedef struct {
    Node **items;
    size_t size;
    size_t capacity;
} Queue;

Dictionary *create_dictionary();
int new_entry(Dictionary *dict, char c);
int increment(Dictionary *dict, char c);
int increase_dict(Dictionary *dict);

int create_queue(Queue *queue, const Dictionary *dict);
void bubble_sort(Queue *queue);
void swap_nodes(Node **a, Node **b);

int create_tree(Queue *queue);

int zip(FILE *input, Dictionary *dict, FILE *output);
int read_file(FILE *input, Dictionary *dict);

#endif