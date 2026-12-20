class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int n = nums.size();

        auto sumExtrema = [&](bool isMax) -> long long {
            stack<int> st;
            long long total = 0;

            for (int right = 0; right <= n; ++right) {
                while (!st.empty() && (right == n || 
                      (isMax ? nums[st.top()] < nums[right] : nums[st.top()] > nums[right]))) {
                    int mid = st.top();
                    st.pop();
                    int left = st.empty() ? -1 : st.top();
                    total += 1LL * nums[mid] * (mid - left) * (right - mid);
                }
                st.push(right);
            }
            return total;
        };

        return sumExtrema(true) - sumExtrema(false);
    }
};
