#include "allocator.h"
#include <string.h>

static void *base;
static size_t used;

typedef struct metadata {
  size_t block_size;
  int free;
  struct metadata *next;
} metadata;

metadata *free_head; //meant to store free blocks;

void allocator_init(void *newbase) {
  base = newbase;
  used = 0;
}

void allocator_reset() { used = 0; free_head = NULL;}


void *mymalloc(size_t size) {
  metadata* prev = NULL;
  metadata* curr = free_head; 
  while (curr != NULL) { //search for blocks in the heap to see if they are freed so they can be reused
    
    if (curr->block_size >= size) { //check if curr block size is greater than new size
      if (prev == NULL) {
        free_head = curr->next; //if previous ptr is null, set the head of the free block list to the block after current block
      } else {
        prev->next = curr->next; //set the curr (prev->next) to the next block (curr->next)
      }
      curr->free = 0; //mark it as not free
      curr->next = NULL; //point the next to NULL
      return (char*)curr + sizeof(metadata); //skip to start of next block ptr
    }
    prev = curr; //set prev to curr
    curr = curr->next; //set curr ptr to next ptr
  }
  //*base = m;
  //*(base + used) = m    brings you to 
  metadata *block = (metadata*)((char*)base + used); //start the pointer at the very end of the last block of data
  block->block_size = size; //store size for metadata
  block->free = 0; //mark as not freed;
  block->next = NULL;
  void *ans = (char*)base + used + sizeof(metadata); //brings the pointer past metadata block
  used += size + sizeof(metadata); //used becomes size of meta data + size
  return ans; 
}

void myfree(void *ptr) {
  //DEALLOCATE AT END OF HEAP
  if (ptr == NULL) {
    return;
  }
  metadata *block = (metadata*)((char*)ptr - sizeof(metadata));
  if ((char*)ptr + block->block_size == (char*)base + used) { //check if end of user block == end of heap
    used -= (block->block_size + sizeof(metadata));
  } else {
    block->free = 1; //mark the block as free
    block->next = free_head; //append free block to free list
    free_head = block; //point it back
  }

}


void *myrealloc(void *ptr, size_t size) {
  if (ptr == NULL) {
    return mymalloc(size);
  }
  //we want block to point to the start of metadata so we take the current pointer 
  //and subtract it by size of metadata to get to the starting point of the block
  metadata *block = (metadata*)((char*)ptr - sizeof(metadata)); //cast ptr as a char* for safe pointer arithmetic and then cast the result as a metadata pointer
  if (!size) { 
    myfree(ptr); 
    return NULL; 
  }
  if (size <= block->block_size) { //if requested block size is the same or less than current block size, shrink at end of heap;
    
    //SHRINK AT END OF HEAP
    if ((char*)ptr + block->block_size == (char*)base + used) { //check if end of user block == end of heap
      used -= (block->block_size - size); //shrink the used by the correct excess bytes
      block->block_size = size; //set the new block size
    }
    return ptr;
  }

  //GROW AT END OF HEAP
  if ((char*)ptr + block->block_size == (char*)base + used) { //check if end of user block == end of heap
    used += size - block->block_size; //increase the end of heap to the end of requested size, only add the difference so the heap end and user end match
    block->block_size = size; //increase the block size to requested size
    return ptr;
  }

  void *ans = mymalloc(size);
  if (ptr && ans) {
    memcpy(ans, ptr, block->block_size); 
    myfree(ptr);
  }
  return ans;
}
