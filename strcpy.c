#include <riscv_vector.h>
#include <stdio.h>
#include <string.h>

char *strcpy_rvv(char *destination, const char *source);

int main() {
	printf("Testing strcpy_rvv:\n");

	char str1[] = "Hello, world!";
	char str2[20];

	strcpy_rvv(str2, str1);

	for(int i = 0; i < strlen(str1); i++) {
		if(str1[i] != str2[i]) {
		    printf("Test failed, %c != %c\n", str1[i], str2[i]);
		}
	}

	printf("Test success.\n");
}

char *strcpy_rvv(char *destination, const char *source) {
	unsigned char *dst = (unsigned char *)destination;
	unsigned char *src = (unsigned char *)source;
	size_t vlmax = __riscv_vsetvlmax_e8m8();
	long first_set_bit = -1;
	// This loop stops when among the loaded bytes we find the null byte
	// of the string i.e., when first_set_bit >= 0
	for (size_t vl; first_set_bit < 0; src += vl, dst += vl) {
		// Load up to vlmax elements if possible.
		// vl is set to the maximum number of elements, no more than vlmax, that
		// could be loaded without causing a memory fault.
		vuint8m8_t vec_src = __riscv_vle8ff_v_u8m8(src, &vl, vlmax);
		// Mask that states where null bytes are in the loaded bytes.
		vbool1_t string_terminate = __riscv_vmseq_vx_u8m8_b1(vec_src, 0, vl);
		// If the null byte is not in the loaded bytes the resulting mask will
		// be all ones, otherwise only the elements up to and including the
		// first null byte of the resulting will be enabled.
		vbool1_t mask = __riscv_vmsif_m_b1(string_terminate, vl);
		// Store the enabled elements as determined by the mask above.
		__riscv_vse8_v_u8m8_m(mask, dst, vec_src, vl);
		// Determine if we found the null byte in the loaded bytes.
		// If not found, first_set_bit is set to all ones (i.e., -1), otherwise
		// first_set_bit will be the number of the first element enabled in the
		// mask.
		first_set_bit = __riscv_vfirst_m_b1(string_terminate, vl);
	}
	return destination;
}
