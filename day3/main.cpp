#include "matrix.h"
#include <format>
#include <fstream>
#include <string>

using namespace std;

struct Point {
  int row;
  int col;

  long hash() const { return row * 10'000 + col; }
  bool operator==(const Point &other) const {
    return row == other.row && col == other.col;
  }
  operator string() const { return format("( {}, {} )", row, col); }
};

int part1(const string &file) {

  ifstream infile(file);
  auto M = read_matrix<char>(infile);
  infile.close();

  int nsquares = 0;

  for (int i = 0; i < M.nrows(); ++i) {
    for (int j = 0; j < M.ncols(); ++j) {

      if (M[i, j] != '#') {
        continue;
      }

      int step = 1;
      while (i + step < M.nrows() && j + step < M.ncols()) {
        Point end{i + step, j + step};
        if (M[i + step, j + step] == '#') {
          if (M[i, j + step] == '#') {
            if (M[i + step, j] == '#') {
              nsquares++;
            }
          }
        }
        step++;
      }
    }
  }

  return nsquares;
}

bool is_within(const Matrix<char> &M, const Point &p) {

  if (p.row < 0 || p.row >= M.nrows()) {
    return false;
  }
  if (p.col < 0 || p.col >= M.ncols()) {
    return false;
  }

  return true;
}

int part2(const string &file) {

  ifstream infile(file);
  auto M = read_matrix<char>(infile);
  infile.close();

  int nsquares = 0;

  for (int i = 0; i < M.nrows(); ++i) {
    for (int j = 0; j < M.ncols(); ++j) {

      if (M[i, j] != '#') {
        continue;
      }

      // consider the entire quadrant
      int colstep = 0;
      int rowstep = 1;

      for (int rowstep = i; rowstep >= 0; --rowstep) {
        for (int colstep = j + 1; colstep < M.ncols(); ++colstep) {

          if (M[rowstep, colstep] != '#') {
            continue;
          }

          int row_shift = rowstep - i;
          int col_shift = colstep - j;

          Point second{rowstep, colstep};
          if (!is_within(M, second) || M[second.row, second.col] != '#') {
            continue;
          }

          Point third{second.row + col_shift, second.col - row_shift};
          if (!is_within(M, third) || M[third.row, third.col] != '#') {
            continue;
          }

          Point fourth{third.row - row_shift, third.col - col_shift};
          if (!is_within(M, fourth) || M[fourth.row, fourth.col] != '#') {
            continue;
          }

          nsquares++;
        }
      }
    }
  }

  return nsquares;
}

int main() {

  // const string input_filename = "test.txt";
  // const string input_filename = "input.txt";

  // cout << part1("test2.txt") << endl;
  cout << part1("input.txt") << endl;

  // cout << part2("test7.txt") << endl;
  cout << part2("input.txt") << endl;
}
