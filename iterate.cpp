#include "cmath"
#include "matrix.h"
#include "vector.h"

using namespace std;



// the first for performing one step of the Jacobi iteration with prototype
void jacobiStep(const Matrix& a, const Vector& b, Vector& t, Vector& x, int n) {
	for (int i = 1; i < n; i++) {
		t[i] = x[i];
	}
	for (int i = 1; i < n; i++) {
		int sum1 = 0.0;
		for (int j = 1; j < i - 1; j++) {
			sum1 += a[i][j] * t[j];
		}
		int sum2 = 0.0;
		for (int j = i + 1; j < n; j++) {
			sum2 += a[i][j] * t[j];
			
		}
		x[i] = (b[i] - sum1 - sum2) / a[i][i];
	}
};

//The second for calculating the 2-norm of the difference vector between the previous and current iteration, with prototype
double calculateDiff(const Vector& t, const Vector& x, int n) {
	vector<double> d;
	for (int i = 1; i < n; i++) {
		d[i] = t[i] - x[i];
	}
	int sum = 0.0;
	for (int i = 1; i < n; i++) {
		sum += d[i] * d[i];
	}
	
	return sqrt(sum);
};

//The second for calculating the 2-norm of the difference vector between the previous and current iteration, with prototype
bool diagonalDom(const Matrix& a, int n) {
	for (int i = 1; i < n; i++) {
		int sum = 0.0;
		for (int j = 1; j < n; j++) {
			if (i != j) {
				sum += abs(a[i][j]);
			}
		}
		if (abs(a[i][i]) < sum) {
			return false;
		}
	}
};