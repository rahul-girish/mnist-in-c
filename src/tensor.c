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
        shape_ = (size_t*) malloc(ndim * sizeof(size_t));
        if(shape_ == NULL)
            goto fail;
        
        memcpy(shape_, shape, ndim * sizeof(size_t));
    }

    if(size > 0)
    {
        data = (size_t*) malloc(size * dtype_size);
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

tensor* tensor_to_float32(const tensor *t)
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
            memcpy(t_->data, t->data, t->size * tensor_dtype_size(TENSOR_FLOAT32));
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
            tensor_free(t_);
            abort();
    }

    return t_;
}

int tensor_compare_shape(const tensor* a, const tensor* b)
{
    if(a == NULL || b == NULL)
        return 0;

    if(a->ndim != b->ndim)
        return 0;

    for(size_t i = 0; i < a->ndim; i++)
    {
        if(a->shape[i] != b->shape[i])
        return 0;
    }

    return 1;
}

tensor* tensor_add(const tensor* a, const tensor* b)
{
    if(a == NULL || b == NULL)
        return NULL;

    if(a->dtype != b->dtype)
    {
        fprintf(stderr, "error: dtype mismatch\n");
        return NULL;
    }

    if(!tensor_compare_shape(a, b))
    {
        fprintf(stderr, "error: shape mismatch\n");
        return NULL;
    }

    tensor* c = tensor_create(a->shape, a->ndim, a->dtype);
    if(c == NULL)
    {
        fprintf(stderr, "error: tensor_create returned NULL\n");
        goto fail;
    }

    switch(a->dtype)
    {
        case TENSOR_FLOAT32:
            for(size_t i = 0; i < a->size; i++)
            {
                ((float*)c->data)[i] = ((float*)a->data)[i] + ((float*)b->data)[i];
            }
            break;
        case TENSOR_UINT8:
            for(size_t i = 0; i < a->size; i++)
            {
                ((uint8_t*)c->data)[i] = ((uint8_t*)a->data)[i] + ((uint8_t*)b->data)[i];
            }
            break;
        case TENSOR_UINT32:
            for(size_t i = 0; i < a->size; i++)
            {
                ((uint32_t*)c->data)[i] = ((uint32_t*)a->data)[i] + ((uint32_t*)b->data)[i];
            }
            break;
        default:
            fprintf(stderr, "error: undefined dtype\n");
            tensor_free(c);
            return NULL;
    }

    return c;
    
    fail:
        tensor_free(c);
        return NULL;
}

tensor* tensor_sub(const tensor* a, const tensor* b)
{
    if(a == NULL || b == NULL)
        return NULL;

    if(a->dtype != b->dtype)
    {
        fprintf(stderr, "error: dtype mismatch\n");
        return NULL;
    }

    if(!tensor_compare_shape(a, b))
    {
        fprintf(stderr, "error: shape mismatch\n");
        return NULL;
    }

    tensor* c = tensor_create(a->shape, a->ndim, a->dtype);
    if(c == NULL)
    {
        fprintf(stderr, "error: tensor_create returned NULL\n");
        goto fail;
    }

    switch(a->dtype)
    {
        case TENSOR_FLOAT32:
            for(size_t i = 0; i < a->size; i++)
            {
                ((float*)c->data)[i] = ((float*)a->data)[i] - ((float*)b->data)[i];
            }
            break;
        case TENSOR_UINT8:
            for(size_t i = 0; i < a->size; i++)
            {
                ((uint8_t*)c->data)[i] = ((uint8_t*)a->data)[i] - ((uint8_t*)b->data)[i];
            }
            break;
        case TENSOR_UINT32:
            for(size_t i = 0; i < a->size; i++)
            {
                ((uint32_t*)c->data)[i] = ((uint32_t*)a->data)[i] - ((uint32_t*)b->data)[i];
            }
            break;
        default:
            fprintf(stderr, "error: undefined dtype\n");
            tensor_free(c);
            return NULL;
    }

    return c;
    
    fail:
        tensor_free(c);
        return NULL;
}

