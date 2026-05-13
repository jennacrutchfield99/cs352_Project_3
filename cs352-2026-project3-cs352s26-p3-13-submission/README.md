# CS 352 PROJECT 3: An Interpreter

Noah Prohl and Jenna Crutchfield 

 Submission date: April 29th, 2026

 ## Description:
This project implements an interpreter in C for arithmetic expressions using a recursive descent parser.  
The program reads expressions from an input file, checks for lexical and syntax correctness, evaluates valid expressions according to the provided grammar, and writes results to an output file.



### Usage: 
In a terminal, navigate to the project directory and type in this order,
1. Compile the program
```
gcc -Wall interpreter.c parser.c tokenizer.c -lm -o interpreter
```
2. Run the program
```
./interpreter input.txt output.txt
```
3. View the output
```
cat output.txt
```


