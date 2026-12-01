#include <stdio.h>
#include <stdint.h>

#include "../ext/toolbelt/src/assert.h"
#include "../common/fileutils.h"

// input numbers go from 101-999 (500 unique entries)
// will just use an array for that
static void get_most_and_least_common_three_ids(const uint16_t arr[const 1000], uint16_t most_common_ids[const 3],
                                                uint16_t least_common_ids[const 3]) {
  uint16_t biggest[3] = {0};
  uint16_t smallest[3] = {UINT16_MAX, UINT16_MAX, UINT16_MAX};

  for (uint16_t i = 0; i < 1000; ++i) {
    // skip 0 entries, because they don't exist
    if (arr[i] == 0)
      continue;

    if (arr[i] >= biggest[0]) {
      biggest[2] = biggest[1];
      biggest[1] = biggest[0];
      biggest[0] = arr[i];
      most_common_ids[2] = most_common_ids[1];
      most_common_ids[1] = most_common_ids[0];
      most_common_ids[0] = i;
    } else if (arr[i] >= biggest[1]) {
      biggest[2] = biggest[1];
      biggest[1] = arr[i];
      most_common_ids[2] = most_common_ids[1];
      most_common_ids[1] = i;
    } else if (arr[i] >= biggest[2]) {
      biggest[2] = arr[i];
      most_common_ids[2] = i;
    }

    if (arr[i] <= smallest[0]) {
      smallest[2] = smallest[1];
      smallest[1] = smallest[0];
      smallest[0] = arr[i];
      least_common_ids[2] = least_common_ids[1];
      least_common_ids[1] = least_common_ids[0];
      least_common_ids[0] = i;
    } else if (arr[i] <= smallest[1]) {
      smallest[2] = smallest[1];
      smallest[1] = arr[i];
      least_common_ids[2] = least_common_ids[1];
      least_common_ids[1] = i;
    } else if (arr[i] <= smallest[2]) {
      smallest[2] = arr[i];
      least_common_ids[2] = i;
    }
  }
}

int main(int argc, char **argv) {
  if (argc != 2)
    return 1;

  char line[256] = {0};
  FILE *f = fopen(argv[1], "r");
  if (!f)
    return 1;

  size_t len = 0;
  uint16_t id_counts[1000] = {0};

  while (fileutils_read_next_line(f, line, sizeof(line), &len)) {
    const uint16_t id = strtoul(line, NULL, 10);
    tlbt_assert_fmt(id >= 101 && id <= 999, "expected id to be in the range 101-999, actual '%u'", id);
    ++id_counts[id];
  }
  fclose(f);

  uint16_t most_common_three[3] = {0};
  uint16_t least_common_three[3] = {0};
  get_most_and_least_common_three_ids(id_counts, most_common_three, least_common_three);

  printf("%u\n%u\n", most_common_three[0] * most_common_three[1] * most_common_three[2],
         least_common_three[0] * least_common_three[1] * least_common_three[2]);
}

