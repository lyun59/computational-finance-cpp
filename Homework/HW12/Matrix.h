#pragma once
#include <vector>
#include <iostream>

namespace fre {
	typedef std::vector<double> Vector;
	typedef std::vector<Vector> Matrix;
	// overload operators as independent functions
	Vector operator*(const Matrix& C, const Vector& V);
	Vector operator*(const double& a, const Vector& V);
	Vector operator*(const Vector& V, const Vector& W);
	Vector operator+(const double& a, const Vector& V);
	Vector operator+(const Vector& V, const Vector& W);  // referece to const for V and W, V + W -> U, V and W do not change
	Vector exp(const Vector& V);
	double operator^(const Vector& V, const Vector& W); // scalar operator
	std::ostream& operator<<(std::ostream& out, Vector& V);	// Overload cout for Vector
	std::ostream& operator<<(std::ostream& out, Matrix& W);	// Overload cout for Matrix
}
