#ifndef __CPU_H
#define __CPU_H
#include <stdio.h>

// Forward declaration of types:
typedef struct LRUNode LRUNode;
typedef struct Line Line;
typedef struct Set Set;
typedef struct Cache Cache;
typedef struct LRUResult LRUResult;

/*** General Cache Data Structures ***/

// This represents a result of accessing the cache.
// Was it a "hit" or a "miss".
enum AccessResult { HIT, COLD_MISS, CONFLICT_MISS };
typedef enum AccessResult AccessResult;

typedef struct CacheResult {
  int hits;
  int cold;
  int conflict;
} CacheResult;

CacheResult simulate_cache(int set_count, int line_count, int block_size,
                           const char *file);

#endif
