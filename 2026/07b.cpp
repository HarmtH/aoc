#include "lib/prelude.hpp"
#include "lib/point.hpp"

int main(void) {
    map<string, int> loc2pos{};
    auto setelem = [&loc2pos](vector<double>& row, string& loc, double val) {
        auto [it_loc, _] = loc2pos.insert({loc, loc2pos.size()});
        row.resize(loc2pos.size());
        row[it_loc->se] = val;
    };
    vector<vector<double>> A{};
    vector<Point<double>> b{};

    string line;
    while (getline(cin, line)) {
        auto& row = A.eb();
        auto& p = b.eb();
        stringstream ss{line};
        string tok;
        char _c;
        ss >> tok;
        setelem(row, tok, 1);
        ss >> tok >> tok;

        if (tok == "at") {
            ss >> p.y >> _c >> p.x;
        } else if (tok == "between") {
            ss >> tok;
            setelem(row, tok, -0.5);
            ss >> tok >> tok;
            setelem(row, tok, -0.5);
        } else {
            stringstream coords{tok};
            coords >> p.y >> _c >> p.x;
            ss >> tok >> tok;
            setelem(row, tok, -1);
        }
    }

    for (auto& row : A) {
        row.resize(loc2pos.size());
        swap(row[loc2pos["X"]], row.back());
    }


    for (size_t col = 0, pivot_row = 0; col < loc2pos.size() && pivot_row < A.size(); ++col) {
        size_t best = pivot_row;

        for (size_t row = pivot_row + 1; row < A.size(); ++row) {
            if (abs(A[row][col]) > abs(A[best][col])) {
                best = row;
            }
        }

        if (!abs(A[best][col])) continue;

        swap(A[pivot_row], A[best]);
        swap(b[pivot_row], b[best]);

        for (size_t row = pivot_row + 1; row < A.size(); ++row) {
            const double factor = A[row][col] / A[pivot_row][col];;

            for (size_t j = col; j < loc2pos.size(); ++j) {
                A[row][j] -= A[pivot_row][j] * factor;
            }

            b[row] -= b[pivot_row] * factor;
        }

        ++pivot_row;
    }

    for (size_t row = A.size(); row-- > 0;) {
        if (A[row].back()) {
            cout << b[row] / A[row].back() << endl;
            break;
        }
    }

    return 0;
}
