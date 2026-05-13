/**
 * Header file for the tokenizer project 
 * @author Wyatt Belcher
 * @author Jenna Crutchfield
 * @version 4/10/2026
 */
#ifndef TOKENIZER_H
#define TOKENIZER_H

/* Constants */
#define LINE 100
#define TSIZE 20
#define TRUE 1
#define FALSE 0


  /* Function Declarations*/
int get_token(char *);  
int is_white(char ch);
int is_int_literal(const char *token);
const char *classify(const char *token);
void print_token(FILE* out_file, int count, char* token, const char* type);
void print_error(FILE* out_file, char *token);
const char* is_single(const char* token);
int multi_char(char* token_ptr);

#endif






