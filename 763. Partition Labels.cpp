class Solution {
public:
    vector<int> partitionLabels(string s) {
        int n = s.length();

        // Store last occurrence of each character
        vector<int> last_index(26, 0);

        for(int i = 0; i < n; i++) {
            last_index[s[i] - 'a'] = i;
        }

        vector<int> ans;
        int j = 0, last_part = 0;

        for(int i = 0; i < n; i++) {

            // Extend current partition if required
            j = max(j, last_index[s[i] - 'a']);

            // Current partition is complete
            if(i == j) {
                ans.push_back(j - last_part + 1);
                last_part = j + 1;
            }
        }

        return ans;
    }
};
