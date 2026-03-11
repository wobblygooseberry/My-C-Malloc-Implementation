#include <stddef.h>

void allocator_init(void *base);

void allocator_reset();

void *mymalloc(size_t size);

void myfree(void *ptr);

void *myrealloc(void *ptr, size_t size);
