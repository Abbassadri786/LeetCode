class Solution {
private:
    int apnaLowerBound(int l, int r, vector<int>& potions, long long minPotion) {
        int possibleIndex = -1;

        while (l <= r) {
            int mid = l + (r - l) / 2;

            if (potions[mid] >= minPotion) {
                possibleIndex = mid;
                r = mid - 1;
            }
            else {
                l = mid + 1;
            }
        }

        return possibleIndex;
    }

public:
    vector<int> successfulPairs(vector<int>& spells, vector<int>& potions, long long success) {
        int m = spells.size();
        int n = potions.size();

        sort(potions.begin(), potions.end());

        vector<int> ans(m, 0);

        int maxPotion = potions[n - 1];

        for (int i = 0; i < m; i++) {
            int spell = spells[i];

            long long minPotion = (success + spell - 1) / spell;

            if (minPotion > maxPotion) {
                ans[i] = 0;
                continue;
            }

            int index = apnaLowerBound(0, n - 1, potions, minPotion);

            int count = n - index;
            ans[i] = count;
        }

        return ans;
    }
};
