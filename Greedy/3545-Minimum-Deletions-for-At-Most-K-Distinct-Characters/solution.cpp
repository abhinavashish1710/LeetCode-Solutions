class Solution {
public:
    int minDeletion(string s, int k) {
        vector<int> freq(26, 0);

        // Count frequency of each character
        for (char ch : s) {
            freq[ch - 'a']++;
        }

        // Sort frequencies in ascending order
        sort(freq.begin(), freq.end());

        int distinct = 0;
        int deletions = 0;

        // Count characters having non-zero frequency
        for (int f : freq) {
            if (f > 0) {
                distinct++;
            }
        }

        // Remove characters with the smallest frequencies
        for (int i = 0; i < 26 && distinct > k; i++) {
            if (freq[i] > 0) {
                deletions += freq[i];
                distinct--;
            }
        }

        return deletions;
    }
};
