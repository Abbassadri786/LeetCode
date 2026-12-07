class Solution {
public:
    double isPossible(vector<int>& dist, int mid_speed) {
        double time = 0.0;
        int n = dist.size();

        // Round up travel time for all trains except the last
        for(int i = 0; i < n - 1; i++) {
            double t = (double)dist[i] / mid_speed;
            time += ceil(t);
        }

        // No waiting time after the last train
        time += (double)dist[n - 1] / mid_speed;

        return time;
    }

    int minSpeedOnTime(vector<int>& dist, double hour) {
        int l = 1;
        int r = 1e7;
        int ans = -1;

        // Binary search for the minimum valid speed
        while(l <= r) {
            int mid_speed = l + (r - l) / 2;
// we need to look for min value
            if(isPossible(dist, mid_speed) <= hour) {
                ans = mid_speed;
                r = mid_speed - 1;
            }
            else {
                l = mid_speed + 1;
            }
        }

        return ans;
    }
};
