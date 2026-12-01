// 1201. Ugly Number III
// An ugly number is a positive integer that is divisible by a, b, or c.
// Given four integers n, a, b, and c, return the nth ugly number.
// Example 1:
// Input: n = 3, a = 2, b = 3, c = 5
// Output: 4
// Explanation: The ugly numbers are 2, 3, 4, 5, 6, 8, 9, 10... The 3rd is 4.
// Example 2:
// Input: n = 4, a = 2, b = 3, c = 4
// Output: 6
// Explanation: The ugly numbers are 2, 3, 4, 6, 8, 9, 10, 12... The 4th is 6.
// Example 3:
// Input: n = 5, a = 2, b = 11, c = 13
// Output: 10
// Explanation: The ugly numbers are 2, 4, 6, 8, 10, 11, 12, 13... The 5th is 10.
// Constraints:
// 1 <= n, a, b, c <= 109
// 1 <= a * b * c <= 1018
// It is guaranteed that the result will be in range [1, 2 * 109].
#include <iostream>
#include <numeric>
using namespace std;

class Solution {
public:
    typedef long long ll;

    ll ab, bc, ac, abc;

    ll gcdValue(ll x, ll y) {
        while (y != 0) {
            ll remainder = x % y;
            x = y;
            y = remainder;
        }
        return x;
    }

    ll lcmValue(ll x, ll y) {
        return (x / gcdValue(x, y)) * y;
    }

    ll countUglyNumbers(ll n, ll a, ll b, ll c) {
        ll count = n/a + n/b + n/c;

        count -= n/ab;
        count -= n/bc;
        count -= n/ac;

        count += n/abc;

        return count;
    }

    int nthUglyNumber(int n, int a, int b, int c) {
        ab = lcmValue(1LL * a, 1LL * b);
        bc = lcmValue(1LL * b, 1LL * c);
        ac = lcmValue(1LL * a, 1LL * c);
        abc = lcmValue(ab, 1LL * c);

        ll l = 1;
        ll r = 2e9;

        ll result = 2e9;

        while(l <= r) {
            ll mid = l + (r-l)/2;

            if(countUglyNumbers(mid, a, b, c) >= n) {
                result = mid;
                r = mid-1;
            } else {
                l = mid+1;
            }
        }

        return result;
    }
};

int main() {
    Solution sol;

    // Example 1 test case
    int n = 3, a = 2, b = 3, c = 5;

    int ans = sol.nthUglyNumber(n, a, b, c);
    cout << "Output: " << ans << endl; // Expected Output: 4

    return 0;
}
