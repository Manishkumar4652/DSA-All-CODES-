// 1203. Sort Items by Groups Respecting Dependencies
// There are n items each belonging to zero or one of m groups where group[i] is the group that the i-th item belongs to and it's equal to -1 if the i-th item belongs to no group. The items and the groups are zero indexed. A group can have no item belonging to it.
// Return a sorted list of the items such that:
// The items that belong to the same group are next to each other in the sorted list.
// There are some relations between these items where beforeItems[i] is a list containing all the items that should come before the i-th item in the sorted array (to the left of the i-th item).
// Return any solution if there is more than one solution and return an empty list if there is no solution.
// Example 1:
// Input: n = 8, m = 2, group = [-1,-1,1,0,0,1,0,-1], beforeItems = [[],[6],[5],[6],[3,6],[],[],[]]
// Output: [6,3,4,1,5,2,0,7]
// Example 2:
// Input: n = 8, m = 2, group = [-1,-1,1,0,0,1,0,-1], beforeItems = [[],[6],[5],[6],[3],[],[4],[]]
// Output: []
// Explanation: This is the same as example 1 except that 4 needs to be before 6 in the sorted list.
// Constraints:
// 1 <= m <= n <= 3 * 104
// group.length == beforeItems.length == n
// -1 <= group[i] <= m - 1
// 0 <= beforeItems[i].length <= n - 1
// 0 <= beforeItems[i][j] <= n - 1
// i != beforeItems[i][j]
// beforeItems[i] does not contain duplicates elements.
#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>

using namespace std;

class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        for (int i = 0; i < n; ++i) {
            if (group[i] == -1) {
                group[i] = m++;
            }
        }

        vector<vector<int>> itemGraph(n);
        vector<int> itemIndegree(n, 0);

        vector<vector<int>> groupGraph(m);
        vector<int> groupIndegree(m, 0);

        for (int curr = 0; curr < n; ++curr) {
            for (int prev : beforeItems[curr]) {
                itemGraph[prev].push_back(curr);
                itemIndegree[curr]++;

                int gPrev = group[prev];
                int gCurr = group[curr];
                if (gPrev != gCurr) {
                    groupGraph[gPrev].push_back(gCurr);
                    groupIndegree[gCurr]++;
                }
            }
        }

        auto topoSort = [](int nodes, const vector<vector<int>>& adj, vector<int>& indegree) {
            queue<int> q;
            for (int i = 0; i < nodes; ++i) {
                if (indegree[i] == 0) {
                    q.push(i);
                }
            }

            vector<int> order;
            order.reserve(nodes);
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                order.push_back(u);

                for (int v : adj[u]) {
                    if (--indegree[v] == 0) {
                        q.push(v);
                    }
                }
            }

            return (int)order.size() == nodes ? order : vector<int>{};
        };

        vector<int> sortedGroups = topoSort(m, groupGraph, groupIndegree);
        vector<int> sortedItems = topoSort(n, itemGraph, itemIndegree);

        if (sortedGroups.empty() || sortedItems.empty()) {
            return {};
        }

        unordered_map<int, vector<int>> groupedItems;
        for (int item : sortedItems) {
            groupedItems[group[item]].push_back(item);
        }

        vector<int> ans;
        ans.reserve(n);
        for (int g : sortedGroups) {
            for (int item : groupedItems[g]) {
                ans.push_back(item);
            }
        }

        return ans;
    }
};

int main() {
    // Example 1 Input
    int n = 8;
    int m = 2;
    vector<int> group = {-1, -1, 1, 0, 0, 1, 0, -1};
    vector<vector<int>> beforeItems = {{}, {6}, {5}, {6}, {3, 6}, {}, {}, {}};

    Solution sol;
    vector<int> result = sol.sortItems(n, m, group, beforeItems);

    // Output print karna
    cout << "Output: [";
    for (int i = 0; i < (int)result.size(); ++i) {
        cout << result[i] << (i + 1 < (int)result.size() ? ", " : "");
    }
    cout << "]" << endl;

    return 0;
}
