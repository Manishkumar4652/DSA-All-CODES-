// Bottom to up approach (Tabulation method)
#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;
    //1-D DP
    int solveUsingTabula(vector<int>&arr){

    int n = arr.size();

    //create dp vector
    vector<int> dp(n+1, -1);

    dp[n] = 0; // base case

    // include first index or index + 2 because ak house ke baad continus 
    //dusare house me chori nhi kar sakte
    for(int index = n-1; index >= 0; index--){
        int temp = 0;

        if(index + 2 <= n){
            temp = dp[index + 2];
        }
        // include me index + 2 se
        int include = arr[index] + temp;

        // exclude me index + 1 se
        int exclude = 0 + dp[index + 1];

        // max value ko return kar denge
        int maxi = max(include , exclude);
        dp[index] = maxi;
    }
    return dp[0];
}

int main(){
    vector<int> arr = {1,2,3,4};
    int ans = solveUsingTabula(arr);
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
