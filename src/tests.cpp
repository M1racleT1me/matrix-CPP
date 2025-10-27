#include <gtest/gtest.h>

#include "s21_matrix_oop.h"

TEST(S21MatrixTest, Valid) {
  S21Matrix matrix(2, 2);
  EXPECT_TRUE(matrix.IsValid());

  S21Matrix invalidMatrix;
  EXPECT_FALSE(invalidMatrix.IsValid());
}

TEST(S21MatrixTest, EqMatrix) {
  S21Matrix matrix1(2, 2);
  S21Matrix matrix2(2, 2);
  S21Matrix expected(2, 2);

  matrix1(0, 0) = 1;
  matrix1(0, 1) = 2;
  matrix1(1, 0) = 3;
  matrix1(1, 1) = 4;

  matrix2(0, 0) = 5;
  matrix2(0, 1) = 6;
  matrix2(1, 0) = 7;
  matrix2(1, 1) = 8;

  expected(0, 0) = 6;
  expected(0, 1) = 8;
  expected(1, 0) = 10;
  expected(1, 1) = 12;

  S21Matrix result = matrix1 + matrix2;

  ASSERT_TRUE(result.EqMatrix(expected));

  expected(0, 0) = 6;
  expected(0, 1) = 8;
  expected(1, 0) = 15;
  expected(1, 1) = 9;

  ASSERT_FALSE(result.EqMatrix(expected));
}

TEST(S21MatrixTest, SumMatrix) {
  S21Matrix matrix1(2, 2);
  S21Matrix matrix2(2, 2);
  S21Matrix expected_sum(2, 2);
  S21Matrix result(2, 2);
  matrix1(0, 0) = 1;
  matrix1(0, 1) = 2;
  matrix1(1, 0) = 3;
  matrix1(1, 1) = 4;

  matrix2(0, 0) = 5;
  matrix2(0, 1) = 6;
  matrix2(1, 0) = 7;
  matrix2(1, 1) = 8;

  expected_sum(0, 0) = 6;
  expected_sum(0, 1) = 8;
  expected_sum(1, 0) = 10;
  expected_sum(1, 1) = 12;

  matrix1.SumMatrix(matrix2);
  result = matrix1;
  for (int i = 0; i < 2; ++i) {
    for (int j = 0; j < 2; ++j) {
      EXPECT_DOUBLE_EQ(result(i, j), expected_sum(i, j));
    }
  }
  S21Matrix matrix3(3, 3);
  EXPECT_THROW(matrix1.SumMatrix(matrix3), std::out_of_range);
  S21Matrix matrix4(0, 0);
  EXPECT_THROW(matrix1.SumMatrix(matrix4), std::invalid_argument);
}

TEST(S21MatrixTest, SubMatrix) {
  S21Matrix matrix1(2, 2);
  S21Matrix matrix2(2, 2);
  S21Matrix expected_sum(2, 2);
  S21Matrix result(2, 2);
  matrix1(0, 0) = 8;
  matrix1(0, 1) = 8;
  matrix1(1, 0) = 8;
  matrix1(1, 1) = 8;

  matrix2(0, 0) = 2;
  matrix2(0, 1) = 3;
  matrix2(1, 0) = 4;
  matrix2(1, 1) = 5;

  expected_sum(0, 0) = 6;
  expected_sum(0, 1) = 5;
  expected_sum(1, 0) = 4;
  expected_sum(1, 1) = 3;

  matrix1.SubMatrix(matrix2);
  result = matrix1;
  for (int i = 0; i < 2; ++i) {
    for (int j = 0; j < 2; ++j) {
      EXPECT_DOUBLE_EQ(result(i, j), expected_sum(i, j));
    }
  }
  S21Matrix matrix3(3, 3);
  EXPECT_THROW(matrix1.SubMatrix(matrix3), std::out_of_range);
  S21Matrix matrix4(0, 0);
  EXPECT_THROW(matrix1.SubMatrix(matrix4), std::invalid_argument);
}

