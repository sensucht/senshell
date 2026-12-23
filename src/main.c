#include "../include/parser.h"
#include "../include/shell.h"
#include <string.h>

int main() {
  char input[MAX_INPUT];
  char *cmds[MAX_COMMANDS];
  char *args[MAX_ARGS];

  printBanner();

  while (1) {
    printDir();
    userInput(input);

    if (strlen(input) == 0) { // ignores empty input
      continue;
    }

    int numCmds = splitPipes(input, cmds);
    if (numCmds == 1) {
      parseInput(cmds[0], args);

      // we handle built-ins first
      if (builtInCommands(args)) {
        continue;
      }

      executeCommands(args);
    } else if (numCmds > 1) {
      executePipedCommands(cmds, numCmds);
    }
  }

  return 0;
}
