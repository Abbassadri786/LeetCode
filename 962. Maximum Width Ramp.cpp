class Solution {
public:
    int maxWidthRamp(vector<int>& nums) {
        int n = nums.size();
        vector<int> rightMax(n);

        rightMax[n-1] = nums[n-1];

        // Store maximum element from current index to the right
        for(int i = n-2; i >= 0; i--) {
            rightMax[i] = max(nums[i], rightMax[i+1]);
        }

        int maxi = 0;
        int i = 0, j = 0;

        while(j < n) {

            // If a valid ramp is not possible, move left pointer
            while(i < j && nums[i] > rightMax[j]) {
                i++;
            }

            // Update maximum width
            maxi = max(maxi, j-i);

            j++;
        }

        return maxi;
    }
};
