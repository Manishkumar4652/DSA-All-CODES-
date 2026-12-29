#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
using namespace std;

// 1. Recursive Solution
int solveUsingRec(vector<int>& coins, int amount) {
    // base case
    if (amount == 0) return 0;

    int mini = INT_MAX;
    for (int i = 0; i < coins.size(); i++) {
        if (coins[i] <= amount) {
            int res = solveUsingRec(coins, amount - coins[i]);
            if (res != INT_MAX) {
                mini = min(mini, 1 + res);
            }
        }
    }
    return mini;
}

// 2. Recursion + Memoization (Top-Down)
int solveUsingMem(vector<int>& coins, int amount, vector<int>& dp) {
    // base case
    if (amount == 0) return 0;

    // if answer already exists
    if (dp[amount] != -1) return dp[amount];

    int mini = INT_MAX;
    for (int i = 0; i < coins.size(); i++) {
        if (coins[i] <= amount) {
            int res = solveUsingMem(coins, amount - coins[i], dp);
            if (res != INT_MAX) {
                mini = min(mini, 1 + res);
            }
        }
    }
    // store answer in dp array
    dp[amount] = mini;
    return mini;
}

// 3. Tabulation method
int solveUsingTab(vector<int>& coins, int amount) {
    // step1: dp array
    int n = amount;
    vector<int> dp(n + 1, INT_MAX);
    // step2: analyse base case and fill dp array
    dp[0] = 0;
    // step3: for loop, reverse the flow, copy paste, looping variable, replace
    for (int value = 1; value <= amount; value++) {
        for (int i = 0; i < coins.size(); i++) {
            if (coins[i] <= value) {
                int res = dp[value - coins[i]];
                if (res != INT_MAX) {
                    dp[value] = min(dp[value], 1 + res);
                }
            }
        }
    }
    return dp[amount] == INT_MAX ? -1 : dp[amount];
}

int main() {
    vector<int> coins = {1, 2, 5};
    int amount = 11;

    int recAns = solveUsingRec(coins, amount);
    cout << "Recursive: " << (recAns == INT_MAX ? -1 : recAns) << endl;

    vector<int> dp(amount + 1, -1); // initially fill with -1
    int memAns = solveUsingMem(coins, amount, dp);
    cout << "Memoization: " << (memAns == INT_MAX ? -1 : memAns) << endl;

    cout << "Tabulation: " << solveUsingTab(coins, amount) << endl;

    return 0;
}