/*
 * interpreter.c - driver program for the recursive descent parser.
 * This file manages input and output file processing, reads
 * each line of source input, initializes tokenization, and
 * invokes the parser starting with the appropriate non-terminal.
 * Valid expressions are evaluated and written to the output file,
 * while syntax or parsing errors are reported accordingly.
 *
 * @author Jenna Crutchfield and Noah Prohl 
 * @version April 29,2026
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tokenizer.h"
#include "parser.h"

/*Points to the current input line being processed.*/
extern char *line;
/**
 * Reads expressions/statements from an input file,
 * parses each line using the parser, and writes the result to an
 * output file.
 *
 * @param argc command line arguments
 * @param argv[] array of character strings 
 *
 * @return EXIT_SUCCESS if the program runs normally.
 * @return EXIT_FAILURE if the wrong number of arguments is given
 *   or if a file cannot be opened.
 */
int main(int argc, char *argv[]) {
    char input_line[LINE];
    char token[TSIZE];
    FILE *in_file;
    FILE *out_file;

    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_file> <output_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    in_file = fopen(argv[1], "r");
    if (in_file == NULL) {
        perror("Error opening input file");
        return EXIT_FAILURE;
    }

    out_file = fopen(argv[2], "w");
    if (out_file == NULL) {
        perror("Error opening output file");
        fclose(in_file);
        return EXIT_FAILURE;
    }

    int statment_count = 0;
    while (fgets(input_line, LINE, in_file) != NULL) {
        line = input_line;
        if (!get_token(token) || token[0] == '\0'){
            continue; // Skip empty lines
        }

        statment_count++;
        int value = bexpr(token);
        if (error_kind == 0){
            fprintf(out_file, "%s", input_line);
            fprintf(out_file, "Syntax OK\n");
            fprintf(out_file, "Value is %d\n\n", value);
        }else if(error_kind == 1){
            fprintf(out_file, "%s", input_line);
            fprintf(out_file, "%s\n\n", error_message);
        } else {
            fprintf(out_file, "%s", input_line);
            fprintf(out_file, "%s\n", error_message);
            fprintf(out_file, "Syntax Error\n\n");
        }
    

    }
}
