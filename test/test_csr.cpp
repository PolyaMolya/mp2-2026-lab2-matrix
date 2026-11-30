#include <gtest.h>
#include <stdexcept>
#include <vector>
#include "csr_matrix.h"


TEST(CreatingTest, can_create_matrix)
{
  ASSERT_NO_THROW(CSR_matrix m(10,10,20));
  CSR_matrix m(10,10,0);
  
  EXPECT_EQ(m.Col, nullptr);
  EXPECT_EQ(m.Val, nullptr);
  EXPECT_EQ(m.nz, 0);
  EXPECT_EQ(m.capacity, 0);
}


TEST(CreatingTest, can_generate_matrix)
{
	CSR_matrix<double> m(10, 10);
	ASSERT_NO_THROW(m.generate_matrix(3, 0.5, 2.5));
  // m.print_coo();
}

TEST(CreatingTest, can_set_from_vectors)
{
	CSR_matrix m(5, 5);
	std::vector<size_t> cols = {0, 2, 4, 1, 3};
	std::vector<size_t> rows = {0, 2, 2, 4, 5};
	std::vector<double> vals = {1.0, 2.0, 3.0, 4.0, 5.0};
	m.set_from_vectors(cols, rows, vals);
  // m.print_coo();
}

TEST(OperatorEQ, double_equal_matrix)
{
  CSR_matrix<double> m(3,2); 
  m.generate_matrix(1, 0.5, 2.5);
  CSR_matrix eq = m;
  EXPECT_TRUE(m == eq);
}

TEST(OperatorEQ, diff_dimensions)
{
  CSR_matrix m(3,2);
  CSR_matrix k(2,3);
  EXPECT_FALSE(m == k);
}

TEST(OperatorEQ, diff_nz_matrix)
{
  CSR_matrix m(2,2,1);
  CSR_matrix k(2,2,2);
  EXPECT_FALSE(m == k);
}

TEST(OperatorEQ, permissible_precision)
{
  CSR_matrix<double> m(30,30);
  m.generate_matrix(1, 0.5, 2.5);
  CSR_matrix d = m;
  d.Val[0] += 1e-11;
  EXPECT_TRUE(d == m);
}

TEST(OperatorEQ, non_permissible_precision)
{
  CSR_matrix<double> m(30,30);
  m.generate_matrix(1, 0.5, 2.5);
  CSR_matrix d = m;
  d.Val[0] += 1e-8;
  EXPECT_FALSE(d == m);
}

TEST(OperatorEQ, int_equal_matrix)
{
  CSR_matrix<int> m(100,100);
  m.generate_matrix(3, 14, 74);
  CSR_matrix<int> d = m;
  EXPECT_TRUE(d == m);
  d.Val[0] += 1;
  EXPECT_FALSE(d == m);
}

TEST(OperatorADD, zero_matrix)
{
  CSR_matrix m(3,3);
  CSR_matrix k = m;
  CSR_matrix res = k + m;
  EXPECT_TRUE(res.nz == 0);
  EXPECT_TRUE(res.Val == nullptr);
}

TEST(OperatorADD, 1x1_matrix)
{
  CSR_matrix<int> m(1,1);
  m.set_from_vectors({0}, {0,1}, {17});
  CSR_matrix<int> k(1,1);
  k.set_from_vectors({0}, {0,1}, {64});
  CSR_matrix<int> res = m + k;
  EXPECT_EQ(res.Val[0], (17 + 64));
  EXPECT_EQ(res.nz, 1);
}

TEST(OperatorADD, adding)
{
  CSR_matrix<int> a(3,3);
  std::vector<size_t> cols = {0,1,2,2};
  std::vector<int> vals = {1,3,4,5};
  std::vector<size_t> rows = {0,1,3,4};
  a.set_from_vectors(cols, rows, vals);
  CSR_matrix<int> b(3,3);
  std::vector<size_t> bcols = {2,0,2};
  std::vector<int> bvals = {2,1,8};
  std::vector<size_t> brows = {0,1,1,3};
  b.set_from_vectors(bcols, brows, bvals);
  CSR_matrix<int> expect(3,3);
  std::vector<size_t> ecols = {0,2,1,2,0,2};
  std::vector<int> evals = {1,2,3,4,1,13};
  std::vector<size_t> erows = {0,2,4,6};
  expect.set_from_vectors(ecols, erows, evals);
  EXPECT_TRUE((a+b) == expect);
}

TEST(OperatorADD, subtraction)
{
  CSR_matrix<int> a(3,3);
  std::vector<size_t> cols = {0,1,2,2};
  std::vector<int> vals = {1,3,4,5};
  std::vector<size_t> rows = {0,1,3,4};
  a.set_from_vectors(cols, rows, vals);
  CSR_matrix<int> b = a;
  b.Val[3] = -5;
  CSR_matrix<int> res = a+b;
  EXPECT_EQ(res.nz, a.nz - 1);
}

