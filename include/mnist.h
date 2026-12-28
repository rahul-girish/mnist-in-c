#ifndef MNIST_H
#define MNIST_H

#include <stdint.h>
#include "tensor.h"

tensor* mnist_load_idx(const char* file_path);

#endif	// MNIST_H
