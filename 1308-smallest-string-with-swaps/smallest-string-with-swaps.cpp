#include <vector>
#include <string>
#include <numeric>
#include <algorithm>
#include <unordered_map>

using namespace std;

class DSU {
public:
    vector<int> parent;
    vector<int> rank;

    DSU(int n) : parent(n), rank(n, 0) {
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]); // Path compression
        }
        return parent[x];
    }

    void unite(int x, int y) {
        int rootX = find(x);
        int rootY = find(y);
        if (rootX != rootY) {
            // Union by rank
            if (rank[rootX] < rank[rootY]) {
                parent[rootX] = rootY;
            } else if (rank[rootX] > rank[rootY]) {
                parent[rootY] = rootX;
            } else {
                parent[rootY] = rootX;
                rank[rootX]++;
            }
        }
    }
};

class Solution {
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.length();
        DSU dsu(n);

        // 1. Build connected components from swap pairs
        for (const auto& pair : pairs) {
            dsu.unite(pair[0], pair[1]);
        }

        // 2. Group indices by their component root
        unordered_map<int, vector<int>> components;
        for (int i = 0; i < n; ++i) {
            components[dsu.find(i)].push_back(i);
        }

        // 3. Sort characters within each component and place them back
        string result = s;
        for (auto& [root, indices] : components) {
            string chars;
            chars.reserve(indices.size());
            for (int idx : indices) {
                chars.push_back(s[idx]);
            }

            // indices are already sorted since we iterated i from 0 to n - 1
            sort(chars.begin(), chars.end());

            for (size_t i = 0; i < indices.size(); ++i) {
                result[indices[i]] = chars[i];
            }
        }

        return result;
    }
};