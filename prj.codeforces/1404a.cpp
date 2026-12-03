
#include <iostream>
#include <string>
#include <vector>

int main() {

    int t;
    std::cin >> t;

    while (t--) {
        int n, k;
        std::cin >> n >> k;

        std::string s;
        std::cin >> s;

        std::vector<char> pattern(k, '?');

        bool possible = true;

        for (int i = 0; i < n; i++) {
            if (s[i] == '?') {
                continue;
            }

            int pos = i % k;

            if (pattern[pos] == '?') {
                pattern[pos] = s[i];
            }
            else if (pattern[pos] != s[i]) {
                possible = false;
                break;
            }
        }

        int zeros = 0;
        int ones = 0;

        for (int i = 0; i < k; i++) {
            if (pattern[i] == '0') {
                zeros++;
            }
            else if (pattern[i] == '1') {
                ones++;
            }
        }

        if (zeros > k / 2 || ones > k / 2) {
            possible = false;
        }

        if (possible) {
            std::cout << "YES\n";
        }
        else {
            std::cout << "NO\n";
        }
    }

    return 0;
}
