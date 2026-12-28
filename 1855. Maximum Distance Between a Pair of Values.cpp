class Solution {
public:
    int maxDistance(vector<int>& nums1, vector<int>& nums2) {
        int n = nums1.size(), m = nums2.size();

        int i = 0, j = 0;
        int maxi = 0;

        while(i < n && j < m) {

            // Ensure j is never behind i
            if(j < i) {
                j = i;
                continue;
            }

            // Valid pair: nums1[i] <= nums2[j]
            if(nums1[i] <= nums2[j]) {
                maxi = max(maxi, j - i);
                j++;
            }
            else {
                // Current i cannot form a valid pair with this j
                i++;
            }
        }

        return maxi;
    }
};
