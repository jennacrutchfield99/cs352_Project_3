/* Header file for parser.c. Thus, any global variables in
 * parser.c need corresponding extern statements here. Any
 * new struct types used in parser.c need the corresponding
 * typedefs here. Any function definitions in parser.c need
 * function prototypes here. Any #define's should be here also.
 * @author William Kreahling and Mark Holliday
 * @version April 13, 2026
 * If you make any changes to this file you need below.
 * @author Jenna Crutchfield and Noah Prohl
 * @version April 29, 2026
 */

#ifndef PARSER_H
#define PARSER_H
#define ERROR -999999

/* function prototypes */
int bexpr(char *);	// bexpr is short for boolean_expression
int expr(char *);     // expr is short for expression
int term(char *);
int ttail(char *, int);       // ttail is short for term_tail
int stmt(char *);
int stail(char *, int);      // stail is short for statement_tail
int factor(char *);
int ftail(char *, int);	// ftail is short for factor_tail
int expp(char *);     // expp is short for exponentiation
void expon_tok(char *); // helper function
int num(char *);
int is_number(char *);  // helper function
extern int error_kind;     // global variable to hold the type of error
extern char* error_message; // global variable to hold the error message
void add_sub_tok(char *);
void mult_div_tok(char *);
void relop_tok(char *);
void expon_tok(char *);
void left_paren_tok(char *);
void right_paren_tok(char *);
void semi_colon_tok(char *);
#endif
