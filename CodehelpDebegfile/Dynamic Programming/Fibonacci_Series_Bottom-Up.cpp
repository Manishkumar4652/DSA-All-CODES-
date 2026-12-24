#include <iostream>
#include <vector>
using namespace std;

// Bottom-Up Approach (Tabulation)
int solveUsingTabulation(int n) {
    // Edge case agar n = 0 ho
    if (n == 0) {
        return 0;
    }

    // Step 1: 1D DP array create karo (size n + 1)
    vector<int> dp(n + 1, -1);

    // Step 2: Base cases ko DP array mein initialize karo
    dp[0] = 0;
    dp[1] = 1;

    // Step 3: Bache hue cases ke liye loop chalao (2 se n tak)
    for (int i = 2; i <= n; i++) {
        // Recursive relation ko DP array mein convert karo
        dp[i] = dp[i - 1] + dp[i - 2];
    }

    // Final answer dp[n] par store hoga
    return dp[n];
}

int main() {
    // Series: 0 1 1 2 3 5 8 13 21
    int n = 8;

    int ans = solveUsingTabulation(n);
    cout << "ans: " << ans << endl;

    return 0;
}
