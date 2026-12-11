// 3983. Subsequence After One Replacement
// You are given two strings s and t consisting of lowercase English letters.
// You may choose at most one index in s and replace the character at that index with any lowercase English letter.
// Return true if it is possible to make s a subsequence of t; otherwise, return false.
// Example 1:
// Input: s = "cat", t = "chat"
// Output: true
// Explanation:
// Replace s[1] from 'a' to 'h'. The resulting string is "cht".
// "cht" is a subsequence of "chat" because we can match 'c', 'h', and 't' in order.
// Example 2:
// Input: s = "plane", t = "apple"
// Output: false
// Explanation:
// The characters 'p', 'l', and 'e' can be matched in t, but the remaining characters cannot be matched while preserving the required order.
// Even after replacing any one character in s, it is impossible to make s a subsequence of t.
// Constraints:
// 1 <= s.length, t.length <= 105
// s and t consist only of lowercase English letters.
#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = static_cast<int>(s.size());
        int m = static_cast<int>(t.size());
        if (n > m) {
            return false;
        }

        // pref[i] = earliest index in t where s[0..i-1] finishes matching
        vector<int> pref(n + 1, m);
        pref[0] = -1;
        int j = 0;
        for (int i = 0; i < n; ++i) {
            while (j < m && t[j] != s[i]) {
                ++j;
            }
            if (j == m) {
                break;
            }
            pref[i + 1] = j;
            ++j;
        }

        // Already a subsequence without any replacement
        if (pref[n] < m) {
            return true;
        }

        // suff[i] = latest index in t where s[i+1..n-1] starts matching
        vector<int> suff(n, -1);
        suff[n - 1] = m;
        int k = m - 1;
        for (int i = n - 2; i >= 0; --i) {
            while (k >= 0 && t[k] != s[i + 1]) {
                --k;
            }
            if (k < 0) {
                break;
            }
            suff[i] = k;
            --k;
        }

        // Check if replacing s[i] leaves at least one character in t between pref[i] and suff[i]
        for (int i = 0; i < n; ++i) {
            if (pref[i] < m && suff[i] != -1 && suff[i] - pref[i] >= 2) {
                return true;
            }
        }

        return false;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s, t;
    cin >> s >> t;

    Solution sol;
    cout << (sol.canMakeSubsequence(s, t) ? "true" : "false") << '\n';

    return 0;
}