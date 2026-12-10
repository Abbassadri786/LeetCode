class Solution {
public:
    int n;

    void subSequence(vector<int>& nums, int idx, vector<int>& tmp, vector<vector<int>>& ans) {

        // Store valid subsequences of length at least 2
        if(tmp.size() > 1) {
            ans.push_back(tmp);
        }

        // Avoid selecting duplicate values at the same recursion level
        unordered_set<int> st;

        for(int i = idx; i < n; i++) {

            // Maintain non-decreasing order and avoid duplicates
            if((tmp.empty() || nums[i] >= tmp.back()) &&
               st.find(nums[i]) == st.end()) {

                st.insert(nums[i]);
                
                tmp.push_back(nums[i]);
                // Explore elements after the selected index
                subSequence(nums, i + 1, tmp, ans);
                tmp.pop_back(); // Backtrack

            }
        }
    }

    vector<vector<int>> findSubsequences(vector<int>& nums) {
        n = nums.size();

        vector<vector<int>> ans;
        vector<int> tmp;

        subSequence(nums, 0, tmp, ans);

        return ans;
    }
};
