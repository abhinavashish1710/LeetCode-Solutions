class Solution {
public:
    int flipLights(int n, int presses) {
        n = min(n, 6);

        unordered_set<int> states;
        states.insert((1 << n) - 1);

        for (int p = 0; p < presses; p++) {
            unordered_set<int> next;

            for (int mask : states) {

                next.insert(mask ^ ((1 << n) - 1));

                int even = 0;
                for (int i = 1; i < n; i += 2) {
                    even |= (1 << i);
                }
                next.insert(mask ^ even);

                int odd = 0;
                for (int i = 0; i < n; i += 2) {
                    odd |= (1 << i);
                }
                next.insert(mask ^ odd);

                int pattern = 0;
                for (int i = 0; i < n; i += 3) {
                    pattern |= (1 << i);
                }
                next.insert(mask ^ pattern);
            }

            states = next;
        }

        return states.size();
    }
};
