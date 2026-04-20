/**
 * Simple grep implementation
 */

#include "lablib.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * Make string lower case
 *
 *
 * @param line string
 * @param read string lenth
 */
void lower_str(char *line, int read) {
  for (int i = 0; i < read; i++) {
    line[i] = tolower(line[i]);
  }
}

/**
 * Check is search is case insensitive. Flag is -i
 *
 *
 * @param argc number of args
 * @param argv array of args
 * @param non_flags array of integers
 */
int check_for_case_flag(int argc, char *argv[], int *non_flags) {
  int check_case = 0;
  int index = 0;
  for (int i = 1; i < argc; i++) {
    if (strstr(argv[i], "-i")) {
      check_case = 1;
    } else {
      non_flags[index] = i;
      index++;
    }
  }
  return check_case;
}

int main(int argc, char *argv[]) {

  if (argc < 3)
    exit_app("Usage search_file <flags> <filename> <string>");

  int *non_flags = malloc(2 * sizeof(int));

  int is_case_insensitive = check_for_case_flag(argc, argv, non_flags);

  FILE *file = fopen(argv[non_flags[0]], "r");

  if (!file)
    exit_app("Failed to open app");

  char *line = NULL;
  char *line_cpy = NULL;
  size_t len = 0;
  int read;
  while ((read = getline(&line, &len, file)) != -1) {

    if (is_case_insensitive) {
      line_cpy = malloc(read * sizeof(char));
      strncpy(line_cpy, line, read);
      lower_str(line_cpy, read);
      if (strstr(line_cpy, argv[non_flags[1]])) {
        printf("Retrieved line %s", line);
      }
      free(line_cpy);
    } else {

      // printf("%s",line);
      if (strstr(line, argv[non_flags[1]])) {
        printf("Retrieved line %s", line);
      }
    }
  }
  free(line);      // free line
  free(non_flags); // free array
  fclose(file);

  return 0;
}