#include <sys/mman.h>
#include <unistd.h>
#include "memory.h"

#define CHUNK_SIZE (64 * 1000) //64 KBs

typedef struct block_header{
  size_t size;
  int free;
  struct block_header* next;
} block_header;

static block_header* free_list = 0;

static void* request_chunk_from_os(size_t min_size) {
  size_t total = (min_size > CHUNK_SIZE) ? min_size : CHUNK_SIZE;
  void* chunk = mmap(NULL, total, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);
  if(chunk == MAP_FAILED)
  {
    return NULL;
  }

block_header* header = (block_header*)chunk;
  header->size = total - sizeof(block_header);
  header->free = 1;
  header->next = NULL;
  return header;
}

static void split_block(block_header* block, size_t size) {
  if(block->size <= size + sizeof(block_header)) 
    return;
  block_header* new_block = (block_header*)((unsigned char*)block + sizeof(block_header) + size);
  new_block->size = block->size - size - sizeof(block_header);
  new_block->free = 1;
  new_block->next = block->next;
  block->size = size;
  block->next = new_block;
}

void* mem_alloc(size_t size, mem_result* result)
{
  if(size == 0)
  {
    if(result)
      *result = MEM_ALLOC_RESULT_SIZE_ZERO;
    return 0;
  }

  size = (size + 7) & ~7;

  block_header* current = free_list;
  block_header* prev = 0;

  while(current) {
    if(current->free && current->size >= size) {
      current->free = 0;
      split_block(current, size);
      if(result)
        *result = MEM_RESULT_OK;
      return (void*)((unsigned char*)current + sizeof(block_header));
    }
    prev = current;
    current = current->next;
  }

  block_header* new_block = request_chunk_from_os(size + sizeof(block_header));
  if(!new_block)
  {
    if(result)
      *result = MEM_ALLOC_RESULT_FAILED;
    return NULL;
  }

  if(prev) prev->next = new_block;
  else free_list = new_block;

  new_block->free = 0;
  split_block(new_block, size);
  if(result)
    *result = MEM_RESULT_OK;
  return (void*)((unsigned char*)new_block + sizeof(block_header));
}

void merge_blocks(block_header* block) {
  while(block->next && block->next->free) {
    block->size += sizeof(block_header) + block->next->size;
    block->next = block->next->next;
  }
}

void mem_free(void* ptr, mem_result* result)
{
  if(!ptr)
    *result = MEM_FREE_RESULT_POINTER_NULL;
  block_header* block = (block_header*)((unsigned char*)ptr - sizeof(block_header));
  block->free = 1;
  merge_blocks(block);
  *result = MEM_RESULT_OK;
}

void mem_copy(void* source, void* dest, size_t size, mem_result* result)
{
  if(!source)
  {
    *result = MEM_COPY_RESULT_SOURCE_NULL;
    return;
  }

  if(!dest)
  {
    *result = MEM_COPY_RESULT_DESTINATION_NULL;
    return;
  }

  unsigned int* sourceBytes = source;
  unsigned int* destBytes = dest;
  for(size_t i = 0; i < size; ++i)
  {
    sourceBytes[i] = destBytes[i];
  }
}

size_t mem_size(void* ptr, mem_result* result)
{
  if(!ptr)
  {
    *result = MEM_SIZE_RESULT_POINTER_NULL;
    return 0;
  }

  *result = MEM_RESULT_OK;
  block_header* block = (block_header*)((unsigned char*)ptr - sizeof(block_header));
  return block->size;
}

void* mem_realloc(void* source, size_t new_size, mem_result* result)
{
  if(!source)
  {
    *result = MEM_REALLOC_RESULT_FAILED;
    return NULL;
  }

  size_t current_size = mem_size(source, result);

  if(result != MEM_RESULT_OK)
  {
    return NULL;
  }
  
  void* new_mem = mem_alloc(new_size, result);

  if(result != MEM_RESULT_OK)
  {
    return NULL;
  }

  mem_copy(source, new_mem, current_size, result);

  if(result != MEM_RESULT_OK)
  {
    return NULL;
  }

  mem_free(source, result);

  if(result != MEM_RESULT_OK)
  {
    return NULL;
  }

  *result = MEM_RESULT_OK;
  return new_mem;
}
