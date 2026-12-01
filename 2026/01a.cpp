#include "lib/prelude.hpp"

int main(void) {
    map<int, int> counts;
    string line;
    while (getline(cin, line)) {
        counts[stoi(line)]++;
    }
    multimap<int, int, greater<>> revcounts;
    for (auto [x,y] : counts) {
        revcounts.insert({y, x});
    }
    cout << r::fold_left(revcounts | v::values | v::take(3), 1, multiplies<int>()) << endl;
    return 0;
}
