#include "ArenaAllocator.h"

#include <stdlib.h>
#include <string.h>

bool arenaInit(Arena *arena, size_t size) {
  arena->current = 0;
  arena->start = malloc(size);
  if (arena->start == NULL) {
    arena->capacity = 0;
    return false;
  }
  arena->capacity = size;
  return true;
}

void *arenaAlloc(Arena *arena, size_t size) {
  size_t alignment =
      (ARENA_ALIGN - (arena->current % ARENA_ALIGN)) % ARENA_ALIGN;
  size_t left = arena->capacity - arena->current;
  if (alignment > left || size > left - alignment) {
    return NULL;
  }

  void *p = arena->start + arena->current + alignment;
  arena->current += size + alignment;
  return p;
}

void *arenaRealloc(Arena *arena, void *p, size_t oldSize, size_t newSize) {
  if (p == NULL) {
    return arenaAlloc(arena, newSize);
  }
  size_t offset = (size_t)((unsigned char *)p - arena->start);
  if (offset + oldSize == arena->current) {  // if it is the last block
    if (newSize > oldSize &&
        newSize - oldSize > arena->capacity - arena->current) {
      return NULL;
    }
    arena->current = offset + newSize;
    return p;
  }
  void *newP = arenaAlloc(arena, newSize);
  if (newP == NULL) {
    return NULL;
  }
  return memcpy(newP, p, MIN(oldSize, newSize));
}

void arenaFree(Arena *arena) {
  free(arena->start);
  arena->capacity = 0;
  arena->current = 0;
}