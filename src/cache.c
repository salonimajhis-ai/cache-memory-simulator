
#include "cache.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

struct Line {
  int valid;
  unsigned long long tag;
  unsigned long long last_used;
};

struct Set {
  struct Line *lines;
};

struct Cache {
  struct Set *sets;
  int set_count;
  int line_count;
  int block_size;
};
static unsigned long long get_set_index(
    unsigned long long address, int set_count, int block_size) {
  return (address / block_size) % set_count;
}

static unsigned long long get_tag(
    unsigned long long address, int set_count, int block_size) {
  return (address / block_size) / set_count;
}

static int find_lru_line(struct Set *set, int line_count) {
  int lru_index = 0;
  unsigned long long oldest = set->lines[0].last_used;

  for (int i = 1; i < line_count; i++) {
    if (set->lines[i].last_used < oldest) {
      oldest = set->lines[i].last_used;
      lru_index = i;
    }
  }

  return lru_index;
}

CacheResult simulate_cache(int set_count, int line_count, int block_size,
                          const char *file) {
  CacheResult result = {0, 0, 0};

  if (set_count <= 0 || line_count <= 0 || block_size <= 0 || file == NULL) {
    return result;
  }

  struct Cache cache;
  cache.set_count = set_count;
  cache.line_count = line_count;
  cache.block_size = block_size;

cache.sets = (struct Set *)calloc(set_count, sizeof(struct Set));
  if (cache.sets == NULL) {
    return result;
  }

  for (int i = 0; i < set_count; i++) {
cache.sets[i].lines = (struct Line *)calloc(line_count, sizeof(struct Line));
    if (cache.sets[i].lines == NULL) {
      for (int j = 0; j < i; j++) {
        free(cache.sets[j].lines);
      }
      free(cache.sets);
      return result;
    }
  }

  FILE *trace = fopen(file, "r");

  if (trace != NULL) {
    char buffer[256];
    char operation;
    unsigned long long address;
    int size;
    unsigned long long clock = 0;

    while (fgets(buffer, sizeof(buffer), trace) != NULL) {
      if (sscanf(buffer, " %c %llx,%d", &operation, &address, &size) != 3) {
        continue;
      }

if (operation != 'I' && operation != 'L' &&
    operation != 'S' && operation != 'M') {
  continue;
}
      unsigned long long set_index =
          get_set_index(address, set_count, block_size);
      unsigned long long tag =
          get_tag(address, set_count, block_size);
struct Set *set = &cache.sets[set_index];
int hit_index = -1;
int empty_index = -1;

for (int i = 0; i < line_count; i++) {
  if (set->lines[i].valid && set->lines[i].tag == tag) {
    hit_index = i;
    break;
  }

  if (!set->lines[i].valid && empty_index == -1) {
    empty_index = i;
  }
}
clock++;

if (hit_index != -1) {
  result.hits++;
  set->lines[hit_index].last_used = clock;
} else {
  int chosen_index;

  if (empty_index != -1) {
    result.cold++;
    chosen_index = empty_index;
  } else {
    result.conflict++;
    chosen_index = find_lru_line(set, line_count);
  }

  set->lines[chosen_index].valid = 1;
  set->lines[chosen_index].tag = tag;
  set->lines[chosen_index].last_used = clock;
}
      if (size > 8) {
        result.hits++;
      }
    }

    fclose(trace);
  }
  for (int i = 0; i < set_count; i++) {
    free(cache.sets[i].lines);
  }
  free(cache.sets);

  return result;
}
