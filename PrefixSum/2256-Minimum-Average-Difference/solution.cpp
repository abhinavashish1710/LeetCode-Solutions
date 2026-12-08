class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size();

        long long totalSum = 0;

        for (int x : nums) {
            totalSum += x;
        }

        long long prefixSum = 0;
        long long suffixSum = totalSum;

        long long minDiff = LLONG_MAX;
        int answer = 0;

        for (int i = 0; i < n; i++) {

            prefixSum += nums[i];
            suffixSum -= nums[i];

            long long leftAvg = prefixSum / (i + 1);

            long long rightAvg = 0;

            if (i != n - 1) {
                rightAvg = suffixSum / (n - i - 1);
            }

            long long diff = abs(leftAvg - rightAvg);

            if (diff < minDiff) {
                minDiff = diff;
                answer = i;
            }
        }

        return answer;
    }
};
