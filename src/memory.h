#pragma once

typedef __SIZE_TYPE__ size_t;

typedef enum {
  MEM_RESULT_OK,
  MEM_ALLOC_RESULT_FAILED,
  MEM_ALLOC_RESULT_SIZE_ZERO,
  MEM_FREE_RESULT_POINTER_NULL,
  MEM_REALLOC_RESULT_FAILED,
  MEM_SIZE_RESULT_POINTER_NULL,
  MEM_COPY_RESULT_SOURCE_NULL,
  MEM_COPY_RESULT_DESTINATION_NULL
} mem_result;

void* mem_alloc(size_t size, mem_result* result);

void mem_free(void* ptr, mem_result* result);

void mem_copy(void* source, void* dest, size_t size, mem_result* result);

size_t mem_size(void* ptr, mem_result* result);

void* mem_realloc(void* source, size_t size, mem_result* result);

