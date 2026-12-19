class Solution {
public:
    int n;
    int t[201][1001];
    int solve(int idx, int target, vector<int>& nums){
        if(target == 0){
            return 1;
        }
        if(idx >= n || target < 0){
            return 0;
        }
        if(t[idx][target] != -1){
            return t[idx][target];
        }
        int cnt = 0;
        for(int i=idx; i<n; i++){
            int take_i = solve(0, target - nums[i], nums);
            cnt += take_i;
        }
        return t[idx][target] = cnt;
    }
    int combinationSum4(vector<int>& nums, int target) {
    n = nums.size();
    memset(t, -1, sizeof(t));
    return solve(0, target, nums);

    }
};

//Approach : 2 using take not take sum
class Solution {
public:
    int n;
    int t[201][1001];

    int solve(int idx, vector<int>& nums, int target) {

        // Base case: valid combination found
        if(target == 0) {
            return 1;
        }

        // Invalid combination or no elements left to explore
        if(idx >= n || target < 0) {
            return 0;
        }

        // Return previously computed result
        if(t[idx][target] != -1) {
            return t[idx][target];
        }

        // include current element and restart from index 0
        // to allow repetition and different orderings
        int take = solve(0, nums, target - nums[idx]);

        // skip current element and explore the next
        int not_take = solve(idx + 1, nums, target);

        // Store total valid combinations for the current state
        return t[idx][target] = not_take + take;
    }

    int combinationSum4(vector<int>& nums, int target) {
        n = nums.size();

        // Initialize memoization array
        memset(t, -1, sizeof(t));

        return solve(0, nums, target);
    }
};
