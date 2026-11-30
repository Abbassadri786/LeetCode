class Solution {
private:
    bool possibleHai(vector<int>& time, long long givenTime, int totalTrips) {
        long long actualTrips = 0;

        for(auto &t : time) {
            // Trips completed by each bus within givenTime
            actualTrips += givenTime / t;

            // Early return to avoid unnecessary iterations
            if(actualTrips >= totalTrips) return true;
        }

        return false;
    }

public:
    long long minimumTime(vector<int>& time, int totalTrips) {
        long long l = 1;

        // Maximum time required if only the fastest bus operates
        long long r = (long long)*min_element(begin(time), end(time)) * totalTrips;

        while(l < r) {
            long long mid_time = l + (r - l) / 2;

            if(possibleHai(time, mid_time, totalTrips)) {
                //Why r = mid_time instead of r = mid_time - 1? Because we are searching for the minimum valid answer, not just any valid answer.
                r = mid_time;
            }
            else {
                // mid_time is insufficient, search for greater time
                l = mid_time + 1;
            }
        }

        return l;
    }
};