TEST(S21MatrixTest, MulNumber) {
  S21Matrix matrix1(2, 2);
  S21Matrix matrix2(2, 2);
  S21Matrix expected_res(2, 2);
  S21Matrix result(2, 2);
  matrix1(0, 0) = 4;
  matrix1(0, 1) = 7;
  matrix1(1, 0) = 1;
  matrix1(1, 1) = 3.5;

  expected_res(0, 0) = 16;
  expected_res(0, 1) = 28;
  expected_res(1, 0) = 4;
  expected_res(1, 1) = 14;

  matrix1.MulNumber(4);
  result = matrix1;
  for (int i = 0; i < 2; ++i) {
    for (int j = 0; j < 2; ++j) {
      EXPECT_DOUBLE_EQ(result(i, j), expected_res(i, j));
    }
  }

  matrix1.MulNumber(0);
  result = matrix1;
  for (int i = 0; i < 2; ++i) {
    for (int j = 0; j < 2; ++j) {
      EXPECT_DOUBLE_EQ(result(i, j), 0);
    }
  }

  S21Matrix matrix4(0, 0);
  EXPECT_THROW(matrix1.SubMatrix(matrix4), std::invalid_argument);
}

TEST(S21MatrixTest, MulMatrix) {
  S21Matrix matrix1(2, 2);
  S21Matrix matrix2(2, 2);
  S21Matrix expected_sum(2, 2);
  S21Matrix result(2, 2);
  matrix1(0, 0) = 1;
  matrix1(0, 1) = 2;
  matrix1(1, 0) = 3;
  matrix1(1, 1) = 4;

  matrix2(0, 0) = 5;
  matrix2(0, 1) = 6;
  matrix2(1, 0) = 7;
  matrix2(1, 1) = 8;

  expected_sum(0, 0) = 19;
  expected_sum(0, 1) = 22;
  expected_sum(1, 0) = 43;
  expected_sum(1, 1) = 50;

  matrix1.MulMatrix(matrix2);
  result = matrix1;
  for (int i = 0; i < 2; ++i) {
    for (int j = 0; j < 2; ++j) {
      EXPECT_DOUBLE_EQ(result(i, j), expected_sum(i, j));
    }
  }

  S21Matrix matrix3(3, 3);
  EXPECT_THROW(matrix1.MulMatrix(matrix3), std::out_of_range);
  S21Matrix matrix4(0, 0);
  EXPECT_THROW(matrix1.MulMatrix(matrix4), std::invalid_argument);
}

TEST(S21MatrixTest, Transpose) {
  S21Matrix square_matrix(3, 3);
  square_matrix(0, 0) = 1;
  square_matrix(0, 1) = 2;
  square_matrix(0, 2) = 3;
  square_matrix(1, 0) = 4;
  square_matrix(1, 1) = 5;
  square_matrix(1, 2) = 6;
  square_matrix(2, 0) = 7;
  square_matrix(2, 1) = 8;
  square_matrix(2, 2) = 9;

  S21Matrix transposed = square_matrix.Transpose();

  EXPECT_EQ(transposed(0, 0), 1);
  EXPECT_EQ(transposed(0, 1), 4);
  EXPECT_EQ(transposed(0, 2), 7);
  EXPECT_EQ(transposed(1, 0), 2);
  EXPECT_EQ(transposed(1, 1), 5);
  EXPECT_EQ(transposed(1, 2), 8);
  EXPECT_EQ(transposed(2, 0), 3);
  EXPECT_EQ(transposed(2, 1), 6);
  EXPECT_EQ(transposed(2, 2), 9);

  S21Matrix matrix(2, 3);
  matrix(0, 0) = 1;
  matrix(0, 1) = 2;
  matrix(0, 2) = 3;
  matrix(1, 0) = 4;
  matrix(1, 1) = 5;
  matrix(1, 2) = 6;

  S21Matrix res = matrix.Transpose();

  EXPECT_EQ(res(0, 0), 1);
  EXPECT_EQ(res(0, 1), 4);
  EXPECT_EQ(res(1, 0), 2);
  EXPECT_EQ(res(1, 1), 5);
  EXPECT_EQ(res(2, 0), 3);
  EXPECT_EQ(res(2, 1), 6);
}

