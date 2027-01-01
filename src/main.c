#include <stdio.h>

#include "ArenaAllocator.h"

#define KB(x) x * 1024
#define N 3

int main() {
  Arena arena;
  arenaInit(&arena, KB(1));
  printf("Allocated: %ld\n", arena.current);

  int *array = arenaAlloc(&arena, N * sizeof(int));
  printf("Allocated after array: %ld\n", arena.current);
  for (int i = 0; i < N; i++) {
    array[i] = i + 1;
  }

  for (int i = 0; i < N; i++) {
    printf("%d - ", array[i]);
  }
  printf("\n--------------\n");

  array = arenaRealloc(&arena, array, N * sizeof(int), (N + 1) * sizeof(int));
  printf("Allocated after array increment: %ld\n", arena.current);
  array[3] = 4;
  for (int i = 0; i < N + 1; i++) {
    printf("%d - ", array[i]);
  }
  printf("\n--------------\n");

  char *c = arenaAlloc(&arena, 2 * sizeof(char));
  printf("Allocated after two chars: %ld\n", arena.current);
  arenaRealloc(&arena, c, 2 * sizeof(char), sizeof(char));
  printf("Allocated after delete a char: %ld", arena.current);
  printf("\n--------------\n");

  array =
      arenaRealloc(&arena, array, (N + 1) * sizeof(int), (N - 1) * sizeof(int));
  printf("Allocated after array reduction: %ld\n", arena.current);
  for (int i = 0; i < N - 1; i++) {
    printf("%d - ", array[i]);
  }
  printf("\n");

  arenaFree(&arena);
  return 0;
}