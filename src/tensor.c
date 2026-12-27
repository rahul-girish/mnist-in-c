#include "tensor.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

tensor_float* tensor_float_create(const size_t* shape, size_t ndim)
{
    tensor_float* t = NULL;
    float* data = NULL;
    size_t* shape_ = NULL;
    size_t size = tensor_numel(shape, ndim);

    t = malloc(sizeof(tensor_float));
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
        data = (float*) calloc(size, sizeof(float));
        if(data == NULL)
            goto fail;
    }

    t->data = data;
    t->shape = shape_;
    t->ndim = ndim;
    t->size = size;    

    return t;

fail:
    free(t);
    free(data);
    free(shape_);
    return NULL;
}

void tensor_float_free(tensor_float *t)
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

void tensor_float_fill(tensor_float *t, float val)
{
    for(size_t i = 0; i < t->size; i++)
    {
        t->data[i] = val;
    }
}

static void print_rec(const tensor_float* t, size_t dim, size_t offset)
{
    if (dim == t->ndim) {
        printf("%.4f", t->data[offset]);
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

        print_rec(t, dim + 1, offset + i * stride);
    }

    printf("}");
}

void tensor_float_print(const tensor_float* t)
{
    if (t == NULL)
    {
        printf("NULL\n");
        return;
    }

    print_rec(t, 0, 0);
    printf("\n");
}