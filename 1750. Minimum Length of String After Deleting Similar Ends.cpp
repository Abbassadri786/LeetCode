// 2 pointer approach
class Solution {
public:
    int minimumLength(string s) {
        int l = 0, r = s.length() - 1;

        while(l < r && s[l] == s[r]) {
            char ch = s[l];

            // Remove matching characters from the left
            while(l <= r && s[l] == ch) {
                l++;
            }

            // Remove matching characters from the right
            while(l <= r && s[r] == ch) {
                r--;
            }
        }

        return r - l + 1;
    }
};
