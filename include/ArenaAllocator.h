#ifndef ARENA_H
#define ARENA_H

#include <stdbool.h>
#include <stddef.h>

#define ARENA_ALIGN 8

#define MIN(a, b) a < b ? a : b

typedef struct {
  unsigned char *start;
  size_t capacity;
  size_t current;
} Arena;

bool arenaInit(Arena *arena, size_t size);
void *arenaAlloc(Arena *arena, size_t size);
void *arenaRealloc(Arena *arena, void *p, size_t oldSize, size_t newSize);
void arenaFree(Arena *arena);

#endif