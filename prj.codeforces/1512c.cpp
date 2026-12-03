
#include <iostream>
#include <string>
#include <algorithm>

int main() {
    int t;
    std::cin >> t;

    while (t--) {
        int a, b;
        std::cin >> a >> b;

        std::string s;
        std::cin >> s;

        int n = s.size();
        bool possible = true;

        for (int i = 0; i < n / 2; i++) {
            int j = n - 1 - i;

            if (s[i] == '?' && s[j] != '?') {
                s[i] = s[j];
            }
            else if (s[j] == '?' && s[i] != '?') {
                s[j] = s[i];
            }
            else if (s[i] != '?' && s[j] != '?' && s[i] != s[j]) {
                possible = false;
                break;
            }
        }

        if (!possible) {
            std::cout << "-1\n";
            continue;
        }

        for (int i = 0; i < n; i++) {
            if (s[i] == '0') {
                a--;
            }
            else if (s[i] == '1') {
                b--;
            }
        }
        int q = 0;

        for (int i = 0; i < n; i++) {
            if (s[i] == '?') {
                q++;
            }
        }

        if (a < 0 || b < 0 || a + b != q) {
            std::cout << "-1\n";
            continue;
        }

        if (n % 2 == 1 && s[n / 2] == '?') {
            if (a % 2 == 1) {
                s[n / 2] = '0';
                a--;
            }
            else {
                s[n / 2] = '1';
                b--;
            }
        }

        for (int i = 0; i < n / 2; i++) {
            int j = n - 1 - i;

            if (s[i] == '?' && s[j] == '?') {
                if (a >= 2) {
                    s[i] = '0';
                    s[j] = '0';
                    a -= 2;
                }
                else if (b >= 2) {
                    s[i] = '1';
                    s[j] = '1';
                    b -= 2;
                }
            }
        }

        if (a != 0 || b != 0) {
            std::cout << "-1\n";
        }
        else {
            std::cout << s << '\n';
        }
    }
    
    return 0;
}