class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        long long first = 0;
        long long second = 0;

        for (int num : nums) {
            long long val = abs((long long)num);

            if (val >= first) {
                second = first;
                first = val;
            }
            else if (val > second) {
                second = val;
            }
        }

        return 100000LL * first * second;
    }
};
