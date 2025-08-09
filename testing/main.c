#include <stdio.h>
#include "../src/memory.h"

int main()
{
  mem_result result;
  void* mem = mem_alloc(32, &result);
  if(result != MEM_RESULT_OK)
    printf("Failed to allocate memory: %d", result);
  
  size_t size = mem_size(mem, &result);
  if(result != MEM_RESULT_OK)
    printf("Failed to allocate memory: %d", result);

  void* more_mem = mem_alloc(64, &result);
  if(result != MEM_RESULT_OK)
    printf("Failed to allocate memory: %d", result);

  size_t other_size = mem_size(more_mem, &result);
  if(result != MEM_RESULT_OK)
    printf("Failed to allocate memory: %d", result);

  printf("Memory size: %d, %d\n", size, other_size);

  mem_free(mem, &result);
  if(result != MEM_RESULT_OK)
    printf("Failed to allocate memory: %d", result);
  mem_free(more_mem, &result);
  if(result != MEM_RESULT_OK)
    printf("Failed to allocate memory: %d", result);
  return 0;
}
