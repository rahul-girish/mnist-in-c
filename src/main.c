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
	tensor_free(t);

	return 0;
}