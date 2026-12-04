#include <cstring>
#include <iostream>
#include <iterator>
#include <ranges>
#include <fstream>
#include <map>
using namespace std;


class Seq : public std::ranges::view_interface<Seq> {
public:
  struct iterator;

  iterator begin() const;
  std::unreachable_sentinel_t end() const;
};

struct Seq::iterator {
  using iterator_category = std::input_iterator_tag;
  using value_type = char;
  using difference_type = std::ptrdiff_t;
  using pointer = char *;
  using reference = char;

  constexpr iterator() noexcept = default;

  iterator &operator++() {

    pos++;

    return *this;
  }

  iterator operator++(int) {
    iterator current{*this};
    ++(*this);
    return current;
  }

  value_type operator*() const { return seq[pos % 6]; }

  bool operator==(const iterator &other) const { return pos == other.pos; }

private:
  char seq[6] = {'r', 'o', 'y', 'g', 'b', 'v'};
  long pos = 0;
};

inline Seq::iterator Seq::begin() const { return iterator{}; }
inline std::unreachable_sentinel_t Seq::end() const { return std::unreachable_sentinel; }

int main() {

  // const string input_filename = "test2.txt";
  const string input_filename = "input.txt";
  
  // const char * test_string = "obbvb";
  // const char * test_string = "roygbv";
  // const char * test_string = "vbgyor";
  // const char * test_string = "vvvvvv";

  ifstream infile(input_filename);
  char test_string[10000]{};

  infile.getline(test_string, 10000);
  infile.close();

  long pos = 0;
  long steps = 0;

  auto sequence = Seq{};
  auto it = sequence.begin();

  for(int i=0; i<strlen(test_string);i++){

    it++;
    steps += 1;
    
    while(*it != test_string[i]) {

      cout << test_string[i] << " : " << *it << endl;

      it++;
      steps += 1;
    }

  }

  cout << steps << endl;

  // part 2
  std::map<char, int> buckets;
  for(int i=0; i<strlen(test_string);i++){
    buckets[test_string[i]]++;
  }

  
  char seq_rev[6] = { 'r', 'v', 'b', 'g', 'y', 'o'};
  char seq[6] = {'r', 'o', 'y', 'g', 'b', 'v'};
  // steps = 0;
  // int prev_count = 0;
  // for(int i=0; i<6; ++i) {
  //   char c = seq_rev[i];
  //
  //   if(prev_count != 0) {
  //     steps = 5;
  //   }
  //
  //   steps += buckets[c] * 6;
  //
  //   prev_count = buckets[c];
  //
  // }
  
  char test_string2[100000];

  long index = 0;

  for(int i=0; i<6; ++i) {
    char c = seq_rev[i];
    // char c = seq[i];

    for(int j=0; j<buckets[c]; j++){
      test_string2[index] = c;
      index++;
    }

  }
  cout << test_string2 << endl;

  steps = 0;
  it = sequence.begin();

  for(int i=0; i<strlen(test_string2);i++){

    it++;
    steps += 1;
    
    while(*it != test_string2[i]) {

      cout << test_string2[i] << " : " << *it << endl;

      it++;
      steps += 1;
    }

  }

  cout << steps << endl;

}
