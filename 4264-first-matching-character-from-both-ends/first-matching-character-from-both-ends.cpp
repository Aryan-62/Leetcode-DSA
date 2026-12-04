#include <string>

class Solution {
public:
    int firstMatchingIndex(std::string s) {
        int n = s.length();
        
        // Check from the outside in; if n is odd, i == n / 2 checks the middle character with itself
        for (int i = 0; i <= n / 2; ++i) {
            if (s[i] == s[n - i - 1]) {
                return i;
            }
        }
        
        return -1;
    }
};