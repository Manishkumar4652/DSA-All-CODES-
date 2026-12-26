// Space Optimization Approach (O(1) Space)
#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;

int solveUsingSpaceOpt(vector<int>& arr){
    int n = arr.size();

    // dp[index + 1] aur dp[index + 2] ko replace karne ke liye 2 variables
    int next1 = 0; // ye dp[index + 1] ko darshata hai (initially dp[n] = 0)
    int next2 = 0; // ye dp[index + 2] ko darshata hai (initially dp[n+1] = 0)

    // peeche se aage (n-1 se 0) tak loop chalayenge
    for(int index = n-1; index >= 0; index--){
        
        // include me current house + index + 2 (jo ki next2 hai)
        int include = arr[index] + next2;

        // exclude me 0 + index + 1 (jo ki next1 hai)
        int exclude = 0 + next1;

        // max value nikal kar curr me store karenge
        int curr = max(include, exclude);

        // pointers ko peeche shift karenge agle iteration ke liye
        next2 = next1;
        next1 = curr;
    }
    
    // loop khatam hone par next1 me dp[0] ka answer hoga
    return next1;
}

int main(){
    vector<int> arr = {1, 2, 3, 4};
    int ans = solveUsingSpaceOpt(arr);
    cout << "ans: " << ans << endl;
    return 0;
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
