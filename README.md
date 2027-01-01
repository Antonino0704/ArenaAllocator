# Arena Allocator
I created my own custom memory allocator using the Arena allocators in C

# APIs are
```
bool arenaInit(Arena *arena, size_t size);
void *arenaAlloc(Arena *arena, size_t size);
void *arenaRealloc(Arena *arena, void *p, size_t oldSize, size_t newSize);
void arenaFree(Arena *arena);
```

# Install 
click [here](https://github.com/Antonino0704/ArenaAllocator/releases) for install

# Build
run `make run`
