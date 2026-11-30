#include <iostream>
#include <vector>
#include "csr_matrix.h"

int main() {
  //Создание из координатного формата 
  CSR_matrix<double> A = CSR_matrix<double>().from_coo
  (
    3, 3,
    {0, 0, 1, 2, 2},          // rows
    {0, 2, 1, 0, 2},          // cols
    {1.0, 2.0, 3.0, 4.0, 5.0} // vals
  );

  std::cout << "Matrix A:\n";
  A.print_dense();

  //Сложение матриц
  CSR_matrix<double> B(3, 3);
  B.set_from_vectors({2, 1, 0}, {0, 1, 2, 3}, {-2.0, 7.0, 1.0});

  std::cout << "Matrix B:\n";
  B.print_dense();

  CSR_matrix<double> C = A + B;
  std::cout << "A + B:\n";
  C.print_dense();

  //Умножение на вектор
  std::vector<double> x = {1.0, 2.0, 3.0};
  std::cout << "Vector x = [ ";
  for (double val : x) 
  {
    std::cout << val << " ";
  }
  std::cout << "]\n";

  std::vector<double> y = A * x;
  std::cout << "A * x = [ ";
  for (double val : y) 
  {
    std::cout << val << " ";
  }
  std::cout << "]\n\n";

  //Транспонирование
  CSR_matrix<double> AT = A.transpose();
  std::cout << "Transposed A:\n";
  AT.print_dense();

  return 0;
}
