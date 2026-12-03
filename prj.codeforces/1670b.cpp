
#include <iostream>
#include <string>
#include <algorithm>

int main() {
    int t;
    std::cin >> t;

    while (t--) {
        int n;
        std::cin >> n;

        std::string s;
        std::cin >> s;

        int k;
        std::cin >> k;

        bool special[26] = {};

        for (int i = 0; i < k; i++) {
            char c;
            std::cin >> c;
            special[c - 'a'] = true;
        }

        int last = -1;
        int ans = 0;

        for (int i = 0; i < n; i++) {
            if (special[s[i] - 'a']) {
                if (last == -1) {
                    ans = i;
                } else {
                    ans = std::max(ans, i - last);
                }

                last = i;
            }
        }

        std::cout << ans << '\n';
    }

    return 0;
}
