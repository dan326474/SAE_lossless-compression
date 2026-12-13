#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "huffmanlib.h"
int main(int argc, char *argv[]){
    if (argc != 4 || (strcmp(argv[1], "zip") != 0 && strcmp(argv[1], "unzip") != 0)){
        fprintf(stderr, "usage: %s zip|unzip <input> <output>\n", argv[0]); return 1; }
    FILE *in = fopen(argv[2], "rb"); if (!in){ perror(argv[2]); return 1; }
    FILE *out = fopen(argv[3], "wb"); if (!out){ perror(argv[3]); fclose(in); return 1; }
    int r;
    if (strcmp(argv[1], "zip") == 0){
        Dictionary *dict = create_dictionary();
        if (dict == NULL) r = 1; else { r = zip(in, dict, out); free(dict->alphabet); free(dict); }
    } else r = unzip(in, out);
    fclose(in); fclose(out);
    if (r != 0) fprintf(stderr, "error\n");
    return r;
}
