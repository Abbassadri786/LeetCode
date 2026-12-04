// Approach using Binary Search- cal mid using min and max of nums 
class Solution {
public:
    typedef long long ll;
    ll getSum(vector<int>& nums, vector<int>& cost, int target){
        ll result = 0;

        for(int i=0; i<nums.size(); i++){
            result += (ll)abs(nums[i] - target)* cost[i];
        }
        return result;
    }
    long long minCost(vector<int>& nums, vector<int>& cost) {
        ll ans = LLONG_MAX;

        int left = *min_element(begin(nums), end(nums));
        int right = *max_element(begin(nums), end(nums));

        while(left <= right){
            int mid = left + (right-left)/2;
// cost 1 and cost 2 will let me decide in which direction I need to go
            ll cost1 = getSum(nums, cost, mid);
            ll cost2 = getSum(nums, cost, mid+1);

            ans = min(ans, min(cost1, cost2));
            if(cost1 < cost2){
                right = mid - 1; 
            }
            else{
                left = mid + 1;
            }
        }

        return ans == LLONG_MAX ? 0 : ans;
    }
};
