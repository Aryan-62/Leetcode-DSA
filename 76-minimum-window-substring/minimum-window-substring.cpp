#include <string>
#include <vector>
#include <climits>

using namespace std;

class Solution {
public:
    string minWindow(string s, string t) {
        if (s.empty() || t.empty() || s.length() < t.length()) {
            return "";
        }

        // Frequency map for ASCII characters
        vector<int> need(128, 0);
        for (char c : t) {
            need[c]++;
        }

        int left = 0, right = 0;
        int required = t.length(); // Total characters still needed to form a valid window
        int minLen = INT_MAX;
        int startIdx = 0;

        while (right < s.length()) {
            // Expand the window by including s[right]
            if (need[s[right]] > 0) {
                required--;
            }
            need[s[right]]--;
            right++;

            // Contract the window from the left while it remains valid
            while (required == 0) {
                if (right - left < minLen) {
                    minLen = right - left;
                    startIdx = left;
                }

                // Remove s[left] from the window
                need[s[left]]++;
                if (need[s[left]] > 0) {
                    required++;
                }
                left++;
            }
        }

        return minLen == INT_MAX ? "" : s.substr(startIdx, minLen);
    }
};