tensor* tensor_mul(const tensor* a, const tensor* b)
{
    if(a == NULL || b == NULL)
        return NULL;

    if(a->dtype != b->dtype)
    {
        fprintf(stderr, "error: dtype mismatch\n");
        return NULL;
    }

    if(!tensor_compare_shape(a, b))
    {
        fprintf(stderr, "error: shape mismatch\n");
        return NULL;
    }

    tensor* c = tensor_create(a->shape, a->ndim, a->dtype);
    if(c == NULL)
    {
        fprintf(stderr, "error: tensor_create returned NULL\n");
        goto fail;
    }

    switch(a->dtype)
    {
        case TENSOR_FLOAT32:
            for(size_t i = 0; i < a->size; i++)
            {
                ((float*)c->data)[i] = ((float*)a->data)[i] * ((float*)b->data)[i];
            }
            break;
        case TENSOR_UINT8:
            for(size_t i = 0; i < a->size; i++)
            {
                ((uint8_t*)c->data)[i] = ((uint8_t*)a->data)[i] * ((uint8_t*)b->data)[i];
            }
            break;
        case TENSOR_UINT32:
            for(size_t i = 0; i < a->size; i++)
            {
                ((uint32_t*)c->data)[i] = ((uint32_t*)a->data)[i] * ((uint32_t*)b->data)[i];
            }
            break;
        default:
            fprintf(stderr, "error: undefined dtype\n");
            tensor_free(c);
            return NULL;
    }

    return c;

    fail:
        tensor_free(c);
        return NULL;
}

tensor* tensor_div(const tensor* a, const tensor* b)
{
    if(a == NULL || b == NULL)
        return NULL;

    if(a->dtype != b->dtype)
    {
        fprintf(stderr, "error: dtype mismatch\n");
        return NULL;
    }

    if(!tensor_compare_shape(a, b))
    {
        fprintf(stderr, "error: shape mismatch\n");
        return NULL;
    }

    tensor* c = tensor_create(a->shape, a->ndim, a->dtype);
    if(c == NULL)
    {
        fprintf(stderr, "error: tensor_create returned NULL\n");
        goto fail;
    }

    switch(a->dtype)
    {
        case TENSOR_FLOAT32:
            for(size_t i = 0; i < a->size; i++)
            {
                if(((float*)b->data)[i] == 0.0f)
                    goto div_by_zero;

                ((float*)c->data)[i] = ((float*)a->data)[i] / ((float*)b->data)[i];
            }
            break;
        case TENSOR_UINT8:
            for(size_t i = 0; i < a->size; i++)
            {
                if(((uint8_t*)b->data)[i] == 0)
                    goto div_by_zero;

                ((uint8_t*)c->data)[i] = ((uint8_t*)a->data)[i] / ((uint8_t*)b->data)[i];
            }
            break;
        case TENSOR_UINT32:
            for(size_t i = 0; i < a->size; i++)
            {
                if(((uint32_t*)b->data)[i] == 0)
                    goto div_by_zero;

                ((uint32_t*)c->data)[i] = ((uint32_t*)a->data)[i] / ((uint32_t*)b->data)[i];
            }
            break;
        default:
            fprintf(stderr, "error: undefined dtype\n");
            tensor_free(c);
            return NULL;
    }

    return c;

    div_by_zero:
        fprintf(stderr, "error: division by zero\n");

    fail:
        tensor_free(c);
        return NULL;
}

tensor* tensor_add_scalar(const tensor* a, void* b)
{
    tensor* c = tensor_create(a->shape, a->ndim, a->dtype);
    if(c == NULL)
    {
        fprintf(stderr, "error: tensor_create returned NULL\n");
        return NULL;
    }

    switch(a->dtype)
    {
        case TENSOR_FLOAT32:
            for(size_t i = 0; i < a->size; i++)
            {
                ((float*)c->data)[i] = ((float*)a->data)[i] + *(float*)b;
            }
            break;
        case TENSOR_UINT8:
            for(size_t i = 0; i < a->size; i++)
            {
                ((uint8_t*)c->data)[i] = ((uint8_t*)a->data)[i] + *(uint8_t*)b;
            }
            break;
        case TENSOR_UINT32:
            for(size_t i = 0; i < a->size; i++)
            {
                ((uint32_t*)c->data)[i] = ((uint32_t*)a->data)[i] + *(uint32_t*)b;
            }
            break;
        default:
            fprintf(stderr, "error: undefined dtype\n");
            tensor_free(c);
            return NULL;
    }

    return c;
}

tensor* tensor_mul_scalar(const tensor* a, void* b)
{
    tensor* c = tensor_create(a->shape, a->ndim, a->dtype);
    if(c == NULL)
    {
        fprintf(stderr, "error: tensor_create returned NULL\n");
        return NULL;
    }

    switch(a->dtype)
    {
        case TENSOR_FLOAT32:
            for(size_t i = 0; i < a->size; i++)
            {
                ((float*)c->data)[i] = ((float*)a->data)[i] * *(float*)b;
            }
            break;
        case TENSOR_UINT8:
            for(size_t i = 0; i < a->size; i++)
            {
                ((uint8_t*)c->data)[i] = ((uint8_t*)a->data)[i] * *(uint8_t*)b;
            }
            break;
        case TENSOR_UINT32:
            for(size_t i = 0; i < a->size; i++)
            {
                ((uint32_t*)c->data)[i] = ((uint32_t*)a->data)[i] * *(uint32_t*)b;
            }
            break;
        default:
            fprintf(stderr, "error: undefined dtype\n");
            tensor_free(c);
            return NULL;
    }

    return c;
}

