#include <bits/stdc++.h>
using namespace std;

int main(void) {
  string line;
  getline(cin, line);

  string order{"roygbv"};
  const int len = order.length();
  char cur{'r'};
  int travelled{0};

  for (char next : line) {
    int dist = order.find(next) - order.find(cur);
    dist = (dist + len) % len;
    if (!dist) dist = len;
    travelled += dist;
    cur = next;
  }

  cout << travelled << endl;

  return 0;
}
