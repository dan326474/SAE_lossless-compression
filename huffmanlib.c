#include <stdio.h>
#include <stdlib.h>
#include "huffmanlib.h"

#define INITIAL_DICT_CAPACITY 8     //arbitrary

Dictionary *create_dictionary(){
    Dictionary *new_dictionary = malloc(sizeof(Dictionary));
    if (new_dictionary == NULL) return NULL;
    new_dictionary->alphabet = NULL;
    new_dictionary->size = 0;
    new_dictionary->capacity = 0;
    return new_dictionary;
}

int new_entry(Dictionary *dict, char c){
    if (dict->size == dict->capacity && increase_dict(dict) != 0){
        perror("Failed allocation");
        return 1;
    }

    Entry new_char;
    new_char.key = c;
    new_char.val = 1;

    dict->alphabet[dict->size] = new_char;
    dict->size++;

    return 0;
}

int increase_dict(Dictionary *dict){      //if dict full
    size_t new_capacity;
    if (dict->capacity  == 0) new_capacity = INITIAL_DICT_CAPACITY;
    else new_capacity = dict->capacity * 2;     //doubles dict capacity if full AND not a fresh dict
       
    Entry *new_alphabet = realloc(dict->alphabet, new_capacity * sizeof(*dict->alphabet));      //allocs new_capacity to alphabet
       
    if (new_alphabet == NULL) return 1;     //realloc failed; no changes
    
    dict->alphabet = new_alphabet;
    dict->capacity = new_capacity;
    
    return 0;
}

int increment(Dictionary *dict, char c){
    for (int i = 0; i < dict->size; i++){
        if (dict->alphabet[i].key == c){
            dict->alphabet[i].val++;
            return 0;
        }
    } 
    return 1;   //if c not found
}

void read_file(FILE *input, Dictionary *dict){
    int ch;
    while ((ch = fgetc(input)) != EOF){
        if (increment(dict, (char)ch) != 0)
            new_entry(dict, (char)ch);
    }
}

void bubble_sort(Dictionary *dict) {
    for (int i = 0; i < dict->size; i++) {
        for (int j = 1; j < dict->size - i; j++) {
            if (dict->alphabet[j - 1].val > dict->alphabet[j].val) {
                Entry temp = dict->alphabet[j - 1];
                dict->alphabet[j - 1] = dict->alphabet[j];
                dict->alphabet[j] = temp;
            }
        }
    }
}

int create_queue(Queue *queue, const Dictionary *dict){
    for (int i = 0; i < dict->size; i++){
        Node *new_node = malloc(sizeof(*new_node));
        if (new_node == NULL) return 1;

        new_node->chara = dict->alphabet[i].key;
        new_node->freq = dict->alphabet[i].val;
        new_node->is_leaf = 1;
        new_node->left = NULL;
        new_node->right = NULL;

        queue->items[i] = new_node;
    }

    queue->size = dict->size;
    queue->capacity = dict->capacity;

    return 0;
}

int create_tree(Queue *priority_queue, Node *root){
    for (int i = 0; i < priority_queue->size - 1; i++){
        
    }
    //incomplete
    return 0;
}

int zip(FILE *input, Dictionary *dict, FILE *output){   //takes a file in and spits a compressed file out
    read_file(input, dict);
    bubble_sort(dict);
    Queue priority_queue = {0};
    create_queue(&priority_queue, dict);
}
