#include <stdio.h>
#include <stdint.h>

#include "../ext/toolbelt/src/assert.h"
#include "../common/fileutils.h"

// measured with cli tools
#define MAX_MAP_SIZE 141

static void parse_input(char *input, uint8_t *map_size, uint8_t *map) {
  // parse first line to determine map width first
  char *start = input;
  while (*input != '\n') {
    ++input;
  }
  tlbt_assert_fmt(input - start <= MAX_MAP_SIZE, "expected map size to be smaller or equal to %u, actual %u",
                  MAX_MAP_SIZE, (uint32_t)(input - start));
  const uint8_t size = input - start;
  *map_size = size;

  // reset input and parse map
  input = start;
  uint8_t xoffset = 0;
  size_t yoffset = 0;
  for (;;) {
    switch (*input) {
    case '\0':
      return;
    case '\n':
      yoffset += size;
      xoffset = 0;
      break;
    case '#':
      map[yoffset + xoffset] = 1;
      ++xoffset;
      break;
    case '.':
      map[yoffset + xoffset] = 0;
      ++xoffset;
      break;
    default:
      tlbt_assert_unreachable();
      break;
    }
    ++input;
  }
}

static void solve(const uint8_t map_size, const uint8_t *map, uint32_t *part1, uint32_t *part2) {
  uint32_t p1 = 0;
  uint32_t p2 = 0;
  uint32_t work = 0;

  // loop through all tiles
  // iterate from top left to bottom right. squares also go from left to right and from top to bottom
  const uint32_t size = map_size * map_size;
  for (uint32_t i = 0; i < size; ++i) {
    // don't check if the top left tile of the square is empty
    if (map[i] == 0)
      continue;

    // determine max square size and then iterate through all the sizes from 1 to max
    const uint8_t top_x = i % map_size;
    const uint8_t top_y = i / map_size;
    const uint8_t x_border_dist = map_size - top_x - 1;
    const uint8_t y_border_dist = map_size - top_y - 1;
    const uint8_t max_square_size = x_border_dist < y_border_dist ? x_border_dist
                                    : y_border_dist < map_size    ? y_border_dist
                                                                  : map_size;
    // part 1: regular squares
    for (uint8_t square_size = 1; square_size <= max_square_size; ++square_size) {
      const size_t corner_indices[3] = {
          i + square_size,                            // top right
          i + (square_size * map_size),               // bottom left
          i + (square_size * map_size) + square_size, // bottom right
      };
      if ((map[corner_indices[0]] & map[corner_indices[1]] & map[corner_indices[2]]) == 1) {
        ++p1;
      }
    }

    // part 2: rotated squares
    // we already have the max amount of x and y to the right and bottom, but that's meaningless now because we also
    // have to consider to the left. we don't have to consider upwards, because the squares will be diamond shaped with
    // the top corner being the first
    for (int y = 1; y <= map_size; ++y) {
      for (int x = 1; x <= map_size; ++x) {
        // the x and y here represent the vector from the top corner to the right corner of the "diamond" shaped square
        // so top one is `i`, right is `(x/y)`, bottom is `(x/y) + (-y/x)`, left is `(-y/x)`
        struct {
          int x, y;
        } points[3] = {
            {top_x + x, top_y + y},
            {top_x + x - y, top_y + y + x},
            {top_x - y, top_y + x},
        };
        // TODO: this is kind of nasty. I do bounds checks for every point. I could just find the bounds for the two
        // outer loops and then skip the bounds checks here
        // but I couldn't quite figure it out. max x does not only depend on the distance to the right border of the
        // map, but also affects the distance to the bottom. but the distance to the bottom depends on x and y. and then
        // there is also the distance to the left border of the map  which depends on y
        // pulling the checks out of here would speed the program up tremendously. might spend some more time figuring
        // it out later :)
        for (uint8_t j = 0; j < 3; ++j) {
          if (points[j].x < 0 || points[j].x >= map_size || points[j].y < 0 || points[j].y >= map_size)
            goto next;
        }

        const size_t corner_indices[3] = {
            i + (y * map_size) + x,             // right
            i + ((y + x) * map_size) + (x - y), // bottom
            i + (x * map_size) - y,             // left
        };

        if ((map[corner_indices[0]] & map[corner_indices[1]] & map[corner_indices[2]]) == 1) {
          ++p2;
        }

      next:;
      }
    }
  }
  *part1 = p1;
  *part2 = p1 + p2;
}

int main(int argc, char **argv) {
  if (argc != 2)
    return 1;

  char *input = NULL;
  size_t length = 0;
  if (!fileutils_read_all(argv[1], &input, &length))
    return 1;

  uint8_t map_size = 0;
  uint8_t map[MAX_MAP_SIZE * MAX_MAP_SIZE] = {0};

  parse_input(input, &map_size, map);
  free(input);

  uint32_t part1, part2;
  solve(map_size, map, &part1, &part2);

  printf("%u\n%u\n", part1, part2);
}

