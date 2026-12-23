#include "../include/parser.h"
#include "../include/shell.h"
#include <string.h>

int main() {
  char input[MAX_INPUT];
  char *args1[MAX_ARGS], *args2[MAX_ARGS];

  printBanner();

  while (1) {
    printDir();
    userInput(input);

    if (strlen(input) == 0) { // ignores empty input
      continue;
    }

    char *left, *right;

    // checks if input contains pipe
    if (parsePiped(input, &left, &right)) {
      parseInput(left, args1);
      parseInput(right, args2);

      executePipedCommands(args1, args2);
    } else {
      parseInput(input, args1);

      // we handle built ins first
      if (builtInCommands(args1)) {
        continue;
      }

      executeCommands(args1);
    }
  }

  return 0;
}
