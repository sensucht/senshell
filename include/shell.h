#ifndef SHELL_H
#define SHELL_H

// greeter functions
void printBanner();
void dailyQuote();

// basic shell functions
void printDir();

// command functions
int builtInCommands(char **args);
void executeCommands(char **args);
void executePipedCommands(char **args1, char **args2);

#endif /* ifndef SHELL_H                                                       \
        */
