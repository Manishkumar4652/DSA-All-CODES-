#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;
    //1-D DP
    int solveUsingMem(vector<int>&arr , int index, vector<int>&dp){
    // base case
    if(index >= arr.size()){
        return 0;
    }

    if(dp[index] != -1){
        return dp[index];
    }

    // include first index or index + 2 because ak house ke baad continus 
    //dusare house me chori nhi kar sakte
    int include = arr[index] + solveUsingMem(arr , index+2, dp);

    // exclude me index + 1 se
    int exclude = 0 + solveUsingMem(arr , index + 1, dp);

    // max value ko return kar denge
    int maxi = max(include , exclude);
    dp[index] = maxi;
    return maxi;
}

int main(){
    vector<int> arr = {1,2,3,4};
    int index = 0;
    int n = arr.size();
    vector<int> dp(n+1,-1);
    int ans = solveUsingMem(arr, index, dp);
    cout << "ans: " << ans << endl;
}




//                                   solve(0)
//                               (₹1, index 0)
//                         /                               \
//            Include → 1 + solve(2)                  Exclude → solve(1)
//                    = 5                                  = 6
//                     |                                    |
//                  solve(2)                             solve(1)
//             (₹3, index 2)                        (₹2, index 1)
//               /            \                      /             \
//    3+solve(4) = 3      solve(3)=4         2+solve(3)=6      solve(2)=4
//         |                 |                    |                |
//     solve(4)          solve(3)              solve(3)         solve(2)
//    return 0          (₹4, idx3)            (₹4, idx3)       (₹3, idx2)
//                        /     \
//                  4+solve(5)  solve(4)
//                     |          |
//                 return 0    return 0
