class Solution {
public:
    int minimumBuckets(string hamsters) {
        int n = hamsters.size();
        vector<int> food(n, 0);
        for (int i = 0; i < n; i++) {
            if (hamsters[i] == 'H') {
                if (i > 0 && food[i-1]) continue;
                if (i < n-1 && hamsters[i+1] == '.') food[i+1] = 1;
                else if (i > 0 && hamsters[i-1] == '.') food[i-1] = 1;
                else return -1;
            }
        }
        return accumulate(food.begin(), food.end(), 0);
    }
};