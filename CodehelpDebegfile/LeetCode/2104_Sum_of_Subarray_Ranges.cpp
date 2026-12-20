// 2104. Sum of Subarray Ranges
// You are given an integer array nums. The range of a subarray of nums is the difference between the largest and smallest element in the subarray.
// Return the sum of all subarray ranges of nums.
// A subarray is a contiguous non-empty sequence of elements within an array.
// Example 1:
// Input: nums = [1,2,3]
// Output: 4
// Explanation: The 6 subarrays of nums are the following:
// [1], range = largest - smallest = 1 - 1 = 0 
// [2], range = 2 - 2 = 0
// [3], range = 3 - 3 = 0
// [1,2], range = 2 - 1 = 1
// [2,3], range = 3 - 2 = 1
// [1,2,3], range = 3 - 1 = 2
// So the sum of all ranges is 0 + 0 + 0 + 1 + 1 + 2 = 4.
// Example 2:
// Input: nums = [1,3,3]
// Output: 4
// Explanation: The 6 subarrays of nums are the following:
// [1], range = largest - smallest = 1 - 1 = 0
// [3], range = 3 - 3 = 0
// [3], range = 3 - 3 = 0
// [1,3], range = 3 - 1 = 2
// [3,3], range = 3 - 3 = 0
// [1,3,3], range = 3 - 1 = 2
// So the sum of all ranges is 0 + 0 + 0 + 2 + 0 + 2 = 4.
// Example 3:
// Input: nums = [4,-2,-3,4,1]
// Output: 59
// Explanation: The sum of all subarray ranges of nums is 59.
// Constraints:
// 1 <= nums.length <= 1000
// -109 <= nums[i] <= 109
// Follow-up: Could you find a solution with O(n) time complexity?
#include <iostream>
#include <vector>
using namespace std;

class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        long long sumMax = 0, sumMin = 0;

        // Monotonic decreasing stack for subarray maximums
        vector<int> st;
        for (int i = 0; i <= n; ++i) {
            while (!st.empty() && (i == n || nums[st.back()] <= nums[i])) {
                int mid = st.back();
                st.pop_back();
                int left = st.empty() ? -1 : st.back();
                long long count = 1LL * (mid - left) * (i - mid);
                sumMax += count * nums[mid];
            }
            st.push_back(i);
        }

        st.clear();

        // Monotonic increasing stack for subarray minimums
        for (int i = 0; i <= n; ++i) {
            while (!st.empty() && (i == n || nums[st.back()] >= nums[i])) {
                int mid = st.back();
                st.pop_back();
                int left = st.empty() ? -1 : st.back();
                long long count = 1LL * (mid - left) * (i - mid);
                sumMin += count * nums[mid];
            }
            st.push_back(i);
        }

        return sumMax - sumMin;
    }
};

int main() {
    vector<int> nums = {4, -2, -3, 4, 1}; // Single test case (Expected: 59)

    Solution sol;
    cout << "Output: " << sol.subArrayRanges(nums) << endl;

    return 0;
}