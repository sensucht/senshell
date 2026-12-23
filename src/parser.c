#include "../include/parser.h"
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

void parseInput(char *input,
                char **args) { // splits input into commands + arguments
  int i = 0;

  // tokenize input based on space
  args[i] = strtok(input, " ");

  // continue splitting until NULL or max args is reached
  while (args[i] != NULL && i < MAX_ARGS - 1) {
    i++;
    args[i] = strtok(NULL, " ");
  }
}

int parsePiped(char *input, char **args1,
               char **args2) { // detects and splits inputs divided by pipe |
  char *pipePos = strchr(input, '|'); // find pipe

  if (!pipePos) { // if no pipe found
    return 0;
  }

  *pipePos = '\0'; // splits the string at the pipe
  pipePos++;

  // skips spaces
  while (*pipePos == ' ') {
    pipePos++;
  }

  *args1 = input;
  *args2 = pipePos;

  return 1; // pipe exists
}

int splitPipes(
    char *input,
    char **args) { // splits input and counts how many pipes were found
  int pipeCnt = 0;
  char *token = strtok(input, "|");

  while (token != NULL && pipeCnt < MAX_COMMANDS) {
    // Trim leading spaces
    while (*token == ' ')
      token++;
    args[pipeCnt++] = token;
    token = strtok(NULL, "|");
  }

  return pipeCnt;
}
