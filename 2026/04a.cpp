#include "lib/prelude.hpp"

int calc(const string& barcode) {
    for (int attempt_len{1}; attempt_len <= barcode.length(); attempt_len++) {
	string attempt(attempt_len, '?');
	bool found{true};
	for (int i{0}; i < barcode.length() && found; i++) {
	    if (barcode[i] == '?')
		continue;
	    char &c = attempt[i % attempt_len];
	    if (c == '?')
		c = barcode[i];
	    if (c != barcode[i])
		found = false;
	}
	if (found)
	    return attempt_len;
    }
    return barcode.length();
}

int main(void) {
    string barcode;
    int ans{};
    while (getline(cin, barcode)) {
	ans += calc(barcode);
    }
    cout << ans << endl;
    return 0;
}
