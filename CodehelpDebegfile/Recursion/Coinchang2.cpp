#include<iostream>
#include<vector>
using namespace std;
int coinchange(int amount , int index , vector<int> coin){
    // base case
    if(amount == 0){
        return 1;
    }
    //invalid case
    if(index >= coin.size()){
        return 0;
    }

    // yha jab mera amount bada hoga coin se thbi me aage jaunga  or include karunga
    int include = 0;
    if(amount >= coin[index]){

        // include karenge yani amount me se coin ko subtract karte jayenge
        include = coinchange(amount-coin[index] , index , coin);    
    }
        // yha per index+1 karunga 
        int exclude = coinchange(amount , index+1 , coin);

        int total = include + exclude;

        return total;
}
int main(){
    vector<int> coin = {1,2,5};
    int amount = 5;
    int index = 0;
    int ans = coinchange(amount , index ,coin);
    cout<<ans;
}






//                                  f(5, 0) [Total = 4]
//                                 /                   \
//                   Include 1    /                     \    Exclude 1
//                               /                       \
//                     f(4, 0) [3]                       f(5, 1) [1]
//                    /           \                     /           \
//        Inc 1      /             \ Exc 1       Inc 2 /             \ Exc 2
//                  /               \                 /               \
//            f(3, 0) [2]         f(4, 1) [1]   f(3, 1) [0]         f(5, 2) [1]
//           /         \           /       \       /     \             /       \
//     Inc 1/      Exc 1\    Inc 2/    Exc 2\ Inc 2/  Exc 2\     Inc 5/    Exc 5\
//         /             \       /           \    /         \        /           \
//   f(2, 0) [2]     f(3, 1)[0] f(2, 1)[1] f(4, 2)[0] f(1, 1)[0] f(3, 2)[0] f(0, 2) f(5, 3)
//    /       \                                 /      \                     (1)     (0)
//   /         \                          Inc 2/    Exc 2\
// f(1, 0)[1] f(2, 1)[1]                      /          \
//  /     \      ... (returns 1)        f(0, 1)        f(2, 2)
// /       \                              (1)            (0)
// f(0,0)  f(1,1)
//  (1)     (0)
