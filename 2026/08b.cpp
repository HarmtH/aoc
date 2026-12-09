#include "lib/prelude.hpp"

long pos2index(long len, long pos) {
    return ceil((sqrt(9 - 8 * (len - pos)) - 3) / 2);
}

long index2pos(long len, long index) {
    return len + (index * (index + 3)) / 2;
}

long prev_pos(long len, long pos) {
    long index = pos2index(len, pos);
    return index + index2pos(len, index) - pos;
}

char solve(string& seed, long pos) {
    if (pos < seed.length())
        return seed[pos];
    return solve(seed, prev_pos(seed.length(), pos));
}

int main(void) {
    string tok, seed;
    long start, length;
    cin >> tok >> seed >> tok >> tok >> start >> tok >> tok >> length;
    start += 100000000000000L;

    for (long i{start}; i < start + length; i++) {
        cout << solve(seed, i - 1);
    }
    cout << endl;

    return 0;
}
