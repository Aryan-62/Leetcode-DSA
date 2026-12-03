#include <vector>
#include <queue>

using namespace std;

class Solution {
private:
    // Helper function to perform Kahn's topological sort
    vector<int> topologicalSort(const vector<vector<int>>& adj, vector<int>& indegree) {
        queue<int> q;
        for (int i = 0; i < indegree.size(); ++i) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }
        
        vector<int> order;
        while (!q.empty()) {
            int curr = q.front();
            q.pop();
            order.push_back(curr);
            
            for (int next : adj[curr]) {
                if (--indegree[next] == 0) {
                    q.push(next);
                }
            }
        }
        
        // If order.size() != indegree.size(), there is a cycle
        return order.size() == indegree.size() ? order : vector<int>{};
    }

public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        // 1. Assign unique group IDs to items that belong to no group (-1)
        int groupId = m;
        for (int i = 0; i < n; ++i) {
            if (group[i] == -1) {
                group[i] = groupId++;
            }
        }
        
        // 2. Initialize adjacency lists and in-degree arrays for both items and groups
        vector<vector<int>> itemAdj(n);
        vector<int> itemIndegree(n, 0);
        
        vector<vector<int>> groupAdj(groupId);
        vector<int> groupIndegree(groupId, 0);
        
        for (int curr = 0; curr < n; ++curr) {
            for (int prev : beforeItems[curr]) {
                // Item-level dependency
                itemAdj[prev].push_back(curr);
                itemIndegree[curr]++;
                
                // Group-level dependency (only when items are in different groups)
                if (group[prev] != group[curr]) {
                    groupAdj[group[prev]].push_back(group[curr]);
                    groupIndegree[group[curr]]++;
                }
            }
        }
        
        // 3. Topologically sort both items and groups
        vector<int> itemOrder = topologicalSort(itemAdj, itemIndegree);
        vector<int> groupOrder = topologicalSort(groupAdj, groupIndegree);
        
        if (itemOrder.empty() || groupOrder.empty()) {
            return {};
        }
        
        // 4. Bucket sorted items into their respective groups
        vector<vector<int>> groupedItems(groupId);
        for (int item : itemOrder) {
            groupedItems[group[item]].push_back(item);
        }
        
        // 5. Concatenate items following the sorted group order
        vector<int> result;
        result.reserve(n);
        for (int grp : groupOrder) {
            for (int item : groupedItems[grp]) {
                result.push_back(item);
            }
        }
        
        return result;
    }
};