#pragma once

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../ext/toolbelt/src/assert.h"

static bool fileutils_read_all(const char *file_name, char **out, size_t *length) {
  FILE *f = fopen(file_name, "r");
  if (!f) {
    fprintf(stderr, "couldn't open file '%s'\n", file_name);
    return false;
  }
  fseek(f, 0, SEEK_END);
  const size_t size = ftell(f);
  rewind(f);
  char *buffer = malloc(size + 1);
  fread(buffer, size, 1, f);
  fclose(f);
  buffer[size] = '\0';
  *out = buffer;
  *length = size + 1;
  return true;
}

static bool fileutils_read_next_line(FILE *f, char *line, size_t capacity, size_t *length) {
  tlbt_assert_msg(f, "file pointer is null");

  if (fgets(line, capacity, f) != NULL) {
    size_t len = strlen(line);
    if (len > 0 && line[len - 1] == '\n') {
      // remove trailing new line character if available
      line[--len] = '\0';
    }
    *length = len;
    return len > 0;
  }

  return false;
}

