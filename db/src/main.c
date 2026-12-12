#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "db/db.h"

int main(void) {
  Table *table = new_table();
  InputBuffer *input_buffer = new_input_buffer();
  while (true) {
    print_prompt();
    if (!read_input(input_buffer)) {
      close_input_buffer(input_buffer);
      free_table(table);
      if (errno) {
        perror("Error reading input");
        exit(EXIT_FAILURE);
      } else {
        exit(EXIT_SUCCESS);
      }
    }

    if (input_buffer->buffer[0] == '.') {
      switch (do_meta_command(input_buffer, table)) {
      case META_COMMAND_SUCCESS:
        break;
      case META_COMMAND_UNRECOGNIZED_COMMAND:
        printf("Unrecognized command '%s'\n", input_buffer->buffer);
        break;
      }
      continue;
    }

    Statement statement;
    switch (prepare_statement(input_buffer, &statement)) {
    case PREPARE_SUCCESS:
      break;
    case PREPARE_SYNTAX_ERROR:
      printf("Syntax error. Could not parse statement.\n");
      continue;
    case PREPARE_UNRECOGNIZED_STATEMENT:
      printf("Unrecognized keyword at the start of '%s'.\n",
             input_buffer->buffer);
      continue;
    }

    switch (execute_statement(&statement, table)) {
    case EXECUTE_SUCCESS:
      printf("Executed.\n");
      break;
    case EXECUTE_TABLE_FULL:
      printf("Error: Table Full.\n");
      break;
    case EXECUTE_UNRECOGNIZED_STATEMENT:
      printf("Unrecognized statement %d.\n", statement.type);
      break;
    }
  }
}
