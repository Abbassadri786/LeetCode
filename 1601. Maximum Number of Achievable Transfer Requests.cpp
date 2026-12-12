class Solution {
public:
    int m;
    int result = 0;

    void solve(int idx, int count, int n, vector<int>& resultant, vector<vector<int>>& requests) {

        // All requests have been processed
        if(idx >= m) {
            bool allZero = true;

            // Check if every building has zero net employee change
            for(auto &x : resultant) {
                if(x != 0) {
                    allZero = false;
                    break;
                }
            }

            if(allZero) {
                result = max(result, count);
            }

            return;
        }

        int from = requests[idx][0];
        int to = requests[idx][1];

        // Take the current request
        resultant[from]--;
        resultant[to]++;

        solve(idx + 1, count + 1, n, resultant, requests);

        // Backtrack: undo the current request
        resultant[from]++;
        resultant[to]--;

        // Do not take the current request
        solve(idx + 1, count, n, resultant, requests);
    }

    int maximumRequests(int n, vector<vector<int>>& requests) {
        m = requests.size();

        // Track net employee change for each building
        vector<int> resultant(n, 0);

        solve(0, 0, n, resultant, requests);

        return result;
    }
};
