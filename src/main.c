#include <stdio.h>

#include "tensor.h"
#include "mnist.h"
#include <inttypes.h>

int main(int argc, char** argv)
{
	printf("%d\n", argc);
	printf("%s\n", argv[0]);
	printf("hello\n");

	tensor* t = mnist_load_idx("data/mnist/train-images.idx3-ubyte");
	tensor_info(t);

	size_t s1[2] = {60000, 784};
	tensor_reshape(t, s1, 2);
	tensor_info(t);

	tensor* t1 = tensor_to_float32(t);
	tensor_info(t1);

	tensor* t2 = tensor_div_scalar(t1, &(float){255.0f});
	tensor_info(t2);

	tensor_free(t);
	tensor_free(t1);
	tensor_free(t2);

	return 0;
}