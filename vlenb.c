#include <riscv_vector.h>
#include <stdio.h>

int main() {
	printf("Testing rv64v vlenb:\n");

	unsigned int vl = __riscv_vlenb();

	if(vl < 1) {
		printf("Test failed. vlenb = %d\n", vl); 
		return 1;
	}
	
	printf("Test success. (vlenb = %d)\n", vl);
}
