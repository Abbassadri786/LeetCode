class Solution {
public:
    string reverseWords(string s) {
        int n = s.length();
        reverse(s.begin(), s.end());
        int l = 0, r = 0;
        int i = 0;

        while(i < n){
            // Skip extra spaces
            while(s[i] != ' ' && i < n){
                s[r++] = s[i++];
            }
            // Copy the current word to its correct position
            if(l < r){
                // Reverse the current word to restore its original order
                reverse(s.begin() + l, s.begin() + r);
                // Add a space only if there is room
                s[r] = ' ';
                r++;

                l = r;
            }
            i++;
        }

        s = s.substr(0, r-1);
        return s;
    }
};
