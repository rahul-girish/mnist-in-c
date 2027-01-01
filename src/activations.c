#include "activations.h"
#include <assert.h>
#include <stdio.h>

tensor* activation_relu(const tensor* t)
{
    if(t == NULL)
        return NULL;
    
    assert(t->dtype == TENSOR_FLOAT32);
    
    tensor* result = tensor_create(t->shape, t->ndim, t->dtype);
    if(result == NULL)
    {
        fprintf(stderr, "error: tensor_create returned NULL\n");
        return NULL;
    }
    
    for(size_t i = 0; i < t->size; i++)
    {
        float a = ((float*)t->data)[i];
        ((float*)result->data)[i] = a > 0.0f ? a : 0.0f;
    }
    
    return result;
}