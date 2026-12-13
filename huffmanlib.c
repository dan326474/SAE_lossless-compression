#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "huffmanlib.h"

#define INITIAL_DICT_CAPACITY 8     //arbitrary value
#define MAX_PATH 256                //max code length (255 bits + '\0')

Dictionary *create_dictionary(){
    Dictionary *new_dictionary = malloc(sizeof(Dictionary));
    if (new_dictionary == NULL) return NULL;
    new_dictionary->alphabet = NULL;
    new_dictionary->size = 0;
    new_dictionary->capacity = 0;
    return new_dictionary;
}

/*takes a char and creates new entry in dict for said char*/
int new_entry(Dictionary *dict, unsigned char c){
    if (dict->size == dict->capacity && increase_dict(dict) != 0)
        return 1;                               //failed for allocate memory for c
    

    Entry new_char;
    new_char.key = c;
    new_char.val = 1;

    dict->alphabet[dict->size] = new_char;
    dict->size++;

    return 0;
}

int increase_dict(Dictionary *dict){
    size_t new_capacity;
    if (dict->capacity  == 0) new_capacity = INITIAL_DICT_CAPACITY;
    else new_capacity = dict->capacity * 2;     //doubles dict capacity if full AND not a fresh dict
       
    Entry *new_alphabet = realloc(dict->alphabet, new_capacity * sizeof(*dict->alphabet));  //allocs new_capacity to alphabet
       
    if (new_alphabet == NULL) return 1;         //realloc failed; no changes
    
    dict->alphabet = new_alphabet;
    dict->capacity = new_capacity;
    
    return 0;
}

/*increases count for existing entry in dict*/
int increment(Dictionary *dict, unsigned char c){
    for (int i = 0; i < dict->size; i++){
        if (dict->alphabet[i].key == c){
            dict->alphabet[i].val++;
            return 0;               //found an entry for c
        }
    } 
    return 1;                       //c not found
}

int read_file(FILE *input, Dictionary *dict){
    int ch;
    while ((ch = fgetc(input)) != EOF){
        if (increment(dict, (unsigned char)ch) != 0){        //attempts to find an entry to increment
            if (new_entry(dict, (unsigned char)ch) != 0)     //attempts to create a new entry if c not found
                return 1;                           //failed both attempts
        }
    }

    /*file reading error => fgetc returns EOF => dict->size == 0 if it happens at start*/
    if (ferror(input)) return 1;

    return 0;                                       //read whole file successfully
}

void swap_nodes(Node **a, Node **b){                //called for sorting
    Node *temp = *a;
    *a = *b;
    *b = temp;
}

void bubble_sort(Queue *queue) {
    for (int i = 0; i < queue->size; i++){
        for (int j = 1; j < queue->size - i; j++){  //queue->items[i] onwards already sorted
            if (queue->items[j - 1]->freq > queue->items[j]->freq)
                swap_nodes(&queue->items[j - 1], &queue->items[j]);
        }
    }
}

/*creates queue from dict*/
int create_queue(Queue *queue, const Dictionary *dict){
    queue->items = malloc(dict->size * sizeof(*queue->items));
    if (queue->items == NULL)  return 1;

    queue->capacity = dict->size;
    queue->size = 0;

    for (int i = 0; i < dict->size; i++){
        Node *new_node = malloc(sizeof *new_node);
        if (new_node == NULL) return 1;

        new_node->ch = dict->alphabet[i].key;
        new_node->freq = dict->alphabet[i].val;
        new_node->is_leaf = 1;
        new_node->left = NULL;
        new_node->right = NULL;

        queue->items[i] = new_node;
        queue->size++;                                      //i = queue->size - 1
    }

    bubble_sort(queue);

    return 0;
}

/*loops on queue to create tree; queue->items[0] becomes the root*/
int create_tree(Queue *queue){
    while (queue->size > 1){
        Node *right = queue->items[0];
        Node *left = queue->items[1];

        for (int i = 2; i < queue->size; i++)              //removes new nodes from queue
            queue->items[i - 2] = queue->items[i];
        queue->size -= 2;

        Node *parent = malloc(sizeof *parent);
        if (parent == NULL) return 1;

        parent->is_leaf = 0;
        parent->freq = right->freq + left->freq;
        parent->left = left;
        parent->right = right;

        queue->items[queue->size] = parent;
        queue->size++;
        bubble_sort(queue);
    }
    
    return 0;
}

