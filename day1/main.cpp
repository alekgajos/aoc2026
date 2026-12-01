#include <algorithm>
#include <fstream>
#include <iostream>
#include <queue>
#include <ranges>
#include <vector>

#include "util.h"

using namespace std;

vector<int> read_data(const string &input_filename) {

  ifstream infile(input_filename);

  vector<int> data;

  while (!infile.eof()) {
    int x;
    infile >> x;
    data.push_back(x);
  }

  infile.close();

  return data;
}

long rank_three_product(const vector<int> &data, bool top = true) {

  int buckets[1000]{};

  for (auto x : data) {
    buckets[x]++;
  }

  auto indexed =
      std::views::zip(std::views::iota(0, 1000), buckets) |
      std::views::filter([](const auto &t) { return std::get<1>(t) != 0; });

  vector<pair<int, int>> sorted(indexed.begin(), indexed.end());
  if (top) {
    ranges::sort(sorted, ranges::greater{}, &pair<int, int>::second);
  } else {

    ranges::sort(sorted, ranges::less{}, &pair<int, int>::second);
  }

  long product = 1;
  for (auto [idx, count] : (sorted | std::views::take(3))) {
    product *= idx;
  }

  return product;
}

int main() {

  // const string input_filename = "test.txt";
  const string input_filename = "input.txt";

  auto data = read_data(input_filename);

  // std::cout << data << std::endl;

  std::cout << rank_three_product(data, true) << std::endl;
  std::cout << rank_three_product(data, false) << std::endl;
}
