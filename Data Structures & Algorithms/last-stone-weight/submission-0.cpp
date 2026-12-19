class Solution {
public:
    int lastStoneWeight(vector<int>& stones) {
        sort(stones.begin(), stones.end());

        while(stones.size() > 1) {
            int n = stones.size();

            int first = stones[n-1];
            int second = stones[n-2];

            stones.pop_back();
            stones.pop_back();

            if(first != second) {
                stones.push_back(first - second);
            }

            sort(stones.begin(), stones.end());
        }

        if(stones.empty()) {
            return 0;
        }

        return stones[0];
    }
};