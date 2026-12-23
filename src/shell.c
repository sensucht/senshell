#include "../include/shell.h"
#include "../include/parser.h"
#include <linux/limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

void printBanner() {
  static const char *BANNER =
      "      ___           ___           ___           ___           ___       "
      "    ___           ___       ___ \n"
      "     /\\  \\         /\\  \\         /\\__\\         /\\  \\         "
      "/\\__\\         /\\  \\         /\\__\\     /\\__\\\n"
      "    /::\\  \\       /::\\  \\       /::|  |       /::\\  \\       /:/  "
      "/        /::\\  \\       /:/  /    /:/  /\n"
      "   /:/\\ \\  \\     /:/\\:\\  \\     /:|:|  |      /:/\\ \\  \\     "
      "/:/__/        /:/\\:\\  \\     /:/  /    /:/  / \n"
      "  _\\:\\~\\ \\  \\   /::\\~\\:\\  \\   /:/|:|  |__   _\\:\\~\\ \\  \\   "
      "/::\\  \\ ___   /::\\~\\:\\  \\   /:/  /    /:/  /  \n"
      " /\\ \\:\\ \\ \\__\\ /:/\\:\\ \\:\\__\\ /:/ |:| /\\__\\ /\\ \\:\\ \\ "
      "\\__\\ /:/\\:\\  /\\__\\ /:/\\:\\ \\:\\__\\ /:/__/    /:/__/   \n"
      " \\:\\ \\:\\ \\/__/ \\:\\~\\:\\ \\/__/ \\/__|:|/:/  / \\:\\ \\:\\ "
      "\\/__/ \\/__\\:\\/:/  / \\:\\~\\:\\ \\/__/ \\:\\  \\    \\:\\  \\   \n"
      "  \\:\\ \\:\\__\\    \\:\\ \\:\\__\\       |:/:/  /   \\:\\ \\:\\__\\   "
      "     \\::/  /   \\:\\ \\:\\__\\    \\:\\  \\    \\:\\  \\  \n"
      "   \\:\\/:/  /     \\:\\ \\/__/       |::/  /     \\:\\/:/  /        "
      "/:/  /     \\:\\ \\/__/     \\:\\  \\    \\:\\  \\ \n"
      "    \\::/  /       \\:\\__\\         /:/  /       \\::/  /        /:/  "
      "/       \\:\\__\\        \\:\\__\\    \\:\\__\\\n"
      "     \\/__/         \\/__/         \\/__/         \\/__/         \\/__/ "
      "        \\/__/         \\/__/     \\/__/\n";

  printf("%s\n", BANNER);
}

void printDir() { // prints current working directory
  char cwd[1024];

  // gets the current directory, returns error if it fails
  if (getcwd(cwd, sizeof(cwd)) == NULL) {
    perror("getcwd failed!");
    return;
  }

  // displays the path to current directory
  printf("\nCurDir: %s", cwd);
}

void userInput(char *input) {
  printf("\nUSER> ");
  if (fgets(input, MAX_INPUT, stdin) == NULL) {
    // if input fails, exit shell
    printf("\nExiting senshell!\n");
    exit(0);
  }

  // remove new line characters
  input[strcspn(input, "\n")] = 0;
}

int builtInCommands(char **args) { // handles built-in shell commands
  if (args[0] == NULL) {
    return 1; // empty command
  }

  // Exit command
  if (strcmp(args[0], "exit") == 0) {
    printf("Exiting senshell!");
    exit(0);
  }

  // change directory
  if (strcmp(args[0], "go") == 0) {
    if (args[0] == NULL) {
      printf("Argument go to is null. Expected directory path.\n");
    } else {
      // change directory
      if (chdir(args[1]) != 0) {
        perror("Go to directory failed. Are you sure the directory exists?");
      }
    }
    return 1;
  }

  // help command
  if (strcmp(args[0], "help") == 0) {
    printf("\nSenshell help\n");
    printf("Built-in commands: \n");
    printf("  go <dir> - Goes to the desired directory\n  exit\n  help\n");
    printf("Supports pipes: ls | grep txt\n");
    return 1;
  }

  return 0; // handles if its not a built-in command;
}

void executeCommands(char **args) { // executes non-piped commands
  pid_t pid = fork();               // creates child process

  if (pid == 0) {
    // child process executes the command
    if (execvp(args[0], args) < 0) {
      perror("Command failed!");
    }
    exit(1);
  } else {
    // parent process waits for child to finish
    wait(NULL);
  }
}

void executePipedCommands(char **cmds, int numCmds) {
  int prevfd = -1;
  int pipefd[2];
  char *args[MAX_ARGS];

  int i;
  for (i = 0; i < numCmds; i++) {
    int isLast = (i == numCmds - 1);

    // creates pipes for every command except the last one
    if (!isLast) {
      if (pipe(pipefd) < 0) {
        perror("Pipe failed");
        return;
      }
    }

    pid_t pid = fork();
    if (pid == 0) {
      // if theres a previous pipe, read from it
      if (prevfd != -1) {
        dup2(prevfd, STDIN_FILENO);
        close(prevfd);
      }

      // if theres a next command, write from it
      if (!isLast) {
        dup2(pipefd[1], STDOUT_FILENO);
        close(pipefd[0]);
        close(pipefd[1]);
      }

      // parse the individual command into args
      parseInput(cmds[i], args);
      if (args[0] == NULL) {
        exit(0);
      }
      if (execvp(args[0], args) < 0) {
        perror("Command failed!");
        exit(1);
      }
    } else if (pid < 0) {
      perror("Fork failed");
      return;
    }

    // close the previous reading end
    if (prevfd != -1) {
      close(prevfd);
    }
    // Save the current read end for the next command in the loop
    if (!isLast) {
      close(pipefd[1]);   // Parent never writes to the pipe
      prevfd = pipefd[0]; // Carry read end forward
    }
  }

  // Wait for ALL children in the pipeline to finish
  for (i = 0; i < numCmds; i++) {
    wait(NULL);
  }
}
