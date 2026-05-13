/*
 * parser.c - recursive descent parser for a simple expression language.
 * Most of the functions in this file model a non-terminal in the
 * grammar listed below. Modeling the non-terminal means that
 * the function body executes in C code conceptually like the
 * RHS (Right Hand Side) of the production rules that have that
 * non-terminal as its LHS (Left Hand Side). Thus, non-terminals
 * in the RHS cause calls to the corresponding functions. Terminals
 * in the RHS (that is, lexemes) require matching with the current
 * lexeme returned from the tokenizer.
 *
 * @author William Kreahling and Mark Holliday
 * @author Jenna Crutchfield and Noah Prohl 
 * @version April 29,2026
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include "tokenizer.h"
#include "parser.h"

/*
 * <bexpr> ::= <expr> ;
 * <expr> ::=  <term> <ttail>
 * <ttail> ::=  (+ | -) <term> <ttail> | e
 * <term> ::=  <stmt> <stail>
 * <stail> ::=  (* | /) <stmt> <stail> | e
 * <stmt> ::=  <factor> <ftail>
 * <ftail> ::=  (< | > | <= | >= | != | ==) <factor> <ftail> | e
 * <factor> ::=  <expp> ^ <factor> | <expp>
 * <expp> ::=  ( <expr> ) | <num>
 * <num> ::=  {0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9}+
 */

int error_kind;
char* error_message;

/**
 * Advances to the next token in the input and checks for lexical errors. 
 * If the token is invalid, it sets the appropriate error kind and message.
 * @param token: the line being read
 */
static void advance(char *token) {
   get_token(token);
   if (token[0] != '\0' && strcmp(classify(token), "ERROR") == 0) {
      error_kind = 1; // Set error kind for invalid token
      error_message = "Lexical Error: not a lexeme";
   }

}


/**
 * <expr> -> <term> <ttail>
 * The function for the non-terminal <expr> that views
 * the expression as a series of terms and addition and
 * subtraction operators.
 * @param token: the line being read
 * @return: the number of the evaluated expression or an error
 */
int expr(char *token)
{
   int subtotal = term(token);
   if (subtotal == ERROR)
      return subtotal;
   else
      return ttail(token, subtotal);
}

/**
 * <ttail> -> <add_sub_tok> <term> <ttail> | e
 * The function for the non-terminal <ttail> that is the
 * the rest of an arithmetic expression after the initial
 * term. So it expects an addition or subtraction operator
 * first or the empty string. 
 * @param token: the line being read
 * @param subtotal: the number we have evaluated up to this
 *                  point
 * @return: the number of the evaluated expression or an error
 */
int ttail(char *token, int subtotal)
{
   int term_value;

   if (!strncmp(token, "+", 1))
   {
      add_sub_tok(token);
      term_value = term(token);

      // if term returned an error, give up otherwise call ttail
      if (term_value == ERROR)
         return term_value;
      else
         return ttail(token, (subtotal + term_value));
   }
   else if(!strncmp(token, "-", 1))
   {
      add_sub_tok(token);
      term_value = term(token);

      // if term returned an error, give up otherwise call ttail
      if (term_value == ERROR)
         return term_value;
      else
         return ttail(token, (subtotal - term_value));
   }
   /* empty string */
   else
      return subtotal;
}


//My code starts here


/**
 * <term> -> <stmt> <stail>
 * The function for the non-terminal <term> that views
 * the expression as a series of statements and
 * multiplication and division operators.
 * @param token: the line being read
 * @return: the number of the evaluated term or an error
 */
int term(char *token)
{
   int subtotal = stmt(token);
   if (subtotal == ERROR)
      return subtotal;
   else
      return stail(token, subtotal);
}

/**
 * <stail> -> <mult_div_tok> <stmt> <stail> | e
 * The function for the non-terminal <stail> that is the
 * rest of a term after the initial statement. So it
 * expects a multiplication or division operator first
 * or the empty string.
 * @param token: the line being read
 * @param subtotal: the number we have evaluated up to this
 *                  point
 * @return: the number of the evaluated term or an error
 */
int stail(char *token, int subtotal)
{
   int stmt_value;

   if (!strncmp(token, "*", 1))
   {
      mult_div_tok(token);
      stmt_value = stmt(token);

      if (stmt_value == ERROR)
         return stmt_value;
      else
         return stail(token, subtotal * stmt_value);
   }
   else if (!strncmp(token, "/", 1))
   {
      mult_div_tok(token);
      stmt_value = stmt(token);

      if (stmt_value == ERROR)
         return stmt_value;
      else
         return stail(token, subtotal / stmt_value);
   }
   else
      return subtotal;
}

/**
 * <stmt> -> <factor> <ftail>
 * The function for the non-terminal <stmt> that views
 * the expression as a factor followed by zero or more
 * relational operators and additional factors.
 * @param token: the line being read
 * @return: the number of the evaluated statement or an error
 */
int stmt(char *token)
{
   int subtotal = factor(token);
   if (subtotal == ERROR)
      return subtotal;
   else
      return ftail(token, subtotal);
}

/**
 * <ftail> -> (< | > | <= | >= | != | ==) <factor> <ftail> | e
 * The function for the non-terminal <ftail> that is the
 * rest of a relational statement after the initial factor.
 * So it expects a relational operator first or the empty
 * string.
 * @param token: the line being read
 * @param subtotal: the number we have evaluated up to this
 *                  point
 * @return: the truth value of the evaluated relational
 *          expression or an error
 */
