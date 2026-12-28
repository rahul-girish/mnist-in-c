#include "tensor.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <inttypes.h>

#include "print_dtypes.h"

size_t tensor_dtype_size(tensor_dtype dtype)
{
    switch(dtype) 
    {
        case TENSOR_FLOAT32: 
            return sizeof(float);
        case TENSOR_UINT32:  
            return sizeof(uint32_t);
        case TENSOR_UINT8:   
            return sizeof(uint8_t);
        default:
            fprintf(stderr, "fatal: undefined dtype\n");
            abort();
    }
}

size_t tensor_numel(const size_t* shape, size_t ndim)
{
    size_t result = 1;

    for(size_t i = 0; i < ndim; i++)
    {
        if(shape[i] == 0)
            return 0;
    }

    for(size_t i = 0; i < ndim; i++)
    {

        if(shape[i] > 0 && SIZE_MAX / shape[i] < result)
        {
            fprintf(stderr, "fatal: tensor_numel overflow at dim %zu\n", i);
            abort();
        }
        else
        {
            result *= shape[i];
        }
    }

    return result;
}

tensor* tensor_create(const size_t* shape, size_t ndim, tensor_dtype dtype)
{
    tensor* t = NULL;
    void* data = NULL;
    size_t* shape_ = NULL;
    size_t size = tensor_numel(shape, ndim);
    size_t dtype_size;

    dtype_size = tensor_dtype_size(dtype);

    t = malloc(sizeof(tensor));
    if(t == NULL)
        goto fail;

    if(ndim > 0)
    {
        shape_ = (size_t*) calloc(ndim, sizeof(size_t));
        if(shape_ == NULL)
            goto fail;
        
        memcpy(shape_, shape, ndim * sizeof(size_t));
    }

    if(size > 0)
    {
        data = (size_t*) calloc(size, dtype_size);
        if(data == NULL)
            goto fail;
    }

    t->data = data;
    t->shape = shape_;
    t->ndim = ndim;
    t->size = size;
    t->dtype = dtype;

    return t;

fail:
    free(t);
    free(data);
    free(shape_);
    return NULL;
}

void tensor_free(tensor *t)
{
    if(t == NULL)
        return;
    else
    {
        free(t->data);
        free(t->shape);
        free(t);
    }
}

void tensor_fill(tensor *t, const void* val)
{
    if (t == NULL || val == NULL)
        return;

    switch(t->dtype)
    {
        case TENSOR_FLOAT32: 
        {
            float val_ = *(const float*) val;

            for(size_t i = 0; i < t->size; i++)
                ((float*)t->data)[i] = val_;

            break;
        }
        case TENSOR_UINT32:
        {
            uint32_t val_ = *(const uint32_t*) val;
            
            for(size_t i = 0; i < t->size; i++)
                ((uint32_t*)t->data)[i] = val_;

            break;
        }
        case TENSOR_UINT8:
        {
            uint8_t val_ = *(const uint8_t*) val;
            
            for(size_t i = 0; i < t->size; i++)
                ((uint8_t*)t->data)[i] = val_;

            break;
        }
        default:
            fprintf(stderr, "fatal: undefined dtype\n");
            abort();
    }
}

int tensor_reshape(tensor* t, const size_t* shape, size_t ndim)
{
    if(t == NULL)
        return 0;

    if(ndim > 0 && shape == NULL)
        return 0;

    if(tensor_numel(shape, ndim) != t->size)
        return 0;

    size_t* shape_ = NULL;
    if(ndim > 0)
    {
        shape_ = (size_t*) malloc(ndim * sizeof(size_t));
        if(shape_ == NULL)
        {
            fprintf(stderr, "error: malloc returned NULL\n");
            return 0;
        }

        memcpy(shape_, shape, ndim * sizeof(size_t));
    }

    free(t->shape);
    t->shape = shape_;
    t->ndim = ndim;

    return 1;
}

tensor* tensor_to_float32(tensor *t)
{
    if(t == NULL)
        return NULL;

    tensor* t_ = tensor_create(t->shape, t->ndim, TENSOR_FLOAT32);
    if(t_ == NULL)
    {
        fprintf(stderr, "error: tensor_create failed\n");
        return NULL;
    }

    switch(t->dtype)
    {
        case TENSOR_FLOAT32:
            memcpy(t_->data, t->data, t->size);
            break;
        case TENSOR_UINT8:
            for(size_t i = 0; i < t->size; i++)
                ((float*)t_->data)[i] = (float) ((uint8_t*)t->data)[i];
            break;
        case TENSOR_UINT32:
            for(size_t i = 0; i < t->size; i++)
                ((float*)t_->data)[i] = (float) ((uint32_t*)t->data)[i];
            break;
        default:
            fprintf(stderr, "fatal: undefined datatype\n");
            free(t_);
            abort();
    }

    return t_;
}

static void print_rec(const tensor* t, size_t dim, size_t offset, void (*print_dtype)(const void*, size_t))
{
    if (dim == t->ndim) {
        print_dtype(t->data, offset);
        return;
    }

    printf("{");
    size_t stride = 1;

    for(size_t i = dim + 1; i < t->ndim; i++)
        stride *= t->shape[i];

    for(size_t i = 0; i < t->shape[dim]; i++)
    {
        if(i > 0)
            printf(", ");

        print_rec(t, dim + 1, offset + i * stride, print_dtype);
    }

    printf("}");
}

void tensor_print(const tensor* t)
{
    if (t == NULL)
    {
        printf("NULL\n");
        return;
    }

    switch(t->dtype)
    {
        case TENSOR_FLOAT32:
            print_rec(t, 0, 0, print_float32);
            break;
        case TENSOR_UINT32:
            print_rec(t, 0, 0, print_uint32);
            break;
        case TENSOR_UINT8:
            print_rec(t, 0, 0, print_uint8);
            break;
        default:
            fprintf(stderr, "fatal: undefined dtype\n");
            abort();
    }

    printf("\n");
}

void tensor_info(const tensor* t)
{
    if(t == NULL)
    {
        printf("NULL\n");
        return;
    }
    printf("Shape: {");
    for(size_t i = 0; i < t->ndim; i++)
    {
        printf("%zu", t->shape[i]);
        if(i != t->ndim - 1)
            printf(", ");
    }
    printf("}\n");

    printf("ndim: %zu\n", t->ndim);
    printf("dtype: ");

    switch(t->dtype)
    {
        case TENSOR_FLOAT32:
            printf("float32\n");
            break;
        case TENSOR_UINT32:
            printf("uint32\n");
            break;
        case TENSOR_UINT8:
            printf("uint8\n");
            break;
        default:
            printf("undefined\n");
    }
}