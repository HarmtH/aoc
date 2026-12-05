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

    while (true) {
        auto new_numbers{numbers};
        auto checksert = [&new_numbers](auto str) {
            if (str.length() <= 4)
                new_numbers.insert(std::move(str));
        };
        for (auto& num: numbers) {
            if (has_bksp && num.length() > 1)
                checksert(num.substr(0, num.length() - 1));
            if (has_oct)
                checksert(format("{:o}", stoi(num)));
            for (char append : appends)
                if (num == "0")
                    checksert(""s + append);
                else
                    checksert(num + append);
            for (int mult : mults)
                checksert(format("{:d}", stoi(num) * mult));
            for (int div : divs)
                checksert(format("{:d}", stoi(num) / div));
            for (auto [from, to] : subs) {
                auto tmp{num};
                replace(tmp.begin(), tmp.end(), from, to);
                checksert(tmp);
            }
        }
        if (new_numbers.size() == numbers.size())
            break;
        numbers = std::move(new_numbers);
    }

    int ans{};
    for (auto& num : numbers) {
        ans += stoi(num);
    }
    cout << ans << endl;
    return 0;
}
