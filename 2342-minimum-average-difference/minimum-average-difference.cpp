#include <vector>
#include <numeric>
#include <cmath>
#include <climits>

using namespace std;

class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size();
        long long total_sum = 0;
        for (int num : nums) {
            total_sum += num;
        }
        
        long long prefix_sum = 0;
        long long min_diff = LLONG_MAX;
        int min_index = 0;
        
        for (int i = 0; i < n; ++i) {
            prefix_sum += nums[i];
            
            long long left_avg = prefix_sum / (i + 1);
            long long right_sum = total_sum - prefix_sum;
            long long right_avg = (i == n - 1) ? 0 : right_sum / (n - i - 1);
            
            long long diff = abs(left_avg - right_avg);
            
            if (diff < min_diff) {
                min_diff = diff;
                min_index = i;
            }
        }
        
        return min_index;
    }
};