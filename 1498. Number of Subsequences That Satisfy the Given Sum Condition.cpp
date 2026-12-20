class Solution {
public:
    int M = 1e9 + 7;

    int numSubseq(vector<int>& nums, int target) {

        // Sort to efficiently identify minimum and maximum elements
        sort(nums.begin(), nums.end());
        int n = nums.size();

        // Precompute powers of 2 to avoid repeated calculations
        vector<int> power(n);
        power[0] = 1;

        for(int i = 1; i < n; i++) {
            power[i] = (power[i - 1] * 2) % M;
        }

        int l = 0, r = n - 1;
        int ans = 0;

        while(l <= r) {

            // Check if minimum + maximum satisfies the condition
            if(nums[l] + nums[r] <= target) {

                // Remaining r-l elements have two choices: take or not take
                int diff = r - l;
                ans = (ans % M + power[diff]) % M;

                // Explore subsequences with the next minimum element
                l++;
            }
            else {
                // Current maximum is too large, reduce it
                r--;
            }
        }

        return ans;
    }
};
