// include: eigen3
#include <Eigen/Dense>
#include <Eigen/Sparse>
#include "check.h"
using namespace Eigen;
int main() { MatrixXd a(6, 6); for (int i = 0; i < 36; i++) a(i / 6, i % 6) = (i * 17 % 23) + (i % 7 == 0 ? 10 : 0); VectorXd b = VectorXd::LinSpaced(6, 1, 6); CHECK((a * a.partialPivLu().solve(b) - b).norm() < 1e-9); CHECK((a * a.colPivHouseholderQr().solve(b) - b).norm() < 1e-9); MatrixXd s = a.transpose() * a; SelfAdjointEigenSolver<MatrixXd> e(s); CHECK((s * e.eigenvectors() - e.eigenvectors() * e.eigenvalues().asDiagonal()).norm() < 1e-7); JacobiSVD<MatrixXd> v(a); CHECK(std::abs(v.singularValues()(0) - std::sqrt(e.eigenvalues()(5))) < 1e-8); CHECK((a * a.inverse() - MatrixXd::Identity(6, 6)).norm() < 1e-9); Quaterniond q(AngleAxisd(M_PI / 2, Vector3d::UnitZ())); CHECK((q * Vector3d::UnitX() - Vector3d::UnitY()).norm() < 1e-12); SparseMatrix<double> m(50, 50); for (int i = 0; i < 50; i++) { m.insert(i, i) = 4; if (i) m.insert(i, i - 1) = -1; if (i < 49) m.insert(i, i + 1) = -1; } SimplicialLDLT<SparseMatrix<double>> l(m); VectorXd o = VectorXd::Ones(50); CHECK((m * l.solve(o) - o).norm() < 1e-12); printf("det %.4f\n", a.determinant()); }
