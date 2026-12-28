#include "mnist.h"

#include <inttypes.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>

/**
 *  switch_endianness_uint32
 *  
 *  converts a 4 byte unsigned integer from either big-endian to little-endian or vice-versa.
 *  with O2, this probably gets compiled down to a bswap instruction.
 */
static uint32_t switch_endianness_uint32(uint32_t num)
{
    uint32_t result = 0;
    uint32_t byte1, byte2, byte3, byte4;

    byte1 = num & 0xFF000000;
    byte2 = num & 0x00FF0000;
    byte3 = num & 0x0000FF00;
    byte4 = num & 0x000000FF;

    byte1 = byte1 >> 24;
    byte2 = byte2 >> 8;
    byte3 = byte3 << 8;
    byte4 = byte4 << 24;

    result = result | byte1;
    result = result | byte2;
    result = result | byte3;
    result = result | byte4;

    return result;
}

tensor* mnist_load_idx(const char* file_path)
{
    if(file_path == NULL)
        return NULL;

    FILE* fp = NULL;

    uint8_t type;
    tensor_dtype dtype;
    size_t dtype_size;
    
    uint8_t ndim;
    size_t* shape;
    tensor* t;

    fp = fopen(file_path, "rb");
    if(fp == NULL)
    {
        fprintf(stderr, "error: cannot open file %s\n", file_path);
        goto fail;
    }

    fseek(fp, 2, SEEK_CUR); // ignore the first two bytes, which are always 0.
    fread(&type, sizeof(type), 1, fp);    // the next byte encodes the type.

    switch(type)
    {
        case 0x08:
            dtype = TENSOR_UINT8;
            break;
        case 0x0D:
            dtype = TENSOR_FLOAT32;
            break;
        default:
            fprintf(stderr, "fatal: undefined dtype\n");
            goto fail;
    }
    dtype_size = tensor_dtype_size(dtype);

    fread(&ndim, sizeof(ndim), 1, fp); 
    shape = (size_t*) malloc(ndim * sizeof(size_t));
    if(shape == NULL)
    {
        fprintf(stderr, "error: malloc returned NULL\n");
        goto fail;
    }

    for(size_t i = 0; i < ndim; i++)
    {
        uint32_t temp;
        fread(&temp, sizeof(temp), 1, fp);
        shape[i] = switch_endianness_uint32(temp);
    }

    t = tensor_create(shape, ndim, dtype);
    if(t == NULL)
    {
        fprintf(stderr, "error: tensor_create returned NULL\n");
        goto fail;
    }

    free(shape);
    fread(t->data, dtype_size, t->size, fp);
    fclose(fp);
    return t;

    fail:
    free(shape);
    tensor_free(t);

    if(fp != NULL)
        fclose(fp);

    return NULL;
}