/*recursive helper, encodes every leaf in tree*/
int encode_leaves(Node *node, char path[], size_t  depth){
    if (node == NULL) return 1;

    if (node->is_leaf == 1){                        //base case: leaf found
        if (depth == 0)                             //edge case: tree has one leaf
            path[depth++] = '0';                     

        path[depth] = '\0';                         //terminates path
        /*code in path[0] to path[depth - 1]
          '\0' in path[depth]*/

        /*if we malloc(depth), we'll only have space for the code (0 to depth - 1)*/
        node->code = malloc(depth + 1);             //+1 for '\0'
        if (node->code == NULL) return 1;

        /*works like for (int i = 0; i <= depth; i++) node->code[i] = path[i];*/
        memcpy(node->code, path, depth + 1);        //copies (depth + 1) bytes from path to node->code
        return 0;
    }

    /*not reached leaf yet*/
    /*visits both children; left gets 0, right gets 1
      depth keeps track of how long the code is*/
    path[depth] = '0';                                   //left turn, writes 0
    if (encode_leaves(node->left, path, depth + 1) != 0) //depth += 1
        return 1;
    
    path[depth] = '1';                                   //right turn, writes 1
    return encode_leaves(node->right, path, depth + 1);  //depth += 1
}

/*helps encode_file find corresponding leaves; returns code*/
const char *find_code(const Node *node, unsigned char c){
    if (node == NULL) return NULL;

    if (node->is_leaf == 1){
        if (node->ch == c) return node->code;       //leaf found should correspond
        return NULL;                                //need to return; can't go lower than leaf
    }

    const char *code = find_code(node->left, c);    //takes left turn
    if (code != NULL) return code;

    return find_code(node->right, c);               //takes right turn
}

/*reads file sequentially, encodes the entire string*/
int encode_file(FILE *input, Node *root, FILE *output){
    int c;

    while ((c = fgetc(input)) != EOF){
        const char *code = find_code(root, (unsigned char)c);
        if (code == NULL) return 1;                 //no code found for c

        for (int i = 0; code[i] != '\0'; i++){      //starts writing compressed file
            if (fputc(code[i], output) == EOF)
                return 1;                           //fputc returns EOF if write failed
        }
    }

    if (ferror(input) || ferror(output)) return 1;  // ferror(input) != 0 if input error; same for output
    return 0;
}

/*takes a file in and spits a compressed file out; returns error code*/
int zip(FILE *input, Dictionary *dict, FILE *output){
    if (read_file(input, dict) != 0) return 1;      //attempts to read file

    /*empty file causes fgetc == EOF => dict->size == 0*/
    if (dict->size == 0) return 1;

    Queue queue = {0};
    if (create_queue(&queue, dict) != 0) return 1;  //attempts to create queue

    if (create_tree(&queue) != 0) return 1;         //attempts to create tree
    Node *root = queue.items[0];

    char path[MAX_PATH];
    if (encode_leaves(root, path, 0) != 0) return 1;    //attempts to encode leaves
    
    /*fseek(input, 0, SEEK_SET): rewinds file position of input to start (i.e. offset = 0)
      returns 0 if success
      read_file already reachhed EOF before*/
    if (fseek(input, 0, SEEK_SET) != 0) return 1;       
    size_t nb_chars = 0;                            //total number of chars in input
    for (size_t i = 0; i < dict->size; i++)
        nb_chars += dict->alphabet[i].val;

    if (encode_file_bits(input, root, nb_chars, output) != 0){
        free_tree(root);
        free(queue.items);
        return 1;
    }

    free_tree(root);
    free(queue.items);
    return 0;                                       //nothing failed thank god
}

/* ===== bits, tree storage, decoding ===== */

