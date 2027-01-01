// Q1. Permutation Sequence
// The set [1, 2, 3, ..., n] contains a total of n! unique permutations.
// By listing and labeling all of the permutations in order, we get the following sequence for n = 3:
// "123"
// "132"
// "213"
// "231"
// "312"
// "321"
// Given n and k, return the kth permutation sequence.
// Example 1:
// Input: n = 3, k = 3
// Output: "213"
// Example 2:
// Input: n = 4, k = 9
// Output: "2314"
// Example 3:
// Input: n = 3, k = 1
// Output: "123"
// Constraints:
// 1 <= n <= 9
// 1 <= k <= n!
#include <iostream>
#include <string>
#include <vector>
using namespace std;

string getPermutation(int n, int k) {
    vector<int> fact(n + 1, 1);
    string digits;
    for (int i = 1; i <= n; ++i) {
        fact[i] = fact[i - 1] * i;
        digits.push_back(char('0' + i));
    }

    --k;
    string ans;

    for (int i = n; i >= 1; --i) {
        int blockSize = fact[i - 1];
        int idx = k / blockSize;
        ans.push_back(digits[idx]);
        digits.erase(digits.begin() + idx);
        k %= blockSize;
    }

    return ans;
}

int main() {
    int n = 4, k = 9;
    cout << getPermutation(n, k) << "\n"; // 2314
    return 0;
}