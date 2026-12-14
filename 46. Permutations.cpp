class Solution {
public:
    int n;
    void solve(vector<bool>& visited, vector<int>& nums, vector<int>& curr, vector<vector<int>>& ans) {

        // Base case: a complete permutation is formed
        if(curr.size() == n) {
            ans.push_back(curr);
            return;
        }

        for(int i = 0; i < n; i++) {
            if(!visited[i]) {
                visited[i] = true;
                curr.push_back(nums[i]);

                // Explore permutations with the current choice
                solve(visited, nums, curr, ans);

                // Backtrack: undo the choice for other permutations
                visited[i] = false;
                curr.pop_back();
            }
        }
    }

    vector<vector<int>> permute(vector<int>& nums) {
        n = nums.size();
        vector<vector<int>> ans;
        vector<int> curr;

        // Track elements used in the current permutation
        vector<bool> visited(n, false);

        solve(visited, nums, curr, ans);
        return ans;
    }
};
