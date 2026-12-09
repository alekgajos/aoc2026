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

int part1(const string &file_path) {

  auto data = load(file_path);

  long count = 0;

  for (auto &s : data) {

    for (int pattern_length = 1; pattern_length <= s.length();
         ++pattern_length) {

      auto sub = s.substr(0, pattern_length);

      int index = pattern_length;
      bool matched = true;
      while (index < s.length()) {

        for (int j = 0; j < pattern_length && index+j < s.length(); j++) {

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

      if(matched) {
        // cout << "Matching sub: " << sub << endl;
        count += sub.length();
        break;
      }


    } // end loop over pattern lengths

  } // end loop over lines

  return count;
}

int main() {

  cout << part1("test.txt") << endl;
  cout << part1("input.txt") << endl;

  // cout << part2("test7.txt") << endl;
  // cout << part2("input.txt") << endl;
}

/*

  Can remove any ? from the END as they change nothing.

  Can we remove the ? from the BEGINNING?
  -> NO

rgbrgbrgbr
?rv
o??v???y
??bg?v
??b???
<empty> - when empty after removing the end, needs just 1 character

maybe find the longest subsequence without '?'

 */
