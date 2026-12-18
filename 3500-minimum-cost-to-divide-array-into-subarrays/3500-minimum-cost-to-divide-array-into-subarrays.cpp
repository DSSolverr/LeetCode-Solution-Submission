class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();
        vector<long long> N(n + 1), S(n + 1);
        for (int i = 0; i < n; i++)
            N[i + 1] = N[i] + nums[i];  // N[i] = sum(nums[:i])
        for (int i = n - 1; i >= 0; i--)
            S[i] = S[i + 1] + cost[i];  // S[i] = sum(cost[i:])

        struct Line { long long x, m, b; };  // y = m * x + b is the lowest one from this x
        auto ceilDiv = [](long long a, long long d) { return a / d + (a % d > 0); };
        vector<Line> hull;
        long long dp = 0;
        for (int i = 0, head = 0; i < n; i++) {
            long long m = S[i], b = dp + (k - N[i]) * m, at = 0;  // start i as a line
            while (!hull.empty()) {
                auto [x1, m1, b1] = hull.back();
                at = ceilDiv(b - b1, m1 - m);
                if (at > x1)
                    break;
                hull.pop_back();  // the new line gets below the last one before it ever wins
            }
            hull.push_back({at, m, b});

            long long x = N[i + 1];
            while (head + 1 < (int)hull.size() && hull[head + 1].x <= x)
                head++;  // the next line has taken over
            dp = hull[head].m * x + hull[head].b;
        }

        return dp;
    }
};