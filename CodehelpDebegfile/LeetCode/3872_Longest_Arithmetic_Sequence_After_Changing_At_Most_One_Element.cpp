// 
#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        if (n <= 2) return n;

        vector<long long> leftSame(n, 1);
        leftSame[1] = 2;
        for (int i = 2; i < n; ++i) {
            long long d1 = static_cast<long long>(nums[i]) - nums[i - 1];
            long long d0 = static_cast<long long>(nums[i - 1]) - nums[i - 2];
            if (d1 == d0) {
                leftSame[i] = leftSame[i - 1] + 1;
            } else {
                leftSame[i] = 2;
            }
        }

        vector<long long> rightSame(n, 1);
        rightSame[n - 2] = 2;
        for (int i = n - 3; i >= 0; --i) {
            long long d1 = static_cast<long long>(nums[i + 1]) - nums[i];
            long long d2 = static_cast<long long>(nums[i + 2]) - nums[i + 1];
            if (d1 == d2) {
                rightSame[i] = rightSame[i + 1] + 1;
            } else {
                rightSame[i] = 2;
            }
        }

        long long ans = 2;
        for (int i = 0; i < n; ++i) {
            ans = max(ans, leftSame[i]);
            ans = max(ans, rightSame[i]);

            if (i >= 1) {
                ans = max(ans, leftSame[i - 1] + 1);
            }

            if (i + 1 < n) {
                ans = max(ans, rightSame[i + 1] + 1);
            }

            if (i >= 1 && i + 1 < n) {
                long long diff = static_cast<long long>(nums[i + 1]) - nums[i - 1];
                if (diff % 2 == 0) {
                    long long d = diff / 2;

                    long long leftLen = 1;
                    if (i >= 2) {
                        long long prevD = static_cast<long long>(nums[i - 1]) - nums[i - 2];
                        if (prevD == d) {
                            leftLen = leftSame[i - 1];
                        }
                    }

                    long long rightLen = 1;
                    if (i + 2 < n) {
                        long long nextD = static_cast<long long>(nums[i + 2]) - nums[i + 1];
                        if (nextD == d) {
                            rightLen = rightSame[i + 1];
                        }
                    }

                    ans = max(ans, leftLen + 1 + rightLen);
                }
            }
        }

        return static_cast<int>(min<long long>(ans, n));
    }
};

int main() {
    // Sirf ek test case: {9, 7, 5, 10, 1} -> Expected output: 5
    vector<int> nums = {9, 7, 5, 10, 1};

    Solution sol;
    int result = sol.longestArithmetic(nums);

    cout << "Output: " << result << '\n';
    return 0;
}