int ftail(char *token, int subtotal)
{
   int factor_value;

   if (!strncmp(token, "<", 1) || !strncmp(token, ">", 1) ||
       !strncmp(token, "<=", 2) || !strncmp(token, ">=", 2) ||
       !strncmp(token, "==", 2) || !strncmp(token, "!=", 2))
   {
      char op[3];
      strncpy(op, token, 2);
      op[2] = '\0';

      relop_tok(token);
      factor_value = factor(token);

      if (factor_value == ERROR)
         return factor_value;

      if (strcmp(op, "<") == 0)
         subtotal = (subtotal < factor_value);
      else if (strcmp(op, ">") == 0)
         subtotal = (subtotal > factor_value);
      else if (strcmp(op, "<=") == 0)
         subtotal = (subtotal <= factor_value);
      else if (strcmp(op, ">=") == 0)
         subtotal = (subtotal >= factor_value);
      else if (strcmp(op, "==") == 0)
         subtotal = (subtotal == factor_value);
      else if (strcmp(op, "!=") == 0)
         subtotal = (subtotal != factor_value);

      return ftail(token, subtotal);
   }
   else
      return subtotal;
}

/**
 * <factor> -> <expp> ^ <factor> | <expp>
 * The function for the non-terminal <factor> that handles
 * exponentiation. It evaluates a base expression and, if
 * a caret is present, raises the base to the power of the
 * recursively parsed exponent.
 * @param token: the line being read
 * @return: the number of the evaluated factor or an error
 */
int factor(char *token)
{
   int base = expp(token);

   if (base == ERROR)
      return base;

   if (!strncmp(token, "^", 1))
   {
      expon_tok(token);
      int exponent = factor(token);

      if (exponent == ERROR)
         return exponent;

      return (int) pow(base, exponent);
   }

   return base;
}

/**
 * <expp> -> ( <expr> ) | <num>
 * The function for the non-terminal <expp> that handles
 * parenthesized expressions or numeric literals.
 * @param token: the line being read
 * @return: the number of the evaluated expression part or an error
 */
int expp(char *token)
{
   int value;

   if (!strncmp(token, "(", 1))
   {
      left_paren_tok(token);

      value = expr(token);

      if (value == ERROR){
         return value;
      }
      if (!strncmp(token, ")", 1)){
         right_paren_tok(token);
      }
      else{
         if (error_kind == 0) { // If no lexical error was set, set syntax error
            error_kind = 2; // Set error kind for syntax error
            error_message = "===> ')' expected ";
         }
         return ERROR;
      }
      return value;
   }
   else
   {
      return num(token);
   }
}

/**
 * <num> -> digit+
 * The function for the non-terminal <num> that checks
 * whether the current token is a valid number, converts
 * it to an integer, and advances to the next token.
 * @param token: the line being read
 * @return: the integer value of the token or an error
 */
int num(char *token)
{
   if (is_int_literal(token))
   {
      int value = atoi(token);
      get_token(token);
      return value;
   }
   else
   {
      return ERROR;
   }
}

/**
 * <bexpr> -> <expr> ;
 * The function for the non-terminal <bexpr> that parses
 * a complete expression and verifies that it ends with
 * a semicolon.
 * @param token: the line being read
 * @return: the number of the evaluated expression or an error
 */
int bexpr(char *token)
{

   error_kind = 0; // Reset error kind before checking for semicolon
   error_message = NULL; // Reset error message

  
   if (strcmp(classify(token), "ERROR") == 0) {
      error_kind = 1; // Set error kind for invalid token
      error_message = "Lexical Error: not a lexeme";
   }

   int value = expr(token);

   if (value == ERROR){
      if (error_kind == 0) { // If no lexical error was set, set syntax error
         error_kind = 2; // Set error kind for syntax error
         error_message = "Syntax Error: invalid expression";
      }
      return ERROR;
   }
   if (!strncmp(token, ";", 1))
   {
      semi_colon_tok(token);
      return value;
   }
   else
   {
      error_kind = 2; // Set error kind for missing semicolon
      error_message = "===> ';' expected ";
      return ERROR;
   }
}

/**
 * Consumes an addition or subtraction token and advances
 * to the next token in the input.
 * @param token: the line being read
 */
void add_sub_tok(char *token) {
   advance(token);
}

/**
 * Consumes a multiplication or division token and advances
 * to the next token in the input.
 * @param token: the line being read
 */
void mult_div_tok(char *token) {
   advance(token);
}

/**
 * Consumes a relational operator token and advances
 * to the next token in the input.
 * @param token: the line being read
 */
void relop_tok(char *token) {
   advance(token);
}

/**
 * Consumes an exponent operator token and advances
 * to the next token in the input.
 * @param token: the line being read
 */
void expon_tok(char *token) {
   advance(token);
}

/**
 * Consumes a left parenthesis token and advances
 * to the next token in the input.
 * @param token: the line being read
 */
void left_paren_tok(char *token) {
   advance(token);
}

/**
 * Consumes a right parenthesis token and advances
 * to the next token in the input.
 * @param token: the line being read
 */
void right_paren_tok(char *token) {
   advance(token);
}

/**
 * Consumes a semicolon token and advances
 * to the next token in the input.
 * @param token: the line being read
 */
void semi_colon_tok(char *token) {
   advance(token);
}



