#include <stdio.h>
#include <stdint.h>

#include "../common/fileutils.h"

// order matters
typedef enum color {
  COLOR_RED,
  COLOR_ORANGE,
  COLOR_YELLOW,
  COLOR_GREEN,
  COLOR_BLUE,
  COLOR_VIOLET,
  COLOR_COUNT,
} color;

static const color color_lookup[] = {
    ['r'] = COLOR_RED,   ['o'] = COLOR_ORANGE, ['y'] = COLOR_YELLOW,
    ['g'] = COLOR_GREEN, ['b'] = COLOR_BLUE,   ['v'] = COLOR_VIOLET,
};

static inline uint32_t measure_distance(const color from, const color to) {
  const int diff = to - from;
  if (diff < 0) {
    return (COLOR_COUNT - from) + to;
  } else if (diff > 0) {
    return diff;
  } else {
    return COLOR_COUNT;
  }
}

static void solve(const char *const input, const size_t length, uint32_t *const part1, uint32_t *const part2) {
  uint32_t p1 = 0;
  color current = COLOR_RED;
  uint32_t color_counts[COLOR_COUNT] = {0};

  for (size_t i = 0; i < length; ++i) {
    const color target = color_lookup[input[i]];
    ++color_counts[target]; // relevant for part 2
    p1 += measure_distance(current, target);
    current = target;
  }

  uint32_t p2 = 0;
  current = COLOR_RED;

  for (uint8_t i = 0; i < COLOR_COUNT; ++i) {
    uint32_t best_dist = 0;
    color best_target = 0;
    bool found = false;
    for (color c = COLOR_RED; c < COLOR_COUNT; ++c) {
      const uint32_t dist = measure_distance(current, c);
      if (dist > best_dist && color_counts[c] > 0) {
        best_target = c;
        best_dist = dist;
        found = true;
      }
    }
    if (found) {
      p2 += best_dist + (color_counts[best_target] - 1) * COLOR_COUNT;
      color_counts[best_target] = 0;
      current = best_target;
    }
  }

  *part1 = p1;
  *part2 = p2;
}

int main(int argc, char **argv) {
  if (argc != 2)
    return 1;

  char *input = NULL;
  size_t length = 0;
  if (!fileutils_read_all(argv[1], &input, &length))
    return 1;

  uint32_t part1, part2;
  solve(input, length, &part1, &part2);

  free(input);
  printf("%u\n%u\n", part1, part2);
}

