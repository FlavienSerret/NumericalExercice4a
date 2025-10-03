#include "matrix.h"
#include <iostream>
#include "vector.h"

using namespace std;

void jacobiStep(const Matrix& a, const Vector& b, Vector& t, Vector& x, int n);
double calculateDiff(const Vector& t, const Vector& x, int n);
bool diagonalDom(const Matrix& a, int n);

// Reads in the matrix A, x start vector and b vector from the keyboard
// Creates the vector t
// Prompts the user for the tolerance
// Informs the user whether the matrix is diagonally dominant or not
// Performs a loop executing jacobiStep and calculateDiff printing out each iteration vector and error difference and stopping 
// if either the difference becomes smaller than the tolerance or the number of iterations exceeds 30

void main() {
	int n;
	cout << "Enter the size of the matrix (n x n): ";
	cin >> n;
	Matrix A(n, n);
	Vector b(n);
	Vector x(n);
	Vector t(n);
	cout << "Enter the elements of the matrix A row by row:\n";
	for (int i = 0; i < n; ++i) {
		for (int j = 0; j < n; ++j) {
			std::cin >> A[i][j];
		}
	}
	cout << "Enter the elements of the vector b:\n";
	for (int i = 0; i < n; ++i) {
		std::cin >> b[i];
	}
	cout << "Enter the initial guess vector x:\n";
	for (int i = 0; i < n; ++i) {
		std::cin >> x[i];
	}
	double tolerance;
	cout << "Enter the tolerance: ";
	cin >> tolerance;
	if (diagonalDom(A, n)) {
		std::cout << "The matrix is diagonally dominant.\n";
	} else {
		std::cout << "The matrix is not diagonally dominant.\n";
	}

	int iteration = 0;
	double diff;
	do {
		jacobiStep(A, b, t, x, n);
		diff = calculateDiff(t, x, n);
		x = t; // Update x to the new approximation
		cout << "Iteration " << iteration + 1 << ": x = ";
		for (int i = 0; i < n; ++i) {
			cout << x[i] << " ";
		}
		cout << ", Error = " << diff << endl;
		iteration++;
	} while (diff > tolerance && iteration < 30);
	
}