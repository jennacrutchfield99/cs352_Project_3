/**
 * tokenizer.c - A simple token recognizer.
 *
 * NOTE: The terms 'token' and 'lexeme' are used interchangeably in this
 *       program.
 *
 * @author Wyatt Belcher | Jenna Crutchfield | Dr. Holliday
 * @version April 10, 2026
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "tokenizer.h"
#include <ctype.h>

// global variables
char *line;             // Global pointer to line of input

// (optional) can declare some additional variable if you want to

/**
* add comment
*/
// int main(int argc, char* argv[]) {
//    char  token[TSIZE];      /* Spot to hold a token, fixed size */
//    char  input_line[LINE];  /* Line of input, fixed size        */
//    FILE  *in_file = NULL;        /* File pointer                     */
//    FILE  *out_file = NULL;
//      //line_count;       /* Number of lines read             */
//          //start,    /* is this the start of a new statement? */
//    int count;             /* count of tokens                  */


//   if (argc != 3) {
//     printf("Usage: tokenizer <inputFile>  <outputFile>\n");
//     exit(1);
//   }

//   in_file = fopen(argv[1], "r");
//   if (in_file == NULL) {
//     fprintf(stderr, "ERROR: could not open %s for reading\n", argv[1]);
//     exit(1);
  
//   }

//   out_file = fopen(argv[2], "w");
//   if (out_file == NULL) {
//     fprintf(stderr, "ERROR: could not open %s for writing\n", argv[2]);
//     exit(1);
//   }

//    // (optional) can add some code here if you want some here
 
//    int statement_count = 0;
//    count = 0;
//    while (fgets(input_line, LINE, in_file) != NULL)
//    {
//       line = input_line;  // Sets a global pointer to the memory location
//                            // where the input line resides.
//       // Add code here. Keep this file no longer than 50 lines of code.
//       // Use helper functions.

//       //only do anything if the line was not empty
//       //get tokens from the line
//       while(get_token(token)){
//          const char *type = classify(token);
//          if(strcmp(type, "ERROR")==0){
//             print_error(out_file, token);
//             break;
//          }else{
//             //if we have the first lexeme, print the Statement = n thing
//             if(count==0){
//                statement_count++;
//                fprintf(out_file, "Statement #%d\n", statement_count);
   
//             }
//             print_token(out_file, count, token, type);
//             count++;
//          }
//          //if ';' we need to start statemtn over
//          if(strcmp(type, "SEMI_COLON")==0){
//             fprintf(out_file, "--------------------------------------\n");
//             count=0;
//          }
//       }  

//    }

//    fclose(in_file);
//    fclose(out_file);
//    return 0;
// }
/**
 * print errors like specified
 * 
 * @param out_file - pointer to the file to print to 
 * 
 * @param error_lexeme - the string of the error to print
 */
void print_error(FILE* out_file, char* error_lexeme){
   fprintf(out_file, "===> %s\n", error_lexeme);
   fprintf(out_file, "Lexical Error: not a lexeme\n");
}

/**
 * Prints out a tokem like specified
 * 
 * @param count - # of which token we are on
 * @param token - the actual token text
 * @param type - the "type" lexeme of the token
 */
void print_token(FILE* out_file, int count, char* token, const char* type){

   //an or a
   char an_or_a[3] = "a";
   char vowel_or_not = type[0];
   if(vowel_or_not == 'A' || vowel_or_not == 'E'|| vowel_or_not == 'I'
      || vowel_or_not == 'O'|| vowel_or_not == 'U'){
      
      strcpy(an_or_a, "an");

   }

   fprintf(out_file, "Lexeme %d is %s and is %s %s\n", count, token, an_or_a, type);
}

/**
* Reads the next token from the input line and checks for white space, 
* if the end of the line was reached, if the next sequence of characters
* are digits, and recognizes multi-character operators.
* Stores token in array.
* @param token_ptr An array where the extracted token will be stored.
*/
int get_token(char *token_ptr){
   int i = 0;

   // ignores white space
   while (is_white(*line)) {
      line++;
   }
   // checks if the line has ended
   if (*line == '\0') {
      token_ptr[0] = '\0';
      return FALSE;
   }

   // checks if token is a number, keeps reading until non-number
   if (isdigit((unsigned char) *line)) {
      while (isdigit((unsigned char) *line)) {
         //it does the i then the ++
         token_ptr[i++] = *line++;
      }
      token_ptr[i] = '\0';
      return TRUE;
   }
   // checks for multi-character operators
   if (multi_char(token_ptr)) return TRUE;
   // checks for single-character tokens

   token_ptr[0] = *line;
   token_ptr[1] = '\0';
   if (*line != '\0') {
      line++;
   }
   
   return TRUE;
}

