class Solution {
public:
    int minRemoval(vector<int>& nums, int k) {
        int n = nums.size();

        sort(nums.begin(), nums.end());

        // Find the largest valid window
        int i = 0, j = 0;
        int maxi = 0;

        while(j < n) {

            // Shrink window until max <= min * k
            while(1LL * nums[j] > 1LL * k * nums[i]) {
                i++;
            }

            // Update maximum valid window size
            maxi = max(maxi, j - i + 1);

            j++;
        }

        // Remove all elements outside the largest valid window
        return n - maxi;
    }
};
