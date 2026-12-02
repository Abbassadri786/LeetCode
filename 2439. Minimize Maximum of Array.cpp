class Solution {
private:
    bool isValid(vector<int>& nums, int mid_max) {
        long long buffer = 0;

        for (int i = 0; i < nums.size(); i++) {
            // Available capacity after accommodating current element
            buffer += (long long)mid_max - nums[i];

            // Previous elements cannot accommodate the excess
            if (buffer < 0) {
                return false;
            }
        }
        return true;
    }

public:
    int minimizeArrayValue(vector<int>& nums) {
        int l = 0;
        int r = *max_element(begin(nums), end(nums));
        int result = r;

        // Binary search on the minimum possible maximum value
        while (l <= r) {
            int mid_max = l + (r - l) / 2;

            if (isValid(nums, mid_max)) {
                result = mid_max;
                r = mid_max - 1;
            }
            else {
                l = mid_max + 1;
            }
        }

        return result;
    }
};
