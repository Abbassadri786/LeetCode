class Solution {
public:
    int startPoint(string &word, int n) {
        int i = 0;
        int j = 1;

        while(j < n) {
            int k = 0;

            // Compare characters starting from i and j
            while(j + k < n && word[i + k] == word[j + k]) {
                k++;
            }

            // If substring starting at j is lexicographically larger
            if(j + k < n && word[j + k] > word[i + k]) {
                i = j;
                j = j + 1;
            }
            else {
                // Skip starting positions already ruled out
                j = j + k + 1;
            }
        }

        return i;
    }

    string answerString(string word, int numFriends) {
        int n = word.length();

        // Only one friend: entire string is the answer
        if(numFriends == 1) {
            return word;
        }

        int i = startPoint(word, n);

        // Maximum allowed length of a substring
        int longestPossible = n - (numFriends - 1);

        int canPossible = min(longestPossible, n - i);

        return word.substr(i, canPossible);
    }
};
