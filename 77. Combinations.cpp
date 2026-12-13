class Solution {
public:
    vector<vector<int>> ans;

    void solve(int start, int& n, int k, vector<int>& curr) {

        // Required number of elements selected
        if(k == 0) {
            ans.push_back(curr);
            return;
        }

        // No more numbers available
        if(start > n) {
            return;
        }

        for(int i = start; i <= n; i++) {

            curr.push_back(i); // Select current number

            // Explore numbers after the selected number
            solve(i + 1, n, k - 1, curr);

            curr.pop_back(); // Backtrack
        }
    }

    vector<vector<int>> combine(int n, int k) {
        vector<int> curr;

        solve(1, n, k, curr);

        return ans;
    }
};
