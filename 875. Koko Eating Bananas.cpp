class Solution {
private:
    int findMax(vector<int>& piles){
        int maxi = INT_MIN;
        for(int x : piles){
            maxi = max(maxi, x);
        }
        return maxi;
    }

    long long hoursCal(vector<int>& piles, int hourly){
        long long totalHours = 0;
        for(int x : piles){
            totalHours += (x + hourly - 1) / hourly;  // safe integer ceil
        }
        return totalHours;
    }

public:
// Assuming an array of elements n = 1 to n = Max(nums[i])
    int minEatingSpeed(vector<int>& piles, int h) {
        int low = 1, high = findMax(piles);

        while(low <= high){
            int mid = low + (high - low) / 2;
            long long totalHours = hoursCal(piles, mid);

            if(totalHours <= h){
                high = mid - 1;
            }
            else{
                low = mid + 1;
            }
        }
        return low;
    }
};


// Approach : 2
class Solution {
private:
    bool canEatAll(vector<int>& piles, int rate, int target) {
        long long actualHours = 0;

        for(int &x : piles) {
            // Calculate hours required to finish the current pile
            actualHours += x / rate;

            // Extra hour required for remaining bananas
            if(x % rate != 0) {
                actualHours++;
            }
        }

        return actualHours <= target;
    }

public:
    int minEatingSpeed(vector<int>& piles, int h) {
        // Minimum and maximum possible eating speeds
        int l = 1;
        int r = *max_element(begin(piles), end(piles));

        // Binary search on possible eating speeds
        while(l < r) {
            int mid = l + (r - l) / 2;

            if(canEatAll(piles, mid, h)) {
                // Valid speed, try finding a smaller one
                r = mid;
            }
            else {
                // Current speed is insufficient, increase it
                l = mid + 1;
            }
        }

        return l;  // Minimum feasible eating speed
    }
};
