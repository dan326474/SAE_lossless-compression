#ifndef HUFFMANLIB_H
#define HUFFMANLIB_H

#include <stdio.h>
#include <stddef.h>

typedef struct {
    unsigned char key;
    size_t val;         //like int; cannot be <0; best use for sizes/counts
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
    unsigned char ch; //leaves only
    char *code;
    Node *left;
    Node *right;
};

typedef struct {
    Node **items;
    size_t size;
    size_t capacity;
} Queue;

Dictionary *create_dictionary();
int new_entry(Dictionary *dict, unsigned char c);
int increment(Dictionary *dict, unsigned char c);
int increase_dict(Dictionary *dict);

int create_queue(Queue *queue, const Dictionary *dict);
void bubble_sort(Queue *queue);
void swap_nodes(Node **a, Node **b);

int create_tree(Queue *queue);

int zip(FILE *input, Dictionary *dict, FILE *output);
int read_file(FILE *input, Dictionary *dict);
int encode_file(FILE *input, Node *ROOT, FILE *output);
int encode_leaves(Node *node, char path[], size_t  depth);
const char *find_code(const Node *node, unsigned char c);

typedef struct {
    FILE *file;
    unsigned char buffer;   //bits waiting to be written / read
    int count;              //number of bits in buffer
} BitWriter;

typedef BitWriter BitReader;

int write_bit(BitWriter *bw, int bit);
int write_byte(BitWriter *bw, unsigned char c);
int flush_bits(BitWriter *bw);
int read_bit(BitReader *br);
int read_byte(BitReader *br);

int write_tree(BitWriter *bw, const Node *node);
Node *read_tree(BitReader *br);
void free_tree(Node *node);

int encode_file_bits(FILE *input, Node *root, size_t nb_chars, FILE *output);
int unzip(FILE *input, FILE *output);

#endif