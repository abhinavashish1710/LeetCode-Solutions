class Solution {
public:
    string s1, s2;
    unordered_set<long long> failed;

    bool dfs(int i, int j, int diff) {
        int n = s1.size();
        int m = s2.size();

        if (i == n && j == m) {
            return diff == 0;
        }

        long long key = ((long long)i * 41 + j) * 40001
                        + (diff + 20000);

        if (failed.count(key)) {
            return false;
        }

        if (i < n && isdigit(s1[i])) {
            int num = 0;

            for (int k = i; k < n && k < i + 3 &&
                            isdigit(s1[k]); k++) {

                num = num * 10 + (s1[k] - '0');

                if (dfs(k + 1, j, diff + num)) {
                    return true;
                }
            }
        }

        if (j < m && isdigit(s2[j])) {
            int num = 0;

            for (int k = j; k < m && k < j + 3 &&
                            isdigit(s2[k]); k++) {

                num = num * 10 + (s2[k] - '0');

                if (dfs(i, k + 1, diff - num)) {
                    return true;
                }
            }
        }

        if (diff > 0 && j < m && isalpha(s2[j])) {
            if (dfs(i, j + 1, diff - 1)) {
                return true;
            }
        }

        if (diff < 0 && i < n && isalpha(s1[i])) {
            if (dfs(i + 1, j, diff + 1)) {
                return true;
            }
        }

        if (diff == 0 && i < n && j < m &&
            isalpha(s1[i]) && isalpha(s2[j]) &&
            s1[i] == s2[j]) {

            if (dfs(i + 1, j + 1, 0)) {
                return true;
            }
        }

        failed.insert(key);
        return false;
    }

    bool possiblyEquals(string s1, string s2) {
        this->s1 = s1;
        this->s2 = s2;

        failed.clear();

        return dfs(0, 0, 0);
    }
};
