#include "lib/prelude.hpp"
#include "lib/point.hpp"

optional<Point<>> calc(map<int, vector<int>> connections, int cornum, int sidenum) {
    int square = sqrt(connections.size());
    vector<vector<int>> grid((size_t)square, vector<int>(square, 0));
    optional<Point<>> offset{};
    Point<> y2026{};
    for (int y = 0; y < square; y++) {
        for (int x = 0; x < square; x++) {
            int cur_id{-1};
            if (y == 0 && x == 0) {
                cur_id = (connections | v::filter([](auto& kv) { return kv.se.size() == 2; }) | v::drop(cornum)).begin()->first;
            } else if (y == 0 && x == 1) {
                int left_id = grid[y][x - 1];
                cur_id = connections[left_id][sidenum];
            } else if (y == 0) {
                int left_id = grid[y][x - 1];
                cur_id = *r::find_if(connections[left_id], [&](int id) { return connections[id].size() < 4; });
            } else {
                int up_id = grid[y - 1][x];
                cur_id = connections[up_id].back();
            }
            grid[y][x] = cur_id;
            if (y > 0) {
                int up_id = grid[y - 1][x];
                erase(connections[up_id], cur_id);
                erase(connections[cur_id], up_id);
            }
            if (x > 0) {
                int left_id = grid[y][x - 1];
                erase(connections[left_id], cur_id);
                erase(connections[cur_id], left_id);
            }

            optional<Point<>> new_offset;
            if (cur_id == 1)
                new_offset = {47 - y, 30 - x};
            else if (cur_id == 2)
                new_offset = {29 - y, 59 - x};
            else if (cur_id == 3)
                new_offset = {56 - y, 35 - x};
            else if (cur_id == 2026)
                y2026 = {y, x};
            if (new_offset && offset && new_offset != offset)
                return nullopt;
            if (new_offset && !offset)
                offset = new_offset;
        }
    }
    return y2026 + *offset;
}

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

    for (int cornum = 0; cornum < 4; cornum++) {
        for (int sidenum = 0; sidenum < 2; sidenum++) {
            optional<Point<>> ans = calc(connections, cornum, sidenum);
            if (ans) {
                cout << *ans << endl;
                return 0;
            }
        }
    }

    return 1;
}
