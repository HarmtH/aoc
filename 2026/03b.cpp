#include "lib/prelude.hpp"
#include "lib/point.hpp"

int main(void) {
    string line;
    vector<string> grid;
    while (getline(cin, line)) {
        grid.eb(line);
    }

    int squares{0};
    for (Point p{}; p.is_valid_on(grid); p = Point{p.y + 1, 0}) {
        for (; p.is_valid_on(grid); p += Point{0, 1}) {
            if (p.value_on(grid).value() != '#') continue;
            for (Point dp{1, 0}; (p + dp).is_valid_on(grid); dp = Point{dp.y + 1, 0}) {
                for (; (p + dp).is_valid_on(grid); dp += Point{0, 1}) {
                    if (((p + dp).value_on(grid).value_or('!') == '#')
                            && ((p + dp * 'R').value_on(grid).value_or('!') == '#')
                            && ((p + dp + dp * 'R').value_on(grid).value_or('!') == '#'))
                        squares++;
                }
            }
        }
    }

    cout << squares << endl;
    return 0;
}
