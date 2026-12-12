// Approach 1: using backtracking (k^n)
class Solution {
public:
    int n;
    int result = INT_MAX;

    void cookiePartition(int idx, int k, vector<int>& children, vector<int>& cookies) {

        // All cookie bags are distributed
        if(idx >= n) {
            // Unfairness is the maximum cookies received by any child
            int unfairness = *max_element(begin(children), end(children));
            result = min(result, unfairness);
            return;
        }
        //Because each recursion level is responsible for distributing one particular cookie bag among all possible children.
        int cookie = cookies[idx];

        // Try distributing the current cookie bag to every child
        for(int i = 0; i < k; i++) {

            children[i] += cookie; // Assign

            cookiePartition(idx + 1, k, children, cookies);

            children[i] -= cookie; // Backtrack
        }
    }

    int distributeCookies(vector<int>& cookies, int k) {
        n = cookies.size();

        // Initially, every child has zero cookies
        vector<int> children(k, 0);

        cookiePartition(0, k, children, cookies);

        return result;
    }
};

// Approach 2: Backtracking + pruning
class Solution {
public:
    int n;
    int result = INT_MAX;

    void cookiePartition(int idx, int k, vector<int>& children, vector<int>& cookies, int unfairness) {

        // Further distribution cannot improve the current best answer
        if(unfairness >= result) return;

        // All cookie bags are distributed
        if(idx == n) {
            result = min(result, unfairness);
            return;
        }

        int cookie = cookies[idx];

        for(int i = 0; i < k; i++) {

            // Assign the current cookie bag
            children[i] += cookie;

            cookiePartition(idx + 1, k, children, cookies, max(unfairness, children[i]));

            // Backtrack
            children[i] -= cookie;

            // Avoid exploring equivalent empty children
            if(children[i] == 0) break;
        }
    }

    int distributeCookies(vector<int>& cookies, int k) {
        n = cookies.size();

        // Distribute larger cookie bags first for better pruning
        sort(cookies.rbegin(), cookies.rend());

        vector<int> children(k, 0);

        cookiePartition(0, k, children, cookies, 0);

        return result;
    }
};
