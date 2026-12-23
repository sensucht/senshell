#ifndef PARSER_H
#define PARSER_H

#define MAX_INPUT 1024 // max user input
#define MAX_ARGS 64    // max number of arguments

void userInput(char *input);
void parseInput(char *input, char **args);
int parsePiped(char *input, char **args1, char **args2);

#endif /* ifndef PARSER_H */