/**
 * Trying to get a multi-char lexeme lie <=
 * @param token_ptr - a pointer to the current token
 * @returns 1 if found, 0 if did not
 * 
 */
int multi_char(char* token_ptr){
   if (line[0] != '\0' && line[1]!= '\0') {
      if (*line == '<' && *(line + 1) == '=') {
         token_ptr[0] = '<';
         token_ptr[1] = '=';
         token_ptr[2] = '\0';
         line += 2;
         return TRUE;
      } else if (*line == '>' && *(line + 1) == '=') {
         token_ptr[0] = '>';
         token_ptr[1] = '=';
         token_ptr[2] = '\0';
         line += 2;
         return TRUE;
      } else if (*line == '=' && *(line + 1) == '=') {
         token_ptr[0] = '=';
         token_ptr[1] = '=';
         token_ptr[2] = '\0';
         line += 2;
         return TRUE;
      } else if (*line == '!' && *(line + 1) == '=') {
         token_ptr[0] = '!';
         token_ptr[1] = '=';
         token_ptr[2] = '\0';
         line += 2;
         return TRUE;
      }
   } 
   return FALSE;
}
/** 
* Checks for whitespace caused by a space, tab, or new line
*
* @param ch The character to be checked
* @return TRUE if the character is whitespace, FALSE otherwise
*/
int is_white(char ch) {
   int result = FALSE;
   //we dont need the /r but just in case
   if (ch == ' ' || ch == '\t' || ch == '\n'|| ch == '\r') {
      result = TRUE;
   }
   return result;
} 
/**
* Determines whether a given string represents a valid integer literal
* (consists of one or more digit characters (0–9) and is not empty).
*
* @param token String to be checked
* @return TRUE if the string contains only digits and is non-empty;
*         otherwise FALSE.
*/
int is_int_literal(const char *token) {
   int i = 0;
   int result = TRUE;

   // check for valid token
   if(token[0] == '\0') {
      result = FALSE;
   }
   // check each token in the string until reaching null character
   while (token[i] != '\0') {
      // check if token is a digit between 0 and 9
      if (!isdigit((unsigned char) token[i])) {
         result = FALSE;
      }
      i++;
   }
   return result;
}
/**
* Classifies a token and returns its corresponding type as a string.
* If the token does not match any known category, the function
* returns "ERROR".
*
* @param token String to be checked
* @return A string indicating the token type.
*/
const char *classify(const char *token) {
   const char *type = "ERROR"; // assume invalid

   // checks if integer
   if (is_int_literal(token)) {
      type = "INT_LITERAL";   
   // if token exists (is not null character)
   } else if (token[1] == '\0') {
      // checks for each case of a single-character operator
      // and maps characters to token types
      type = is_single(token);
   // checks if multi-character operator
   // and maps characters to token types
   } else if (token[2] == '\0') {
      if(strcmp(token, "<=") == 0) {
         type = "LESS_THAN_OR_EQUAL_OP";
      }else if(strcmp(token, ">=") == 0) {
         type = "GREATER_THAN_OR_EQUAL_OP";
      }else if(strcmp(token, "==") == 0) {
         type = "EQUALS_OP";
      }else if(strcmp(token, "!=") == 0) {
         type = "NOT_EQUALS_OP";
      }
   }
   return type;
}

/**
 * classifies a token of a single length
 * 
 * @param token - the token to classify
 * @returns type - the lexeme of the token
 */
const char* is_single(const char* token){
   const char* type = "ERROR";
   switch (token[0]) {
      case '+':
         type = "ADD_OP";
         break;
      case '-':
         type = "SUB_OP";
         break;
      case '*':
         type = "MULT_OP";
         break;
      case '/':
         type = "DIV_OP";
         break;
      case '(':
         type = "LEFT_PAREN";
         break;
      case ')':
         type = "RIGHT_PAREN";
         break;
      case '^':
         type = "EXPON_OP";
         break;
      //case '=':
        // type = "ASSIGN_OP";
        // break;
      case '<':
         type = "LESS_THAN_OP";
         break;
      case '>':
         type = "GREATER_THAN_OP";
         break;
      //case '!':
       //  type = "NOT_OP";
        // break;
      case ';':
         type = "SEMI_COLON";
         break;
   }
   return type;
}
