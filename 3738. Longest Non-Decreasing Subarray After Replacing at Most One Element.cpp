class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();

        int prevSubarrayLen = 0;
        int i = 0;

        int res = 1;

        while(i < n) {
            int j = i;

            // Find the current non-decreasing subarray
            while(j + 1 < n && nums[j] <= nums[j + 1]) {
                j++;
            }

            int len = j - i + 1;

            // We can replace one element to extend this subarray by 1
            res = max(res, min(len + 1, n));

            // Check whether current and previous subarrays can be merged
            // by replacing the element between them
            if(i >= 2) {

                // Can we replace nums[i-1] so the left and right connect?
                bool changeLeft = nums[i - 2] <= nums[i];

                // Can we replace nums[i] so the left and right connect?
                bool changeCurr = (i + 1 < n) && (nums[i - 1] <= nums[i + 1]);
                //We check both sides because the one allowed replacement can happen either at the end of the previous subarray or at the beginning of the current subarray.
                if(changeLeft || changeCurr) {
                    res = max(res, prevSubarrayLen + len);
                }
            }

            // Store current subarray length for the next iteration
            prevSubarrayLen = len;

            // Move to the next non-decreasing subarray
            i = j + 1;
        }

        return res;
    }
};
