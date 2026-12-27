#ifndef TENSOR_H
#define TENSOR_H

#include <stddef.h>

/**
 *  struct tensor_xxx
 *  
 *  Contains an n-dimensional array and all its attributes.
 *  
 *  @data - a pointer to contiguous memory where the data is stored.
 *  @shape - a pointer to an array containing the sizes of each dimension.
 *  @ndim - the number of dimensions.
 *  @size - the total number of elements in the tensor.
 */

typedef struct tensor_float {
    float* data;
    size_t* shape;
    size_t ndim;
    size_t size;
} tensor_float;

/**
 *  tensor_numel()
 *
 *  returns the number of elements in a tensor.
 *  
 *  @shape - the shape of the tensor.
 *  @ndim - the number of dimensions of the tensor.
 */
size_t tensor_numel(const size_t* shape, size_t ndim);

/**
 *  tensor_xxx_create()
 *  
 *  allocates the required memory for a tensor and returns a pointer to it.
 *  returns NULL in case memory allocation fails.
 *  
 *  @shape - the shape of the tensor.
 *  @ndim - the number of dimensions of the tensor.
 */
tensor_float* tensor_float_create(const size_t* shape, size_t ndim);

/**
 *  tensor_xxx_free()
 *
 *  frees all memory associated with the tensor.
 *  sets @t to NULL if successful.
 */
void tensor_float_free(tensor_float *t);

/**
 *  tensor_xxx_fill
 *
 *  set all elements of tensor @t to @val.
 */
void tensor_float_fill(tensor_float *t, float val);

/**
 *  tensor_xxx_print
 *  
 *  print tensor @t to stdout.
 */
void tensor_float_print(const tensor_float *t);

#endif  // TENSOR_H