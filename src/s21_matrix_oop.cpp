#include "s21_matrix_oop.h"

// constructors and destructors
// ------------------------------------------------------------------------------------
S21Matrix::S21Matrix() : rows_(0), cols_(0), matrix_(nullptr) {}

S21Matrix::S21Matrix(int rows, int cols) : rows_(rows), cols_(cols) {
  Allocation();
}

S21Matrix::S21Matrix(const S21Matrix& other)
    : rows_(other.rows_), cols_(other.cols_) {
  Allocation();
  for (int i = 0; i < rows_; i++) {
    for (int j = 0; j < cols_; j++) {
      matrix_[i][j] = other.matrix_[i][j];
    }
  }
}

S21Matrix::S21Matrix(S21Matrix&& other)
    : rows_(other.rows_), cols_(other.cols_), matrix_(other.matrix_) {
  other.rows_ = 0;
  other.cols_ = 0;
  other.matrix_ = nullptr;
}

S21Matrix::~S21Matrix() { Deallocation(); }

// ------------------------------------------------------------------------------------

// methods
// ------------------------------------------------------------------------------------
void S21Matrix::Allocation() {
  matrix_ = new double*[rows_]();
  for (int i = 0; i < rows_; i++) {
    matrix_[i] = new double[cols_]();
  }
}

void S21Matrix::Deallocation() {
  if (matrix_ != nullptr) {
    for (int i = 0; i < rows_; i++) {
      if (matrix_[i] != nullptr) {
        delete[] matrix_[i];
      }
    }
    delete[] matrix_;
  }
  rows_ = 0;
  cols_ = 0;
  matrix_ = nullptr;
}
bool S21Matrix::IsValid() const {
  return matrix_ != nullptr && rows_ > 0 && cols_ > 0;
}

void S21Matrix::CalculateMinor(int row, int col, S21Matrix& res) const {
  for (int i = 0; i < rows_; i++) {
    for (int j = 0; j < cols_; j++) {
      if (i != row && j != col) {
        res(i - (i > row ? 1 : 0), j - (j > col ? 1 : 0)) = matrix_[i][j];
      }
    }
  }
}

bool S21Matrix::EqMatrix(const S21Matrix& other) {
  bool res = true;
  if (!IsValid() || !other.IsValid()) {
    throw std::invalid_argument(
        "Incorrect input, no memory allocated for some matrix");
  } else if (rows_ != other.rows_ || cols_ != other.cols_) {
    res = false;
  } else {
    for (int i = 0; i < rows_ && res; i++) {
      for (int j = 0; j < cols_ && res; j++) {
        if (fabs((matrix_[i][j]) - (other.matrix_[i][j])) >= 1e-7) {
          res = false;
        }
      }
    }
  }
  return res;
}

void S21Matrix::SumMatrix(const S21Matrix& other) {
  if (!IsValid() || !other.IsValid()) {
    throw std::invalid_argument(
        "Incorrect input, no memory allocated for some matrix");
  } else if (rows_ != other.rows_ || cols_ != other.cols_) {
    throw std::out_of_range(
        "Incorrect input, matrices should have the same size");
  } else {
    for (int i = 0; i < rows_; i++) {
      for (int j = 0; j < cols_; j++) {
        matrix_[i][j] += other.matrix_[i][j];
      }
    }
  }
}

void S21Matrix::SubMatrix(const S21Matrix& other) {
  if (!IsValid() || !other.IsValid()) {
    throw std::invalid_argument(
        "Incorrect input, no memory allocated for some matrix");
  } else if (rows_ != other.rows_ || cols_ != other.cols_) {
    throw std::out_of_range(
        "Incorrect input, matrices should have the same size");
  } else {
    for (int i = 0; i < rows_; i++) {
      for (int j = 0; j < cols_; j++) {
        matrix_[i][j] -= other.matrix_[i][j];
      }
    }
  }
}

void S21Matrix::MulNumber(const double num) {
  if (!IsValid() || std::isnan(num)) {
    throw std::invalid_argument(
        "Incorrect input, no memory allocated for some matrix");
  } else {
    for (int i = 0; i < rows_; i++) {
      for (int j = 0; j < cols_; j++) {
        matrix_[i][j] *= num;
      }
    }
  }
}

void S21Matrix::MulMatrix(const S21Matrix& other) {
  if (!IsValid() || !other.IsValid()) {
    throw std::invalid_argument(
        "Incorrect input, no memory allocated for some matrix");
  } else if (cols_ != other.rows_) {
    throw std::out_of_range(
        "Incorrect input, matrices should have the same size");
  } else {
    S21Matrix res(rows_, other.cols_);
    for (int i = 0; i < rows_; i++) {
      for (int j = 0; j < other.cols_; j++) {
        for (int k = 0; k < cols_; k++) {
          res.matrix_[i][j] += matrix_[i][k] * other.matrix_[k][j];
        }
      }
    }
    *this = res;
  }
}

