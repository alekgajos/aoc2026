#include <array>
#include <cstring>
#include <iostream>
#include <mdspan>
#include <sstream>
#include <vector>

#define MAXLL 256

using namespace std;

template <typename T> class Matrix {

public:
  Matrix(int nrows_p, int ncols_p, std::vector<T> &p_data)
      : nrows_(nrows_p), ncols_(ncols_p), data_(std::move(p_data)) {}
  Matrix(int nrows_p, int ncols_p, std::vector<T> &&p_data)
      : nrows_(nrows_p), ncols_(ncols_p), data_(std::move(p_data)) {}

  operator string() const {
    stringstream ss;

    auto span = mdspan(data_.data(), nrows_, ncols_);

    for (int row = 0; row < nrows_; row++) {
      for (int col = 0; col < ncols_; col++) {

        ss << span[row, col];
      }
      ss << std::endl;
    }

    return ss.str();
  }

  int nrows() const { return nrows_; }
  int ncols() const { return ncols_; }

private:
  std::vector<T> data_;
  int nrows_;
  int ncols_;
};

template <typename T> Matrix<T> read_matrix(std::istream &is) {

  std::vector<T> data;
  std::array<T, MAXLL> line{};

  int line_length = 0;
  int row_count = 0;

  while (true) {
    is.getline(line.data(), MAXLL);
    if (!is) {
      break;
    }
    int len = static_cast<int>(std::strlen(line.data()));
    if (line_length > 0 && len != line_length) {
      break;
    }
    line_length = len;
    row_count++;
    data.insert(data.end(), line.begin(), line.begin() + len);
  }

  return Matrix(row_count, line_length, data);
}
