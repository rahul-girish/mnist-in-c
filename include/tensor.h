#ifndef TENSOR_H
#define TENSOR_H

#include <stddef.h>

typedef enum {
    TENSOR_FLOAT32,
    TENSOR_UINT8,
    TENSOR_UINT32
} tensor_dtype;

/**
 *  struct tensor
 *  
 *  Contains an n-dimensional array and all its attributes.
 *  
 *  @data - a pointer to contiguous memory where the data is stored.
 *  @shape - a pointer to an array containing the sizes of each dimension.
 *  @ndim - the number of dimensions.
 *  @size - the total number of elements in the tensor.
 *  @dtype - the data type of the tensor.
 */
typedef struct tensor {
    void* data;
    size_t* shape;
    size_t ndim;
    size_t size;
    tensor_dtype dtype;
} tensor;

/**
 *  tensor_dtype_size()
 *  
 *  returns the size of tensor_dtype @dtype.
 */
size_t tensor_dtype_size(tensor_dtype dtype);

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
 *  tensor_create()
 *  
 *  allocates the required memory for a tensor and returns a pointer to it.
 *  returns NULL in case memory allocation fails.
 *  
 *  @shape - the shape of the tensor.
 *  @ndim - the number of dimensions of the tensor.
 */
tensor* tensor_create(const size_t* shape, size_t ndim, tensor_dtype dtype);

/**
 *  tensor_free()
 *
 *  frees all memory associated with the tensor.
 *  sets @t to NULL if successful.
 */
void tensor_free(tensor *t);

/**
 *  tensor_fill()
 *
 *  set all elements of tensor @t to @val.
 */
void tensor_fill(tensor *t, const void* val);

/**
 *  tensor_reshape()
 *  
 *  change the shape of tensor @t.
 *  only works if the old and new shapes have the same number of elements.
 *  
 *  returns 1 if succeeded and 0 if failed.
 */
int tensor_reshape(tensor* t, const size_t* new_shape, size_t new_ndim);

/**
 *  tensor_to_float32()
 *
 *  return a copy of @t with dtype TENSOR_FLOAT32. 
 */
tensor* tensor_to_float32(const tensor *t);

/**
 *  tensor_compare_shape()
 *  
 *  compare the shapes of tensors @a and @b.
 *  returns 1 if identical, else returns 0.
 */
int tensor_compare_shape(const tensor* a, const tensor* b);

tensor* tensor_add(const tensor* a, const tensor* b);
tensor* tensor_sub(const tensor* a, const tensor* b);
tensor* tensor_mul(const tensor* a, const tensor* b);
tensor* tensor_div(const tensor* a, const tensor* b);

tensor* tensor_add_scalar(const tensor* a, void* b);
tensor* tensor_mul_scalar(const tensor* a, void* b);
tensor* tensor_div_scalar(const tensor* a, void* b);

tensor* tensor_matmul(tensor* a, tensor* b);

tensor* tensor_transpose(tensor* a);

/**
 *  tensor_info()
 *
 *  print information about tensor @t to stdout.
 */
void tensor_info(const tensor* t);

/**
 *  tensor_print()
 *  
 *  print tensor @t to stdout.
 */
void tensor_print(const tensor *t);


#endif  // TENSOR_H