TEST(OperatorADD, diff_dimensions)
{
  CSR_matrix m(3,2);
  CSR_matrix k(2,3);
  EXPECT_THROW(m + k, std::invalid_argument);
}

TEST(OperatorMultVec, defaultm)
{
  CSR_matrix<int> m(4,5);
  m.set_from_vectors({1,4,0,2,1,3,4}, {0,2,2,4,7}, {2,3,4,1,5,7,1});
  std::vector<int> v = {1, 2, 3, 4, 5};
  std::vector<int> res = {19,0,7,43};
  EXPECT_TRUE(res == (m*v));
}

TEST(OperatorMultVec, zero_matrix)
{
  CSR_matrix<int> m(2,3,0);
  std::vector<int> v(3,4);
  std::vector<int> null(2,0);
  EXPECT_TRUE(null == (m*v));
}

TEST(OperatorMultVec, diff_dimensions)
{
  CSR_matrix<int> m(10,4);
  std::vector<int> x(2);
  EXPECT_THROW(m*x, std::invalid_argument);
}

TEST(OperatorMultVec, neitral_matrix)
{
  CSR_matrix<int> m(5,5);
  m.set_from_vectors({0,1,2,3,4}, {0,1,2,3,4,5}, {1,1,1,1,1});
  std::vector<int> v = {1,2,3,4,5};
  EXPECT_TRUE(v == (m*v));
}

TEST(OperationConvert, base_work)
{
  CSR_matrix m(4,4);
  m.set_from_vectors({0,1,2,1,2,0,1}, {0,3,5,5,7}, {1,2,3,4,5,4,8});
  CSR_matrix converted = m.from_coo(4, 4, {0,0,0,1,1,3,3}, {0,1,2,1,2,0,1}, {1,2,3,4,5,4,8});
  EXPECT_TRUE(converted == m);
}

TEST(OperationConvert, too_many_elems)
{
  CSR_matrix m(2,2);
  EXPECT_THROW(m.from_coo(2, 2, {0,0,0,1,1}, {0,1,2,0,1}, {1,2,3,4,5}), std::invalid_argument);
}

TEST(OperationConvert, diff_size)
{
  CSR_matrix m(2,2);
  EXPECT_THROW(m.from_coo(2, 2, {0,1,3}, {0,1}, {1,2}), std::invalid_argument);
}

TEST(OperationConvert, wrong_col_index)
{
  CSR_matrix m(2,2);
  EXPECT_THROW(m.from_coo(2, 2, {0,1}, {400,1000}, {1,2}), std::out_of_range);
}

TEST(OperationConvert, wrong_row_index)
{
  CSR_matrix m(2,2);
  EXPECT_THROW(m.from_coo(2, 2, {400,1000}, {0,1}, {1,2}), std::out_of_range);
}

TEST(OperationTranspose, square_matrix)
{
  CSR_matrix<int> m(3, 3);
  m.set_from_vectors({1, 2, 2, 0}, {0, 2, 3, 4}, {1, 1, 2, 1});

  CSR_matrix<int> expected(3, 3);
  expected.set_from_vectors({2, 0, 0, 1}, {0, 1, 2, 4}, {1, 1, 1, 2});

  EXPECT_TRUE(m.transpose() == expected);
}

TEST(OperationTranspose, rectangular_matrix)
{
  CSR_matrix<int> m(2, 3);
  m.set_from_vectors({0, 2, 1}, {0, 2, 3}, {1, 2, 3});
  CSR_matrix<int> expected(3, 2);
  expected.set_from_vectors({0, 1, 0}, {0, 1, 2, 3}, {1, 3, 2});
  CSR_matrix<int> res = m.transpose();
  EXPECT_EQ(res.n_rows, 3);
  EXPECT_EQ(res.n_cols, 2);
  EXPECT_TRUE(res == expected);
}

TEST(OperationTranspose, zero_matrix)
{
  CSR_matrix<double> m(2, 4);
  CSR_matrix<double> res = m.transpose();
  EXPECT_EQ(res.n_rows, 4);
  EXPECT_EQ(res.n_cols, 2);
  EXPECT_EQ(res.nz, 0);
  EXPECT_EQ(res.Val, nullptr);
  EXPECT_EQ(res.Col, nullptr);
}

TEST(OperationTranspose, double_transpose_returns_original)
{
  CSR_matrix<double> m(5, 7);
  m.generate_matrix(3, -10.0, 10.0);
  EXPECT_TRUE(m.transpose().transpose() == m);
}
