#ifndef PRINT_DTYPES_H
#define PRINT_DTYPES_H

#include <stdint.h>
#include <stdio.h>

void print_float32(const void* ptr, size_t offset);
void print_uint32(const void* data, size_t offset);
void print_uint8(const void* data, size_t offset);

#endif  // PRINT_DTYPES_H