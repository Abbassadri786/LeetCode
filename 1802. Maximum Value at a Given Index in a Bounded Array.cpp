// By the Approach Binary Search + AP formula -> o(log(maxSum))
class Solution {
public:
    typedef long long ll;

    ll getSum(ll count, ll x) {
        // Sum of decreasing sequence: (x-1) + (x-2) + ... + (x-count)
        ll sum = (count * x) - (count * (count + 1) / 2);
        return sum;
    }

    int maxValue(int n, int index, int maxSum) {
        int l = 1;
        int r = maxSum;

        int result = 0;

        while (l <= r) {
            ll mid_val = l + (r - l) / 2;

            // Calculate left-side sum
            ll left_count = min((ll)index, mid_val - 1);
            ll leftSum = getSum(left_count, mid_val);
            leftSum += max(0LL, index - mid_val + 1); // extra 1s if any

            // Calculate right-side sum
            ll right_count = min((ll)n - index - 1, mid_val - 1);
            ll rightSum = getSum(right_count, mid_val);
            rightSum += max(0LL, n - index - mid_val); // extra 1s if any

            ll totalSum = leftSum + mid_val + rightSum;

            // Check if current maximum value is achievable
            if (totalSum <= maxSum) {
                result = mid_val;
                l = mid_val + 1;
            }
            else {
                r = mid_val - 1;
            }
        }

        return result;
    }
};
