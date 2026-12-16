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
