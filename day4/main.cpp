#include <fstream>
#include <iostream>
#include <vector>

using namespace std;

vector<string> load(const string &file_path) {

  ifstream infile(file_path);
  vector<string> data;
  char buffer[1000];

  while (!infile.eof()) {
    infile.getline(buffer, 1000);
    data.push_back(string(buffer));
  }

  long count = 0;

  infile.close();
  return data;
}

int solve(const string &file_path, bool part2 = false) {

  auto data = load(file_path);

  if (part2) {
    string total = "";
    for (const string &s : data) {
      total += s;
    }

    data = vector{total};
  }

  long count = 0;

  for (auto &s : data) {

    for (int pattern_length = 1; pattern_length <= s.length();
         ++pattern_length) {

      auto sub = s.substr(0, pattern_length);

      int index = pattern_length;
      bool matched = true;
      while (index < s.length()) {

        for (int j = 0; j < pattern_length && index + j < s.length(); j++) {

          if (sub[j] == '?' &&
              s[index + j] != '?') { // replace blank with the required char
            sub[j] = s[index + j];
          }

          if (s[index + j] != '?' && sub[j] != s[index + j]) {
            matched = false;
            break;
          }
        }
        if (!matched) {
          break;
        }
        index += pattern_length;
      }

      if (matched) {
        count += sub.length();
        break;
      }

    } // end loop over pattern lengths

  } // end loop over lines

  return count;
}

int main() {

  cout << solve("test.txt") << endl;
  cout << solve("input.txt") << endl;
  cout << solve("test2.txt", true) << endl;
  cout << solve("input.txt", true) << endl;
}