S21Matrix S21Matrix::Transpose() {
  if (!IsValid()) {
    throw std::invalid_argument(
        "Incorrect input, no memory allocated for some matrix");
  }
  S21Matrix res(cols_, rows_);
  for (int i = 0; i < rows_; i++) {
    for (int j = 0; j < cols_; j++) {
      res.matrix_[j][i] = matrix_[i][j];
    }
  }
  return res;
}

S21Matrix S21Matrix::CalcComplements() {
  if (!IsValid()) {
    throw std::invalid_argument(
        "Incorrect input, no memory allocated for some matrix");
  } else if (rows_ != cols_) {
    throw std::invalid_argument("Incorrect input, the matrix is not square");
  }
  S21Matrix res(rows_, cols_);
  for (int i = 0; i < rows_; i++) {
    for (int j = 0; j < cols_; j++) {
      S21Matrix minor(rows_ - 1, cols_ - 1);
      CalculateMinor(i, j, minor);
      double res_determinant = minor.Determinant();
      res(i, j) = pow(-1, i + j) * res_determinant;
    }
  }
  return res;
}

double S21Matrix::Determinant() {
  if (!IsValid()) {
    throw std::invalid_argument(
        "Incorrect input, no memory allocated for some matrix");
  } else if (rows_ != cols_) {
    throw std::invalid_argument("Incorrect input, the matrix is not square");
  }
  double res = 0.0;
  S21Matrix minor(rows_ - 1, cols_ - 1);
  if (rows_ == 1) {
    res = matrix_[0][0];
  } else if (rows_ == 2) {
    res = matrix_[0][0] * matrix_[1][1] - matrix_[0][1] * matrix_[1][0];
  } else {
    for (int i = 0; i < rows_; i++) {
      CalculateMinor(i, 0, minor);
      res += pow(-1, i) * matrix_[i][0] * minor.Determinant();
    }
  }
  return res;
}

S21Matrix S21Matrix::InverseMatrix() {
  if (!IsValid()) {
    throw std::invalid_argument(
        "Incorrect input, no memory allocated for some matrix");
  } else if (rows_ != cols_) {
    throw std::invalid_argument("Incorrect input, the matrix is not square");
  }

  double res_determinant = Determinant();
  if (fabs(res_determinant) < 1e-7) {
    throw std::invalid_argument(
        "Incorrect input, the determinant of the matrix is 0");
  }
  S21Matrix complements = CalcComplements();
  S21Matrix res = complements.Transpose();
  res.MulNumber(1 / res_determinant);
  return res;
}
// ------------------------------------------------------------------------------------

// operators
// ------------------------------------------------------------------------------------

S21Matrix S21Matrix::operator+(const S21Matrix& other) {
  S21Matrix res(*this);
  res.SumMatrix(other);
  return res;
}

S21Matrix S21Matrix::operator-(const S21Matrix& other) {
  S21Matrix res(*this);
  res.SubMatrix(other);
  return res;
}

S21Matrix S21Matrix::operator*(const S21Matrix& other) {
  S21Matrix res(*this);
  res.MulMatrix(other);
  return res;
}

S21Matrix S21Matrix::operator*(const double num) {
  S21Matrix res(*this);
  res.MulNumber(num);
  return res;
}

bool S21Matrix::operator==(const S21Matrix& other) { return EqMatrix(other); }

S21Matrix& S21Matrix::operator=(const S21Matrix& other) {
  if (matrix_ != nullptr) {
    for (int i = 0; i < rows_; i++) {
      delete[] matrix_[i];
    }
    delete[] matrix_;
  }

  rows_ = other.rows_;
  cols_ = other.cols_;

  Allocation();

  for (int i = 0; i < other.rows_; i++) {
    for (int j = 0; j < other.cols_; j++) {
      matrix_[i][j] = other.matrix_[i][j];
    }
  }
  return *this;
}

S21Matrix& S21Matrix::operator+=(const S21Matrix& other) {
  SumMatrix(other);
  return *this;
}

S21Matrix& S21Matrix::operator-=(const S21Matrix& other) {
  SubMatrix(other);
  return *this;
}

S21Matrix& S21Matrix::operator*=(const S21Matrix& other) {
  MulMatrix(other);
  return *this;
}

S21Matrix& S21Matrix::operator*=(const double num) {
  MulNumber(num);
  return *this;
}

double& S21Matrix::operator()(int rows, int cols) {
  if ((0 > rows) || (rows >= rows_) || (0 > cols) || (cols >= cols_)) {
    throw std::out_of_range(
        "Incorrect input, index cannot be outside the matrix");
  }
  return matrix_[rows][cols];
}

// ------------------------------------------------------------------------------------