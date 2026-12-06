#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> degreeDiff; // outDegree - inDegree

        // 1. Build adjacency list and compute degree differences
        for (const auto& pair : pairs) {
            int u = pair[0], v = pair[1];
            adj[u].push_back(v);
            degreeDiff[u]++;
            degreeDiff[v]--;
        }

        // 2. Identify the starting node
        int startNode = pairs[0][0];
        for (const auto& [node, diff] : degreeDiff) {
            if (diff == 1) {
                startNode = node;
                break;
            }
        }

        // 3. Hierholzer's algorithm (iterative DFS to avoid recursion stack overflow)
        vector<int> path;
        vector<int> st = {startNode};

        while (!st.empty()) {
            int u = st.back();
            if (!adj[u].empty()) {
                int v = adj[u].back();
                adj[u].pop_back();
                st.push_back(v);
            } else {
                path.push_back(u);
                st.pop_back();
            }
        }

        // 4. Reverse post-order path and reconstruct pairs
        reverse(path.begin(), path.end());
        vector<vector<int>> result;
        result.reserve(pairs.size());

        for (size_t i = 0; i + 1 < path.size(); ++i) {
            result.push_back({path[i], path[i + 1]});
        }

        return result;
    }
};