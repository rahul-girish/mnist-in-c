#include "print_dtypes.h"

#include <inttypes.h>


void print_float32(const void* data, size_t offset)
{
    printf("%.4f", ((float*)data)[offset]);
}

void print_uint32(const void* data, size_t offset)
{
    printf("%" PRIu32, ((uint32_t*)data)[offset]);
}

void print_uint8(const void* data, size_t offset)
{
    printf("%" PRIu32, ((uint8_t*)data)[offset]);
}