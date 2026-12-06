#include "matrix.h"
#include <fstream>
#include <map>
#include <string>
#include <format>

using namespace std;

struct Point {
  int row;
  int col;

  long hash() const { return row * 10'000 + col; }
  bool operator==(const Point &other) const {
    return row == other.row && col == other.col;
  }
  operator string() const {
    return format("( {}, {} )" , row, col);
  }
};

int part1(const string &file) {

  ifstream infile(file);
  auto M = read_matrix<char>(infile);
  infile.close();

  cout << M.ncols() << " : " << M.nrows() << endl;

  cout << (string)M << endl;

  std::map<long, Point> right;
  std::map<long, Point> left;
  std::map<long, Point> down;
  std::map<long, Point> up;

  int ri = 0;
  for (auto row : M.rows()) {

    for (int i = 0; i < row.size(); ++i) {
      if (row[i] != '#') {
        continue;
      }
      for (int j = i+1; j < row.size(); ++j) {
        if (row[j] == '#') {

          Point start{ri, i};
          Point end{ri, j};

          right[start.hash()] = end;
          left[end.hash()] = start;

          // break;
        }
      }
    }

    ri++;
  }

  int ci = 0;
  for (auto col : M.cols()) {

    for (int i = 0; i < col.size(); ++i) {
      if (col[i] != '#') {
        continue;
      }
      for (int j = i+1; j < col.size(); ++j) {
        if (col[j] == '#') {

          Point start{i, ci};
          Point end{j, ci};

          down[start.hash()] = end;
          up[end.hash()] = start;

          // break;
        }
      }
    }

    ci++;
  }

  // iterate over all points and validate squares
  int nsquares = 0;
  for (int i = 0; i < M.nrows(); ++i) {
    for (int j = 0; j < M.ncols(); ++j) {

      if (M[i, j] != '#') {
        continue;
      }

      Point p1{i, j};
      cout << (string)p1 << endl;
      Point next = right[p1.hash()];
      cout << "right: " << (string)next << endl;
      next = down[next.hash()];
      next = left[next.hash()];
      next = up[next.hash()];

      if (next == p1) {
        // gone full circle, or rather fill square


        nsquares++;
      }
    }
  }

  return nsquares;
}

int main() {

  const string input_filename = "test.txt";
  // const string input_filename = "input.txt";

  cout << part1("test2.txt") << endl;
}