tensor* tensor_div_scalar(const tensor* a, void* b)
{
    switch(a->dtype)
    {
        case TENSOR_FLOAT32:
            if(*(float*)b == 0.0f)
            {
                fprintf(stderr, "error: cannot divide by zero\n");
                return NULL;
            }
            break;
        case TENSOR_UINT8:
            if(*(uint8_t*)b == 0)
            {
                fprintf(stderr, "error: cannot divide by zero\n");
                return NULL;
            }
            break;
        case TENSOR_UINT32:
            if(*(uint32_t*)b == 0)
            {
                fprintf(stderr, "error: cannot divide by zero\n");
                return NULL;
            }
            break;
        default:
            fprintf(stderr, "error: undefined dtype\n");
            return NULL;
    }

    tensor* c = tensor_create(a->shape, a->ndim, a->dtype);
    if(c == NULL)
    {
        fprintf(stderr, "error: tensor_create returned NULL\n");
        return NULL;
    }

    switch(a->dtype)
    {
        case TENSOR_FLOAT32:
            for(size_t i = 0; i < a->size; i++)
            {
                ((float*)c->data)[i] = ((float*)a->data)[i] / *(float*)b;
            }
            break;
        case TENSOR_UINT8:
            for(size_t i = 0; i < a->size; i++)
            {
                ((uint8_t*)c->data)[i] = ((uint8_t*)a->data)[i] / *(uint8_t*)b;
            }
            break;
        case TENSOR_UINT32:
            for(size_t i = 0; i < a->size; i++)
            {
                ((uint32_t*)c->data)[i] = ((uint32_t*)a->data)[i] / *(uint32_t*)b;
            }
            break;
        default:
            fprintf(stderr, "error: undefined dtype\n");
            tensor_free(c);
            return NULL;
    }

    return c;
}

tensor* tensor_matmul(tensor* a, tensor* b)
{
    if(a == NULL || b == NULL)
    {
        return NULL;
    }

    if(a->dtype != b->dtype)
    {
        fprintf(stderr, "error: dtype mismatch\n");
        return NULL;
    }

    if(a->ndim != 2 || b->ndim != 2)
    {
        fprintf(stderr, "error: incorrect number of dimensions for tensor_matmul\n");
        return NULL;
    }

    if(a->shape[1] != b->shape[0])
    {
        fprintf(stderr, "error: incorrect shape for tensor_matmul\n");
        return NULL;
    }

    size_t shape[2] = {a->shape[0], b->shape[1]};
    tensor* c = tensor_create(shape, 2, a->dtype);
    if(c == NULL)
    {
        fprintf(stderr, "error: tensor_create returned NULL\n");
        return NULL;
    }

    tensor_fill(c, &(float){0.0f});

    switch(a->dtype)
    {
        case TENSOR_FLOAT32:
            for(size_t i = 0; i < a->shape[0]; i++)
            {
                for(size_t j = 0; j < b->shape[1]; j++)
                {
                    for(size_t k = 0; k < a->shape[1]; k++)
                    {
                        float a1 = ((float*)a->data)[(i * a->shape[1]) + k];
                        float b1 = ((float*)b->data)[(k * b->shape[1]) + j];
                        ((float*)c->data)[(i * b->shape[1]) + j] += a1 * b1;
                    }
                }
            }
            break;
        default:
            fprintf(stderr, "error: undefined dtype\n");
            tensor_free(c);
            return NULL;
    }

    return c;
}

tensor* tensor_transpose(tensor* a)
{
    if(a == NULL)
    {
        return NULL;
    }

    if(a->ndim != 2)
    {
        fprintf(stderr, "error: incorrect number of dimensions for tensor_transpose\n");
        return NULL;
    }

    size_t shape[2] = {a->shape[1], a->shape[0]};
    tensor* a_T = tensor_create(shape, 2, a->dtype);
    if(a_T == NULL)
    {
        fprintf(stderr, "error: tensor_create returned NULL\n");
        return NULL;
    }

    switch(a->dtype)
    {
        case TENSOR_FLOAT32:
            for(size_t i = 0; i < a->shape[0]; i++)
            {
                for(size_t j = 0; j < a->shape[1]; j++)
                {
                    ((float*)a_T->data)[(j * a_T->shape[1]) + i] = ((float*)a->data)[(i * a->shape[1] + j)];
                }
            }
            break;
        default:
            fprintf(stderr, "error: undefined dtype\n");
            tensor_free(a_T);
            return NULL;
    }

    return a_T;
}

static void print_rec(const tensor* t, size_t dim, size_t offset, void (*print_dtype)(const void*, size_t))
{
    if (dim == t->ndim)
    {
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