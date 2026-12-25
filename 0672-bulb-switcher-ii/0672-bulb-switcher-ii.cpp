
class Solution {
public:
    int flipLights(int n, int presses) {
        int k = min(n, 3);

        unordered_set<int> states;

        // Try all 16 button parity combinations
        for (int mask = 0; mask < 16; mask++) {
            int cnt = __builtin_popcount(mask);

            // Check whether exactly 'presses' operations
            // can produce this parity combination
            if (cnt > presses ||
                (presses - cnt) % 2 != 0) {
                continue;
            }

            int state = 0;

            bool a = mask & 1;
            bool b = mask & 2;
            bool c = mask & 4;
            bool d = mask & 8;

            // Construct the first k bulb states
            for (int i = 1; i <= k; i++) {
                int on = 1 ^ a
                           ^ (i % 2 == 0 ? b : c)
                           ^ (i % 3 == 1 ? d : 0);

                if (on) {
                    state |= (1 << (i - 1));
                }
            }

            states.insert(state);
        }

        return states.size();
    }
};
