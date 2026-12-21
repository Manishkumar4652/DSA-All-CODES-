// 2060. Check if an Original String Exists Given Two Encoded Strings
// An original string, consisting of lowercase English letters, can be encoded by the following steps:

// Arbitrarily split it into a sequence of some number of non-empty substrings.
// Arbitrarily choose some elements (possibly none) of the sequence, and replace each with its length (as a numeric string).
// Concatenate the sequence as the encoded string.
// For example, one way to encode an original string "abcdefghijklmnop" might be:

// Split it as a sequence: ["ab", "cdefghijklmn", "o", "p"].
// Choose the second and third elements to be replaced by their lengths, respectively. The sequence becomes ["ab", "12", "1", "p"].
// Concatenate the elements of the sequence to get the encoded string: "ab121p".
// Given two encoded strings s1 and s2, consisting of lowercase English letters and digits 1-9 (inclusive), return true if there exists an original string that could be encoded as both s1 and s2. Otherwise, return false.
// Note: The test cases are generated such that the number of consecutive digits in s1 and s2 does not exceed 3.
// Example 1:
// Input: s1 = "internationalization", s2 = "i18n"
// Output: true
// Explanation: It is possible that "internationalization" was the original string.
// - "internationalization" 
//   -> Split:       ["internationalization"]
//   -> Do not replace any element
//   -> Concatenate:  "internationalization", which is s1.
// - "internationalization"
//   -> Split:       ["i", "nternationalizatio", "n"]
//   -> Replace:     ["i", "18",                 "n"]
//   -> Concatenate:  "i18n", which is s2
// Example 2:
// Input: s1 = "l123e", s2 = "44"
// Output: true
// Explanation: It is possible that "leetcode" was the original string.
// - "leetcode" 
//   -> Split:      ["l", "e", "et", "cod", "e"]
//   -> Replace:    ["l", "1", "2",  "3",   "e"]
//   -> Concatenate: "l123e", which is s1.
// - "leetcode" 
//   -> Split:      ["leet", "code"]
//   -> Replace:    ["4",    "4"]
//   -> Concatenate: "44", which is s2.
// Example 3:
// Input: s1 = "a5b", s2 = "c5b"
// Output: false
// Explanation: It is impossible.
// - The original string encoded as s1 must start with the letter 'a'.
// - The original string encoded as s2 must start with the letter 'c'.
// Constraints
// 1 <= s1.length, s2.length <= 40
// s1 and s2 consist of digits 1-9 (inclusive), and lowercase English letters only.
// The number of consecutive digits in s1 and s2 does not exceed 3.
#include <iostream>
#include <string>
#include <vector>
#include <cctype>
#include <cstdint>

using namespace std;

class Solution {
public:
    bool possiblyEquals(string s1, string s2) {
        int n = s1.size(), m = s2.size();
        const int OFFSET = 1000;
        // 0 = unvisited, 1 = false, 2 = true
        vector<vector<vector<uint8_t>>> memo(
            n + 1, vector<vector<uint8_t>>(m + 1, vector<uint8_t>(2 * OFFSET + 1, 0))
        );

        auto dfs = [&](auto& self, int i, int j, int diff) -> bool {
            if (i == n && j == m) return diff == 0;

            int idx = diff + OFFSET;
            if (idx < 0 || idx > 2 * OFFSET) return false;
            if (memo[i][j][idx] != 0) return memo[i][j][idx] == 2;

            bool ans = false;

            if (i < n && isdigit(static_cast<unsigned char>(s1[i]))) {
                int val = 0, next_i = i;
                while (next_i < n && next_i < i + 3 && isdigit(static_cast<unsigned char>(s1[next_i]))) {
                    val = val * 10 + (s1[next_i] - '0');
                    ++next_i;
                    if (self(self, next_i, j, diff + val)) {
                        ans = true;
                        break;
                    }
                }
            } else if (j < m && isdigit(static_cast<unsigned char>(s2[j]))) {
                int val = 0, next_j = j;
                while (next_j < m && next_j < j + 3 && isdigit(static_cast<unsigned char>(s2[next_j]))) {
                    val = val * 10 + (s2[next_j] - '0');
                    ++next_j;
                    if (self(self, i, next_j, diff - val)) {
                        ans = true;
                        break;
                    }
                }
            } else if (i < n && diff < 0) {
                ans = self(self, i + 1, j, diff + 1);
            } else if (j < m && diff > 0) {
                ans = self(self, i, j + 1, diff - 1);
            } else if (i < n && j < m && diff == 0 && s1[i] == s2[j]) {
                ans = self(self, i + 1, j + 1, 0);
            }

            memo[i][j][idx] = ans ? 2 : 1;
            return ans;
        };

        return dfs(dfs, 0, 0, 0);
    }
};

int main() {
    Solution sol;

    // Single test case
    string s1 = "internationalization";
    string s2 = "i18n";

    bool result = sol.possiblyEquals(s1, s2);
    cout << (result ? "true" : "false") << '\n';

    return 0;
}