class Solution {
public:
    int solve(int i, int n, int k, vector<int>& arr) {

        if(i >= n) {
            return (k > 0) ? 1 : 0;
        }

        // Not Take
        int skip = solve(i + 1, n, k, arr);

        // Take
        int take = 0;

        if(arr[i] <= k) {
            take = solve(i + 1, n, k / arr[i], arr);
        }

        return skip + take;
    }

    int numOfSubsets(vector<int>& arr, int k) {
        int n = arr.size();

        // Exclude empty subset
        return solve(0, n, k, arr) - 1;
    }
};
