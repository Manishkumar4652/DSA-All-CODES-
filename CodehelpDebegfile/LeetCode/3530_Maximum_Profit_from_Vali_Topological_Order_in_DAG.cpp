#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        vector<int> prereq(n, 0);
        for (const auto& e : edges) {
            int u = e[0], v = e[1];
            prereq[v] |= (1 << u);
        }

        int totalMasks = 1 << n;
        const int NEG_INF = -1e9;
        vector<int> dp(totalMasks, NEG_INF);
        dp[0] = 0;

        for (int mask = 0; mask < totalMasks; ++mask) {
            if (dp[mask] == NEG_INF) continue;
            int pos = __builtin_popcount(static_cast<unsigned int>(mask)) + 1;

            for (int u = 0; u < n; ++u) {
                if ((mask & (1 << u)) == 0 && (prereq[u] & mask) == prereq[u]) {
                    int nextMask = mask | (1 << u);
                    dp[nextMask] = max(dp[nextMask], dp[mask] + score[u] * pos);
                }
            }
        }

        return dp[totalMasks - 1];
    }
};

int main() {
    Solution sol;

    // Test Case 1
    int n1 = 2;
    vector<vector<int>> edges1 = {{0, 1}};
    vector<int> score1 = {2, 3};
    cout << "Test Case 1 Output: " << sol.maxProfit(n1, edges1, score1) << " (Expected: 8)\n";

    // Test Case 2
    int n2 = 3;
    vector<vector<int>> edges2 = {{0, 1}, {0, 2}};
    vector<int> score2 = {1, 6, 3};
    cout << "Test Case 2 Output: " << sol.maxProfit(n2, edges2, score2) << " (Expected: 25)\n";

    return 0;
}