#include <riscv_vector.h>
#include <stdio.h>

void *memcpy_rvv(void *restrict destination, const void *restrict source, size_t n);

int main() {
	printf("Testing rv64v memcpy:\n");

	int a[] = {1, 2, 3};
	int b[3];
	memcpy_rvv(b, a, sizeof(a));

	for(int i=0; i<= 2; i++) {
		if(a[i] != b[i]) {
			printf("Test failed, %d != %d\n", a[i], b[i]);
			return 2;
		}
	}

	printf("Test success.\n");
}

void *memcpy_rvv(void *restrict destination, const void *restrict source, size_t n) {
	unsigned char *dst = destination;
	const unsigned char *src = source;
	// copy data byte by byte
	for (size_t vl; n > 0; n -= vl, src += vl, dst += vl) {
		vl = __riscv_vsetvl_e8m8(n);
		// Load src[0..vl)
		vuint8m8_t vec_src = __riscv_vle8_v_u8m8(src, vl);
		// Store dst[0..vl)
		__riscv_vse8_v_u8m8(dst, vec_src, vl);
		// src is incremented vl (bytes)
		// dst is incremented vl (bytes)
		// n is decremented vl
	}
	return destination;
}
