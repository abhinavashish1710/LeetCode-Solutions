class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {

        unordered_map<int, int> position;

        for (int i = 0; i < nums.size(); i++) {
            position[nums[i]] = i;
        }

        for (auto &op : operations) {
            int oldValue = op[0];
            int newValue = op[1];

            int idx = position[oldValue];

            nums[idx] = newValue;

            position[newValue] = idx;
            position.erase(oldValue);
        }

        return nums;
    }
};
