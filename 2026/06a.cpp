#include "lib/prelude.hpp"
#include "lib/prettyprint.hpp"

int main(void) {
    map<int, vector<int>> connections{};
    string line;
    while (getline(cin, line)) {
        int l, r;
        char _;
        stringstream ss{line};
        ss >> l >> _;
        do {
            ss >> r;
            connections[l].eb(r);
            connections[r].eb(l);
        } while (ss >> _);
    }

    vector<vector<int>> rings;
    while (connections.size()) {
        auto& ring = rings.eb();
        for (auto& [l, rs]: connections) {
            if (rs.size() != 4)
                ring.eb(l);
        }
        for (int l : ring) {
            for (int r : connections[l])
                erase(connections[r], l);
            connections.erase(l);
        }
    }

    cout << rings.back().front()  << endl;
    return 0;
}
