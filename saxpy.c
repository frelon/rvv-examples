#include <riscv_vector.h>
#include <stdio.h>

void saxpy_reference(size_t n, const float a, const float *x, float *y);
void saxpy_rvv(size_t n, const float a, const float *x, float *y);

int main() {
	printf("Testing rv64v saxpy:\n");

	int n = 3;
	float x[] = {1.0, 2.0, 2.5};
	float y[] = {0.0, 0.0, 0.0};
	float y_ref[] = {0.0, 0.0, 0.0};

	saxpy_reference(n, 2, x, y_ref);
	saxpy_rvv(n, 2, x, y);

	for(int i = 0; i < n; i++) {
		if(y[i] != y_ref[i]) {
			printf("Test failed, %f != %f\n", y[i], y_ref[i]);
			return 1;
		}
	}

	printf("Test success.\n");
}

void saxpy_reference(size_t n, const float a, const float *x, float *y) {
	for (size_t i = 0; i < n; ++i) {
		y[i] = a * x[i] + y[i];
	}
}

void saxpy_rvv(size_t n, const float a, const float *x, float *y) {
	for (size_t vl; n > 0; n -= vl, x += vl, y += vl) {
		vl = __riscv_vsetvl_e32m8(n);
		// Load x[i..i+vl)
		vfloat32m8_t vx = __riscv_vle32_v_f32m8(x, vl);
		// Load y[i..i+vl)
		vfloat32m8_t vy = __riscv_vle32_v_f32m8(y, vl);
		// Computes vy[0..vl) + a*vx[0..vl)
		// and stores it in y[i..i+vl)
		__riscv_vse32_v_f32m8(y, __riscv_vfmacc_vf_f32m8(vy, a, vx, vl), vl);
	}
}

