#include <bits/stdc++.h>
using namespace std;

int main(void) {
  string line;
  getline(cin, line);

  string order{"roygbv"};
  const int len = order.length();
  char pos{'r'};
  int travelled{0};

  multiset<char> instrucs{line.begin(), line.end()};

  while (instrucs.size()) {
    travelled += len;
    while (instrucs.extract(pos).empty()) {
      pos = order[(order.find(pos) + len - 1) % len];
      travelled--;
    }
  }

  cout << travelled << endl;

  return 0;
}
