// APPROACH 1 USING SET
class Solution {
public:
    int removeDuplicates(vector<int>& nums) {
    set<int> s; 
        for(int i =0; i<nums.size(); i++)
        {
            s.insert(nums[i]);
        }
        
        int ans = s.size();
        nums.clear();
        for(auto i:s)
        {
           //int k = *i;
           nums.push_back(i);
        }
        return ans;
    }
};

// APPROACH 2 USING VARIABLE J TO COMPARE WITH CURR
class Solution {
public:
    int removeDuplicates(vector<int>& nums) {
        int n = nums.size();
        int i = 0;
        int j = 1;

        while(j < n){
            if(nums[i] != nums[j]){
                swap(nums[i+1], nums[j]);
                i++;
            }
            j++;
        }
        return i+1;
    }
};
