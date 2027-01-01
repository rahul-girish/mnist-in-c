#include <stdio.h>

#include "tensor.h"
#include "mnist.h"
#include "activations.h"
#include <inttypes.h>

int main(int argc, char** argv)
{
	printf("%d\n", argc);
	printf("%s\n", argv[0]);
	printf("hello\n");

	// tensor* t = mnist_load_idx("data/mnist/train-images.idx3-ubyte");
	// tensor_info(t);

	// size_t s1[2] = {60000, 784};
	// tensor_reshape(t, s1, 2);
	// tensor_info(t);

	// tensor* t1 = tensor_to_float32(t);
	// tensor_info(t1);

	// tensor* t2 = tensor_div_scalar(t1, &(float){255.0f});
	// tensor_info(t2);

	// tensor_free(t);
	// tensor_free(t1);
	// tensor_free(t2);

	float a1[6] = {2, 1, 3, 4, 0, 2};
	size_t a1_size[2] = {2, 3};
	tensor* a = tensor_create(a1_size, 2, TENSOR_FLOAT32);
	for(size_t i = 0; i < 6; i++)
	{
		((float*)a->data)[i] = a1[i];
	}

	float b1[6] = {-5, -2, -1, 4, 3, 7};
	size_t b1_size[2] = {3, 2};
	tensor* b = tensor_create(b1_size, 2, TENSOR_FLOAT32);
	for(size_t i = 0; i < 6; i++)
	{
		((float*)b->data)[i] = b1[i];
	}

	tensor_info(a);
	tensor_print(a);
	tensor_info(b);
	tensor_print(b);

	tensor* c = tensor_matmul(a, b);
	tensor_info(c);
	tensor_print(c);

	tensor* d = tensor_transpose(c);
	tensor_print(d);
    
    tensor* e = activation_relu(c);
    
    tensor_print(e);

	tensor_free(a);
	tensor_free(b);
	tensor_free(c);
    tensor_free(d);
    tensor_free(e);
	
	return 0;
}