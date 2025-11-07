#include <riscv_vector.h>
#include <stdio.h>

void matmul_reference(double *a, double *b, double *c, int n, int m, int p);
void matmul_rvv(double *a, double *b, double *c, int n, int m, int p);

int main() {
	printf("Testing rv64v matmul: \n");

	double a[] = { 1.0, 2.0, 3.0, 4.0, 5.0, 6.0 };
	double b[] = { 1.0, 2.0, 3.0, 4.0, 5.0, 6.0 };
	double c[] = { 1.0, 2.0, 3.0, 4.0, 5.0, 6.0 };
	double c_ref[] = { 1.0, 2.0, 3.0, 4.0, 5.0, 6.0 };

	matmul_reference(a, b, c_ref, 2, 3, 3);
	matmul_rvv(a, b, c, 2, 3, 3);

	for(int i = 0; i < 6; i++) {
		if(c[i] != c_ref[i]) {
			printf("Test failed, %f != %f\n", c[i], c_ref[i]);
			return 1;
		}
	}

	printf("Test success.\n");
}

// matrix multiplication
// C[0..n)[0..m) = A[0..n)[0..p) x B[0..p)[0..m)
void matmul_reference(double *a, double *b, double *c, int n, int m, int p) {
	for (int i = 0; i < n; ++i) {
		for (int j = 0; j < m; ++j) {
			c[i * m + j] = 0;

			for (int k = 0; k < p; ++k) {
				c[i * m + j] += a[i * p + k] * b[k * m + j];
			}
		}
	}
}


void matmul_rvv(double *a, double *b, double *c, int n, int m, int p) {
	size_t vlmax = __riscv_vsetvlmax_e64m1();
	for (int i = 0; i < n; ++i) {
		for (int j = 0; j < m; ++j) {
			double *ptr_a = &a[i * p];
			double *ptr_b = &b[j];
			int k = p;
			// Set accumulator to zero.
		vfloat64m1_t vec_s = __riscv_vfmv_v_f_f64m1(0.0, vlmax);
			vfloat64m1_t vec_zero = __riscv_vfmv_v_f_f64m1(0.0, vlmax);

			for (size_t vl; k > 0; k -= vl, ptr_a += vl, ptr_b += vl * m) {
				vl = __riscv_vsetvl_e64m1(k);
				// Load row a[i][k..k+vl)
				vfloat64m1_t vec_a = __riscv_vle64_v_f64m1(ptr_a, vl);
				// Load column b[k..k+vl)[j]
				vfloat64m1_t vec_b =
				__riscv_vlse64_v_f64m1(ptr_b, sizeof(double) * m, vl);
				// Accumulate dot product of row and column. If vl < vlmax we need to
				// preserve the existing values of vec_s, hence the tu policy.
				vec_s = __riscv_vfmacc_vv_f64m1_tu(vec_s, vec_a, vec_b, vl);
			}

			// Final accumulation.
			vfloat64m1_t vec_sum =
			__riscv_vfredusum_vs_f64m1_f64m1(vec_s, vec_zero, vlmax);
			double sum = __riscv_vfmv_f_s_f64m1_f64(vec_sum);
			c[i * m + j] = sum;
		}
	}
}
