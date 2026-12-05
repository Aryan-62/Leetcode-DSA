#include <string>
#include <cmath>

class Solution {
public:
    std::string resultingString(std::string s) {
        std::string res;
        res.reserve(s.size());

        for (char c : s) {
            if (!res.empty()) {
                int diff = std::abs(res.back() - c);
                if (diff == 1 || diff == 25) {
                    res.pop_back();
                    continue;
                }
            }
            res.push_back(c);
        }

        return res;
    }
};