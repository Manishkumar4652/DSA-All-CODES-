#include <iostream>
#include <vector>
using namespace std;

int solveUsingRecursion(int n) {
    //base case
    if(n == 0) {
        return 0;
    }

    if(n == 1) {
        return 1;
    }

    int ans = solveUsingRecursion(n-1) + solveUsingRecursion(n-2);
    return ans;
}

//1-D DP
int solveUsingMem(int n, vector<int>& dp) {
    //base case
    if(n == 0) {
        return 0;
    }

    if(n == 1) {
        return 1;
    }

    //step3: check if ans already exists, if yes then return
    if(dp[n] != -1) {
        //agar yaha pr -1 nahi h, iska mtlb ans already exist krta h
        return dp[n];
    }

    int ans = solveUsingMem(n-1,dp) + solveUsingMem(n-2,dp);
    //step2: store ans in dp array
    dp[n] = ans;
    return dp[n];
}

int main() {
    //0 1 1 2 3 5 8 13 21
    int n = 8;
    // int ans = solveUsingRecursion(n);
    //Step1: we Figured out it is 1D dp
    //create, initialise, pass the dp array
    vector<int> dp(n+1,-1);
    int ans = solveUsingMem(n,dp);
    cout << "ans: " << ans << endl;
    return 0;
}
