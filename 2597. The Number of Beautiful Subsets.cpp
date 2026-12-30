class Solution {
public:
    int K;
    int res;

    void solve(int idx, vector<int>& nums, unordered_map<int, int>& mp) {

        // All elements processed: one valid subset found
        if(idx >= nums.size()) {
            res++;
            return;
        }

        // Not Take: skip the current element
        solve(idx + 1, nums, mp);

        // Take: select current element only if
        // nums[idx] - K and nums[idx] + K are not already selected
        if(!mp[nums[idx] - K] && !mp[nums[idx] + K]) {

            // Mark current number as selected
            mp[nums[idx]]++;

            // Explore the next element
            solve(idx + 1, nums, mp);

            // Backtrack: remove current number from the subset
            mp[nums[idx]]--;
        }
    }

    int beautifulSubsets(vector<int>& nums, int k) {
        K = k;
        res = 0;

        // Stores the frequency of numbers selected in the current subset
        unordered_map<int, int> mp;

        solve(0, nums, mp);

        // Exclude the empty subset
        return res - 1;
    }
};
