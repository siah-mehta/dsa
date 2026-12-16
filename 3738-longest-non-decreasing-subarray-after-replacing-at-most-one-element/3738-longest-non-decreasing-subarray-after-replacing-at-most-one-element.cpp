
class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();

        vector<int> left(n, 1);
        vector<int> right(n, 1);

        // Step 1: Prefix DP
        for (int i = 1; i < n; i++) {
            if (nums[i] >= nums[i - 1]) {
                left[i] = left[i - 1] + 1;
            }
        }

        // Step 2: Suffix DP
        for (int i = n - 2; i >= 0; i--) {
            if (nums[i] <= nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            }
        }

        // Step 3: Initially, consider no replacement
        int ans = *max_element(left.begin(), left.end());

        // Step 4: Try replacing every index
        for (int i = 0; i < n; i++) {
            int l = (i > 0) ? left[i - 1] : 0;
            int r = (i < n - 1) ? right[i + 1] : 0;

            int curr;

            if (i > 0 && i < n - 1 &&
                nums[i - 1] <= nums[i + 1]) {
                curr = l + 1 + r;
            } else {
                curr = max(l, r) + 1;
            }

            ans = max(ans, curr);
        }

        return ans;
    }
};