TEST(S21MatrixTest, CalcComplements) {
  S21Matrix matrix(3, 3);
  matrix(0, 0) = 1;
  matrix(0, 1) = 7;
  matrix(0, 2) = 2;
  matrix(1, 0) = 7;
  matrix(1, 1) = -5;
  matrix(1, 2) = -1;
  matrix(2, 0) = 8;
  matrix(2, 1) = 1;
  matrix(2, 2) = 7;

  S21Matrix complements = matrix.CalcComplements();

  EXPECT_EQ(complements(0, 0), -34);
  EXPECT_EQ(complements(0, 1), -57);
  EXPECT_EQ(complements(0, 2), 47);
  EXPECT_EQ(complements(1, 0), -47);
  EXPECT_EQ(complements(1, 1), -9);
  EXPECT_EQ(complements(1, 2), 55);
  EXPECT_EQ(complements(2, 0), 3);
  EXPECT_EQ(complements(2, 1), 15);
  EXPECT_EQ(complements(2, 2), -54);

  S21Matrix sec_matrix(3, 3);
  sec_matrix(0, 0) = 7;
  sec_matrix(0, 1) = 7;
  sec_matrix(0, 2) = 2;
  sec_matrix(1, 0) = 7;
  sec_matrix(1, 1) = -9;
  sec_matrix(1, 2) = -1;
  sec_matrix(2, 0) = 0;
  sec_matrix(2, 1) = 1;
  sec_matrix(2, 2) = 9;
  S21Matrix sec_complements = sec_matrix.CalcComplements();

  EXPECT_EQ(sec_complements(0, 0), -80);
  EXPECT_EQ(sec_complements(0, 1), -63);
  EXPECT_EQ(sec_complements(0, 2), 7);
  EXPECT_EQ(sec_complements(1, 0), -61);
  EXPECT_EQ(sec_complements(1, 1), 63);
  EXPECT_EQ(sec_complements(1, 2), -7);
  EXPECT_EQ(sec_complements(2, 0), 11);
  EXPECT_EQ(sec_complements(2, 1), 21);
  EXPECT_EQ(sec_complements(2, 2), -112);

  S21Matrix err_matrix(3, 5);
  EXPECT_THROW(err_matrix.CalcComplements(), std::invalid_argument);
}

TEST(S21MatrixTest, Determinant) {
  S21Matrix matrix(3, 3);
  double res = 0.0;

  matrix(0, 0) = 7;
  matrix(0, 1) = 7;
  matrix(0, 2) = 2;
  matrix(1, 0) = 7;
  matrix(1, 1) = -9;
  matrix(1, 2) = -1;
  matrix(2, 0) = 0;
  matrix(2, 1) = 1;
  matrix(2, 2) = 9;
  res = matrix.Determinant();
  EXPECT_EQ(res, -987);

  S21Matrix matrix2(3, 5);
  EXPECT_THROW(matrix2.Determinant(), std::invalid_argument);
}

TEST(S21MatrixTest, InverseMatrix) {
  S21Matrix matrix(2, 2);
  matrix(0, 0) = 4;
  matrix(0, 1) = 7;
  matrix(1, 0) = 2;
  matrix(1, 1) = 6;

  S21Matrix inverse = matrix.InverseMatrix();

  EXPECT_NEAR(inverse(0, 0), 0.6, 1e-9);
  EXPECT_NEAR(inverse(0, 1), -0.7, 1e-9);
  EXPECT_NEAR(inverse(1, 0), -0.2, 1e-9);
  EXPECT_NEAR(inverse(1, 1), 0.4, 1e-9);

  S21Matrix matrix3x3(3, 3);
  matrix3x3(0, 0) = 1;
  matrix3x3(0, 1) = 2;
  matrix3x3(0, 2) = 3;
  matrix3x3(1, 0) = 0;
  matrix3x3(1, 1) = 1;
  matrix3x3(1, 2) = 4;
  matrix3x3(2, 0) = 5;
  matrix3x3(2, 1) = 6;
  matrix3x3(2, 2) = 0;

  S21Matrix inverse3x3 = matrix3x3.InverseMatrix();

  EXPECT_NEAR(inverse3x3(0, 0), -24, 1e-9);
  EXPECT_NEAR(inverse3x3(0, 1), 18, 1e-9);
  EXPECT_NEAR(inverse3x3(0, 2), 5, 1e-9);
  EXPECT_NEAR(inverse3x3(1, 0), 20, 1e-9);
  EXPECT_NEAR(inverse3x3(1, 1), -15, 1e-9);
  EXPECT_NEAR(inverse3x3(1, 2), -4, 1e-9);
  EXPECT_NEAR(inverse3x3(2, 0), -5, 1e-9);
  EXPECT_NEAR(inverse3x3(2, 1), 4, 1e-9);
  EXPECT_NEAR(inverse3x3(2, 2), 1, 1e-9);

  S21Matrix zero_det_m(2, 2);
  zero_det_m(0, 0) = 1;
  zero_det_m(0, 1) = 2;
  zero_det_m(1, 0) = 2;
  zero_det_m(1, 1) = 4;

  EXPECT_THROW(zero_det_m.InverseMatrix(), std::invalid_argument);
}