/*adds one bit to buffer; writes a byte once 8 bits are stored*/
int write_bit(BitWriter *bw, int bit){
    bw->buffer = (bw->buffer << 1) | (bit & 1);
    bw->count++;
    if (bw->count == 8){
        if (fputc(bw->buffer, bw->file) == EOF) return 1;
        bw->buffer = 0;
        bw->count = 0;
    }
    return 0;
}

/*writes the 8 bits of a byte, most significant first*/
int write_byte(BitWriter *bw, unsigned char c){
    for (int i = 7; i >= 0; i--)
        if (write_bit(bw, (c >> i) & 1) != 0) return 1;
    return 0;
}

/*writes last incomplete byte, padded with 0s on the right*/
int flush_bits(BitWriter *bw){
    if (bw->count == 0) return 0;
    bw->buffer <<= (8 - bw->count);
    if (fputc(bw->buffer, bw->file) == EOF) return 1;
    bw->buffer = 0;
    bw->count = 0;
    return 0;
}

/*returns 0 or 1, or -1 if end of file*/
int read_bit(BitReader *br){
    if (br->count == 0){
        int c = fgetc(br->file);
        if (c == EOF) return -1;
        br->buffer = (unsigned char)c;
        br->count = 8;
    }
    br->count--;
    return (br->buffer >> br->count) & 1;
}

int read_byte(BitReader *br){
    int c = 0;
    for (int i = 0; i < 8; i++){
        int bit = read_bit(br);
        if (bit == -1) return -1;
        c = (c << 1) | bit;
    }
    return c;
}

/*preorder: leaf = 1 + 8 bits of the char ; internal node = 0 then left then right*/
int write_tree(BitWriter *bw, const Node *node){
    if (node->is_leaf){
        if (write_bit(bw, 1) != 0) return 1;
        return write_byte(bw, node->ch);
    }
    if (write_bit(bw, 0) != 0) return 1;
    if (write_tree(bw, node->left) != 0) return 1;
    return write_tree(bw, node->right);
}

Node *read_tree(BitReader *br){
    int bit = read_bit(br);
    if (bit == -1) return NULL;
    Node *node = calloc(1, sizeof *node);
    if (node == NULL) return NULL;
    if (bit == 1){
        int c = read_byte(br);
        if (c == -1){ free(node); return NULL; }
        node->is_leaf = 1;
        node->ch = (unsigned char)c;
        return node;
    }
    node->left = read_tree(br);
    node->right = read_tree(br);
    if (node->left == NULL || node->right == NULL) return NULL;
    return node;
}

void free_tree(Node *node){
    if (node == NULL) return;
    free_tree(node->left);
    free_tree(node->right);
    if (node->is_leaf) free(node->code);
    free(node);
}

/*header = number of chars (8 bytes) + tree; then data bits*/
int encode_file_bits(FILE *input, Node *root, size_t nb_chars, FILE *output){
    uint64_t n = nb_chars;
    if (fwrite(&n, sizeof n, 1, output) != 1) return 1;
    BitWriter bw = {output, 0, 0};
    if (write_tree(&bw, root) != 0) return 1;
    int c;
    while ((c = fgetc(input)) != EOF){
        const char *code = find_code(root, (unsigned char)c);
        if (code == NULL) return 1;
        for (int i = 0; code[i] != '\0'; i++)
            if (write_bit(&bw, code[i] == '1') != 0) return 1;
    }
    if (flush_bits(&bw) != 0) return 1;
    if (ferror(input) || ferror(output)) return 1;
    return 0;
}

int unzip(FILE *input, FILE *output){
    uint64_t nb_chars;
    if (fread(&nb_chars, sizeof nb_chars, 1, input) != 1) return 1;
    BitReader br = {input, 0, 0};
    Node *root = read_tree(&br);
    if (root == NULL) return 1;
    for (uint64_t i = 0; i < nb_chars; i++){
        const Node *node = root;
        while (!node->is_leaf){
            int bit = read_bit(&br);
            if (bit == -1){ free_tree(root); return 1; }
            node = bit ? node->right : node->left;
        }
        if (fputc(node->ch, output) == EOF){ free_tree(root); return 1; }
    }
    free_tree(root);
    return 0;
}
