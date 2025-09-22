#include <ctype.h>
#include <stdio.h>
#include <string.h>

// Function to convert string to lowercase
void to_lowercase(char *str) {
  for (; *str; ++str) {
    *str = tolower(*str);
  }
}

int main() {
  char input[100];
  char parts[3][20] = {"hydraulic pump", "PLC module", "servo motor"};
  int part_count = 3;

  printf("Hej. Welcome to the spare parts inventory!\n");
  printf("Which part do you need?\n");

  while (1) {
    printf("> ");
    if (fgets(input, sizeof(input), stdin)) {
      // Remove trailing newline
      size_t len = strlen(input);
      if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
      }
    }

    // Create a lowercase copy for comparison
    char input_lower[100];
    strncpy(input_lower, input, sizeof(input_lower));
    to_lowercase(input_lower);

    // Handle special queries
    if (strcmp(input_lower, "do you actually have any parts?") == 0 ||
        strcmp(input_lower, "is there anything in stock at all?") == 0) {
      printf("We have %d part(s)!\n", part_count);
      for (int i = 0; i < part_count; i++) {
        printf("%s\n", parts[i]);
      }
      continue;
    }

    // Check if input matches any part (case-insensitive)
    int found = 0;
    for (int i = 0; i < part_count; i++) {
      char part_lower[20];
      strncpy(part_lower, parts[i], sizeof(part_lower));
      to_lowercase(part_lower);
      if (strcmp(input_lower, part_lower) == 0) {
        printf("I've got %s here for you 😊\n", parts[i]);
        return 0; // Exit after confirming part
      }
    }

    // Part not found: ask again
    printf("I am afraid we don't have any %s in the inventory 😔\n", input);
    printf("Which part do you need?\n");
    // Loop will ask again
  }

  return 0;
}