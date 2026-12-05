#include "lib/prelude.hpp"

int main(void) {
    string op;
    set<string> numbers{{"0"}};
    bool has_oct{false}, has_bksp{false};
    vector<char> appends{};
    vector<int> mults{}, divs{};
    vector<pair<char, char>> subs{};

    while (cin >> op) {
        if (op == "[oct]")
            has_oct = true;
        else if (op == "[bksp]")
            has_bksp = true;
        else if (op[1] == '*')
            mults.pb(op[2] - '0');
        else if (op[1] == '/')
            divs.pb(op[2] - '0');
        else if (op[2] == '-')
            subs.pb({op[1], op[4]});
        else
            appends.pb(op[1]);
    }

    for (int i{0}; i < 3; i++) {
        auto new_numbers{numbers};
        for (auto& num: numbers) {
            if (has_bksp && num.length() > 1)
                new_numbers.insert(num.substr(0, num.length() - 1));
            if (has_oct)
                new_numbers.insert(format("{:o}", stoi(num)));
            for (char append : appends)
                if (num == "0")
                    new_numbers.insert(""s + append);
                else
                    new_numbers.insert(num + append);
            for (int mult : mults)
                new_numbers.insert(format("{:d}", stoi(num) * mult));
            for (int div : divs)
                new_numbers.insert(format("{:d}", stoi(num) / div));
            for (auto [from, to] : subs) {
                auto tmp{num};
                replace(tmp.begin(), tmp.end(), from, to);
                new_numbers.insert(tmp);
            }
        }
        numbers = std::move(new_numbers);
    }

    int ans{};
    for (auto& num : numbers) {
        ans += stoi(num);
    }
    cout << ans << endl;
    return 0;
}
