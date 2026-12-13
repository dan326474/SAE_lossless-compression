#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include "huffmanlib.h"
int main(int argc, char *argv[]){
    if (argc != 4 || (strcmp(argv[1], "zip") != 0 && strcmp(argv[1], "unzip") != 0)){
        fprintf(stderr, "usage: %s zip|unzip <input> <output>\n", argv[0]);
        return 1;
    }

    FILE *input = fopen(argv[2], "rb");
    if (!input){
        perror(argv[2]);
        return 1;
    }

    struct stat input_info, output_info;

    if (stat(argv[2], &input_info) == 0 &&
        stat(argv[3], &output_info) == 0 &&
        input_info.st_dev == output_info.st_dev &&
        input_info.st_ino == output_info.st_ino) {
        fprintf(stderr, "input and output refer to the same file\n");
        fclose(input);
        return 1;
    }

    FILE *output = fopen(argv[3], "wb");
    if (!output){ perror(argv[3]);
        fclose(input);
        return 1;
    }

    int r;
    if (strcmp(argv[1], "zip") == 0){
        Dictionary *dict = create_dictionary();
        if (dict == NULL)
            r = 1;
        else{
            r = zip(input, dict, output);
            free(dict->alphabet);
            free(dict);
        }
    }
    else r = unzip(input, output);

    fclose(input);
    fclose(output);

    if (r != 0) fprintf(stderr, "error\n");
    
    return r;
}
