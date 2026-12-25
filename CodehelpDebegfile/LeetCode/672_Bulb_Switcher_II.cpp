// 672. Bulb Switcher II
// There is a room with n bulbs labeled from 1 to n that all are turned on initially, and four buttons on the wall. Each of the four buttons has a different functionality where:

// Button 1: Flips the status of all the bulbs.
// Button 2: Flips the status of all the bulbs with even labels (i.e., 2, 4, ...).
// Button 3: Flips the status of all the bulbs with odd labels (i.e., 1, 3, ...).
// Button 4: Flips the status of all the bulbs with a label j = 3k + 1 where k = 0, 1, 2, ... (i.e., 1, 4, 7, 10, ...).
// You must make exactly presses button presses in total. For each press, you may pick any of the four buttons to press.
// Given the two integers n and presses, return the number of different possible statuses after performing all presses button presses.
// Example 1:
// Input: n = 1, presses = 1
// Output: 2
// Explanation: Status can be:
// - [off] by pressing button 1
// - [on] by pressing button 2
// Example 2:
// Input: n = 2, presses = 1
// Output: 3
// Explanation: Status can be:
// - [off, off] by pressing button 1
// - [on, off] by pressing button 2
// - [off, on] by pressing button 3
// Example 3
// Input: n = 3, presses = 1
// Output: 4
// Explanation: Status can be:
// - [off, off, off] by pressing button 1
// - [on, off, on] by pressing button 2
// - [off, on, off] by pressing button 3
// - [off, on, on] by pressing button 4
// Constraints
// 1 <= n <= 1000
// 0 <= presses <= 1000
// 2262. Total Appeal of A String
// The appeal of a string is the number of distinct characters found in the string.
// For example, the appeal of "abbca" is 3 because it has 3 distinct characters: 'a', 'b', and 'c'.
// Given a string s, return the total appeal of all of its substrings.
// A substring is a contiguous sequence of characters within a string.
// Example 1:
// Input: s = "abbca"
// Output: 28
// Explanation: The following are the substrings of "abbca":
// - Substrings of length 1: "a", "b", "b", "c", "a" have an appeal of 1, 1, 1, 1, and 1 respectively. The sum is 5.
// - Substrings of length 2: "ab", "bb", "bc", "ca" have an appeal of 2, 1, 2, and 2 respectively. The sum is 7.
// - Substrings of length 3: "abb", "bbc", "bca" have an appeal of 2, 2, and 3 respectively. The sum is 7.
// - Substrings of length 4: "abbc", "bbca" have an appeal of 3 and 3 respectively. The sum is 6.
// - Substrings of length 5: "abbca" has an appeal of 3. The sum is 3.
// The total sum is 5 + 7 + 7 + 6 + 3 = 28.
// Example 2:
// Input: s = "code"
// Output: 20
// Explanation: The following are the substrings of "code":
// - Substrings of length 1: "c", "o", "d", "e" have an appeal of 1, 1, 1, and 1 respectively. The sum is 4.
// - Substrings of length 2: "co", "od", "de" have an appeal of 2, 2, and 2 respectively. The sum is 6.
// - Substrings of length 3: "cod", "ode" have an appeal of 3 and 3 respectively. The sum is 6.
// - Substrings of length 4: "code" has an appeal of 4. The sum is 4.
// The total sum is 4 + 6 + 6 + 4 = 20.
// Constraints:
// 1 <= s.length <= 105
// s consists of lowercase English letters.
#include <iostream>
using namespace std;

int flipLights(int n, int presses) {
    if (presses == 0) return 1;
    if (n == 1) return 2;
    if (n == 2) return presses == 1 ? 3 : 4;
    if (presses == 1) return 4;
    if (presses == 2) return 7;
    return 8;
}

int main() {
    int n = 2, presses = 1;
    cout << "Output: " << flipLights(n, presses) << endl;
    return 0;
}