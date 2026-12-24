// Fibonacci code ka Space Optimized Approach
#include <iostream>
using namespace std;

// Space Optimization Approach - O(1) Space
int solveUsingSpaceOpt(int n) {
    // Edge cases
    if (n == 0) return 0;
    if (n == 1) return 1;

    // Step 1: Sirf pichli 2 values store karne ke liye variables banao
    int prev2 = 0; // dp[0] ki jagah
    int prev1 = 1; // dp[1] ki jagah
    int curr;

    // Step 2: 2 se n tak loop chalao aur values aage shift karte raho
    for (int i = 2; i <= n; i++) {
        curr = prev1 + prev2;
        
        // Values ko aage badhao (shift)
        prev2 = prev1;
        prev1 = curr;
    }

    // Final answer prev1 (ya curr) mein hoga
    return prev1;
}

int main() {
    // Series: 0 1 1 2 3 5 8 13 21
    int n = 8;

    int ans = solveUsingSpaceOpt(n);

    cout<<ans;

    return 0;
}
