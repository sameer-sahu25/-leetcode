class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();

        vector<int> L(n, 2), R(n, 2);

        L[0] = 1;
        R[n - 1] = 1;

        for (int i = 2; i < n; i++) {
            if (nums[i] - nums[i - 1] ==
                nums[i - 1] - nums[i - 2]) {
                L[i] = L[i - 1] + 1;
            }
        }

        for (int i = n - 3; i >= 0; i--) {
            if (nums[i + 1] - nums[i] ==
                nums[i + 2] - nums[i + 1]) {
                R[i] = R[i + 1] + 1;
            }
        }

        int ans = 2;

        for (int i = 0; i < n; i++) {
            ans = max({ans, L[i], R[i]});

            if (i == 0) {
                ans = max(ans, 1 + R[1]);
                continue;
            }

            if (i == n - 1) {
                ans = max(ans, 1 + L[n - 2]);
                continue;
            }

            ans = max(ans, L[i - 1] + 1);
            ans = max(ans, R[i + 1] + 1);

            int diff = nums[i + 1] - nums[i - 1];

            if (diff % 2 != 0)
                continue;

            int d = diff / 2;

            int leftLen = 1;
            int rightLen = 1;

            if (i >= 2 &&
                nums[i - 1] - nums[i - 2] == d) {
                leftLen = L[i - 1];
            }

            if (i + 2 < n &&
                nums[i + 2] - nums[i + 1] == d) {
                rightLen = R[i + 1];
            }

            ans = max(ans, leftLen + 1 + rightLen);
        }

        return ans;
    }
};