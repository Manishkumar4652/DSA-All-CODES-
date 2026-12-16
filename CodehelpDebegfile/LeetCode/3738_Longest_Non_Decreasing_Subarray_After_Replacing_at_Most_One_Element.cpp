// 3738. Longest Non-Decreasing Subarray After Replacing at Most One Element
// You are given an integer array nums.
// You are allowed to replace at most one element in the array with any other integer value of your choice.
// Return the length of the longest non-decreasing subarray that can be obtained after performing at most one replacement.
// An array is said to be non-decreasing if each element is greater than or equal to its previous one (if it exists).
// Example 1:
// Input: nums = [1,2,3,1,2]
// Output: 4
// Explanation:
// Replacing nums[3] = 1 with 3 gives the array [1, 2, 3, 3, 2].
// The longest non-decreasing subarray is [1, 2, 3, 3], which has a length of 4.
// Example 2:
// Input: nums = [2,2,2,2,2]
// Output: 5
// Explanation:
// All elements in nums are equal, so it is already non-decreasing and the entire nums forms a subarray of length 5.
// Constraints:
// 1 <= nums.length <= 105
// -109 <= nums[i] <= 109​​​​​​​
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        if (n <= 2) return n;

        vector<int> pref(n, 1);
        for (int i = 1; i < n; ++i) {
            if (nums[i - 1] <= nums[i]) {
                pref[i] = pref[i - 1] + 1;
            }
        }

        vector<int> suff(n, 1);
        for (int i = n - 2; i >= 0; --i) {
            if (nums[i] <= nums[i + 1]) {
                suff[i] = suff[i + 1] + 1;
            }
        }

        int ans = 1;
        for (int i = 0; i < n; ++i) {
            ans = max({ans, pref[i], suff[i]});
            if (i + 1 < n) ans = max(ans, pref[i] + 1);
            if (i - 1 >= 0) ans = max(ans, suff[i] + 1);
        }

        for (int i = 1; i < n - 1; ++i) {
            if (nums[i - 1] <= nums[i + 1]) {
                ans = max(ans, pref[i - 1] + 1 + suff[i + 1]);
            }
        }

        return ans;
    }
};

int main() {
    // Hardcoded single test case (Example 1)
    vector<int> nums = {1, 2, 3, 1, 2};

    Solution sol;
    cout << "Output: " << sol.longestSubarray(nums) << endl;

    return 0;
}