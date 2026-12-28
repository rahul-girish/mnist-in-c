#ifndef MNIST_H
#define MNIST_H

#include <stdint.h>
#include "tensor.h"

/**
 *  mnist_load_idx()
 *
 *  reads an idx file into a tensor.
 *  returns a pointer to that tensor.
 */
tensor* mnist_load_idx(const char* file_path);

#endif	// MNIST_H
