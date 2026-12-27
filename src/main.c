#include <stdio.h>

#include "tensor.h"
#include "mnist.h"
#include <inttypes.h>

int main(int argc, char** argv)
{
	printf("%d\n", argc);
	printf("%s\n", argv[0]);
	printf("hello\n");

	size_t s1[3] = {2, 3, 4};

	tensor* t = tensor_create(s1, 3, TENSOR_FLOAT32);

	tensor_print(t);

	tensor_fill(t, &(float){5.0f});

	tensor_print(t);
	tensor_info(t);

	return 0;
}