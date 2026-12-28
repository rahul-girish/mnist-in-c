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

	tensor_free(t);
	tensor_free(t1);

	return 0;
}