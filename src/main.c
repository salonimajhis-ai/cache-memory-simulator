#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "cache.h"

int main(int argc, char *argv[]) {
  if (argc != 5) {
    printf(
        "usage: ./cache_app <set count> <associativity> <block size> "
        "<tracefile>\n");
    exit(1);
  }
  int sets = atoi(argv[1]);
  int lines = atoi(argv[2]);
  int block_size = atoi(argv[3]);
  char *file = argv[4];

  simulate_cache(sets, lines, block_size, file);
}
