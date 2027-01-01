// approach 1: Take / Not Take recursion using extra vector
class Solution {
public:
    int maxScore;
    void solve(int i, vector<int>& score, vector<string>& words, int currScore, vector<int>& freq) {

        // All words processed: update maximum score
        if(i >= words.size()) {
            maxScore = max(maxScore, currScore);
            return;
        }

        // Take: check whether the current word can be formed
        vector<int> tmpFreq = freq;
        int tmpScore = 0;
        int j = 0;

        while(j < words[i].length()) {
            char ch = words[i][j];

            // Use one available occurrence of this character
            tmpFreq[ch - 'a']--;

            // Add the character's score
            tmpScore += score[ch - 'a'];

            // Not enough occurrences of this character
            if(tmpFreq[ch - 'a'] < 0) {
                break;
            }

            j++;
        }

        // Take the word only if all its characters are available
        if(j == words[i].length()) {
            solve(i + 1, score, words, currScore + tmpScore, tmpFreq);
        }

        // Not Take: skip the current word
        solve(i + 1, score, words, currScore, freq);
    }

    int maxScoreWords(vector<string>& words, vector<char>& letters, vector<int>& score) {

        vector<int> freq(26, 0);
        maxScore = 0;

        // Count available occurrences of each character
        for(int i = 0; i < letters.size(); i++) {
            freq[letters[i] - 'a']++;
        }

        solve(0, score, words, 0, freq);

        return maxScore;
    }
};

// approach 2: w/o using extra fre vector space, 100% optimized
class Solution {
public:
    int maxScore;

    void solve(int i, vector<int>& score, vector<string>& words, int currScore, vector<int>& freq) {

        if(i >= words.size()) {
            maxScore = max(maxScore, currScore);
            return;
        }

        // Take: check whether the current word can be formed
        int tmpScore = 0;
        bool canTake = true;

        for(char ch : words[i]) {
            freq[ch - 'a']--;
            tmpScore += score[ch - 'a'];

            // Not enough occurrences of this character
            if(freq[ch - 'a'] < 0) {
                canTake = false;
            }
        }

        // Take the word only if all characters are available
        if(canTake) {
            solve(i + 1, score, words, currScore + tmpScore, freq);
        }

        // Backtrack: restore the frequencies of the current word
        for(char ch : words[i]) {
            freq[ch - 'a']++;
        }

        // Not Take: skip the current word
        solve(i + 1, score, words, currScore, freq);
    }

    int maxScoreWords(vector<string>& words, vector<char>& letters, vector<int>& score) {
        vector<int> freq(26, 0);
        maxScore = 0;

        // Count available occurrences of each character
        for(char ch : letters) {
            freq[ch - 'a']++;
        }

        solve(0, score, words, 0, freq);

        return maxScore;
    }
};
