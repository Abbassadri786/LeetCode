//Approach: Recursion + Backtracking + HashMap
class Solution {
public:
    int n;
    vector<string> ans;

    void solve(int idx, string& tmp, unordered_map<char, string>& mp, string& digits) {

        if(tmp.length() == n) {
            ans.push_back(tmp);
            return;
        }

        // Get all possible letters for the current digit
        char ch = digits[idx];
        string str = mp[ch];

        for(int i = 0; i < str.size(); i++) {

            // Choose a letter for the current digit
            tmp.push_back(str[i]);

            // Explore combinations for the remaining digits
            solve(idx + 1, tmp, mp, digits);

            // Backtrack to explore other possible letters
            tmp.pop_back();
        }
    }

    vector<string> letterCombinations(string digits) {
        n = digits.length();

        if(n == 0) {
            return {};
        }

        unordered_map<char, string> mp;
        mp['2'] = "abc";
        mp['3'] = "def";
        mp['4'] = "ghi";
        mp['5'] = "jkl";
        mp['6'] = "mno";
        mp['7'] = "pqrs";
        mp['8'] = "tuv";
        mp['9'] = "wxyz";

        string tmp = "";
        solve(0, tmp, mp, digits);

        return ans;
    }
};
