// Approach : 1 Normal Backtracking
class Solution {
public:
    int n;

    // Check whether the substring s[start...end] is a palindrome
    bool isPalindrome(const string& s, int start, int end) {
        while(start < end) {
            if(s[start] != s[end]) {
                return false;
            }
            start++;
            end--;
        }
        return true;
    }

    void backtrack(const string& s, int idx, vector<string>& curr, vector<vector<string>>& ans) {

        if(idx == n) {
            ans.push_back(curr);
            return;
        }
        
        for(int i = idx; i < n; i++) {

            if(isPalindrome(s, idx, i)) {

                // Take the current palindromic substring
                curr.push_back(s.substr(idx, i - idx + 1));

                // Partition the remaining string
                backtrack(s, i + 1, curr, ans);

                // Backtrack to explore other possible partitions
                curr.pop_back();
            }
        }
    }

    vector<vector<string>> partition(string s) {
        n = s.length();

        vector<vector<string>> ans;
        vector<string> curr;

        backtrack(s, 0, curr, ans);

        return ans;
    }
};


// Approach 2: Dp + backtracking optimzed using palindrome computation
class Solution {
public:
    int n;
    vector<vector<bool>> dp;

    void backtrack(const string& s, int idx, vector<string>& curr, vector<vector<string>>& ans) {

        // Entire string is partitioned
        if(idx == n) {
            ans.push_back(curr);
            return;
        }

        for(int i = idx; i < n; i++) {

            // Check palindrome in O(1) using precomputed DP
            if(dp[idx][i]) {
                curr.push_back(s.substr(idx, i - idx + 1));

                backtrack(s, i + 1, curr, ans);

                curr.pop_back(); // Backtrack
            }
        }
    }

    vector<vector<string>> partition(string s) {
        n = s.length();

        dp.assign(n, vector<bool>(n, false));

        // Precompute all palindromic substrings
        for(int i = n - 1; i >= 0; i--) {
            for(int j = i; j < n; j++) {
                if(s[i] == s[j] && (j - i <= 1 || dp[i+1][j-1])) {
                    dp[i][j] = true;
                }
            }
        }

        vector<vector<string>> ans;
        vector<string> curr;

        backtrack(s, 0, curr, ans);

        return ans;
    }
};

// for Understanding
// 1. s[i] == s[j] - The first and last characters must be equal. Otherwise, the substring cannot be a palindrome.

// 2. j - i <= 1 - Handles substrings of length 1 or 2. For these cases, we don't need to check the inner substring.

// 3. dp[i+1][j-1] - For substrings of length 3 or more, check whether the inner substring is already a palindrome.

