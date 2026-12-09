#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        // ASCII characters ('0'-'9', 'A'-'Z', 'a'-'z') all fit within 0..127
        bool canReplace[128][128] = {false};

        // Any character can match itself without replacement
        for (int c = 0; c < 128; ++c) {
            canReplace[c][c] = true;
        }

        // Record allowed directed replacements
        for (const auto& m : mappings) {
            canReplace[m[0]][m[1]] = true;
        }

        int n = s.size();
        int m = sub.size();

        // Try aligning sub at every possible starting index in s
        for (int i = 0; i <= n - m; ++i) {
            bool match = true;
            for (int j = 0; j < m; ++j) {
                if (!canReplace[sub[j]][s[i + j]]) {
                    match = false;
                    break;
                }
            }
            if (match) {
                return true;
            }
        }

        return false;
    }
};