#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size();
        int m = t.size();
        
        if (n > m) return false;
        
        // pref[i] = earliest index in t where s[0..i] finishes matching as a subsequence.
        // Initialized to m (meaning impossible to match).
        vector<int> pref(n, m);
        int j = 0;
        for (int i = 0; i < n && j < m; ++i) {
            while (j < m && t[j] != s[i]) {
                ++j;
            }
            if (j < m) {
                pref[i] = j;
                ++j;
            }
        }
        
        // Case 0: Zero replacements needed (s is already a subsequence of t)
        if (pref[n - 1] < m) return true;
        
        // suff[i] = latest index in t where s[i..n-1] starts matching as a subsequence.
        // Initialized to -1 (meaning impossible to match).
        vector<int> suff(n, -1);
        j = m - 1;
        for (int i = n - 1; i >= 0 && j >= 0; --i) {
            while (j >= 0 && t[j] != s[i]) {
                --j;
            }
            if (j >= 0) {
                suff[i] = j;
                --j;
            }
        }
        
        // Case 1: Try replacing s[i] for each i from 0 to n - 1
        for (int i = 0; i < n; ++i) {
            int left_bound = (i == 0) ? -1 : pref[i - 1];
            int right_bound = (i == n - 1) ? m : suff[i + 1];
            
            // Valid prefix & suffix matches exist, and at least 1 index lies between them in t
            if (left_bound < m && right_bound >= 0 && left_bound + 1 < right_bound) {
                return true;
            }
        }
        
        return false;
    }
};