#include "../include/shell.h"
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
  if (strcmp(args[0], "cd") == 0) {
    if (args[0] == NULL) {
      printf("Argument to cd is null. Expected directory path.\n");
    } else {
      // change directory
      if (chdir(args[1]) != 0) {
        perror("Change directory failed. Are you sure the directory exists?");
      }
    }
    return 1;
  }

  // help command
  if (strcmp(args[0], "help") == 0) {
    printf("\nSenshell help\n");
    printf("Built-in commands: \n");
    printf("  cd <dir>\n  exit\n  help\n");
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

void executePipedCommands(
    char **args1, char **args2) { // executes two commands connected by a pipe |
  int pipefd[2];
  pipe(pipefd); // creates the pipe;

  pid_t p1 = fork();
  if (p1 == 0) {
    // first child process (left command)
    dup2(pipefd[1], STDOUT_FILENO); // redirects stdin to pipe write end
    close(pipefd[0]);               // closes unused read end
    close(pipefd[1]);

    execvp(args1[0], args1); // executes first command
    perror("Pipe command 1 failed");
    exit(1);
  }

  pid_t p2 = fork();
  if (p2 == 0) {
    // second child process (right command)
    dup2(pipefd[0], STDIN_FILENO); // redirects stin to pipe read end
    close(pipefd[1]);              //  closes unused write end
    close(pipefd[0]);

    execvp(args2[0], args2); // executes the second command
    perror("Pipe command 2 failed");
    exit(1);
  }

  // parent process closes both pipes
  close(pipefd[0]);
  close(pipefd[1]);

  // wait for both child processes to complete
  wait(NULL);
  wait(NULL);
}
