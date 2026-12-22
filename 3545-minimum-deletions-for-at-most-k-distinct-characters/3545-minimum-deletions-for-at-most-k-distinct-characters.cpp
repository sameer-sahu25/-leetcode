class Solution {
public:
    int minDeletion(string s, int k) {
        unordered_map<char,int>freq;
        for(char c:s) {
            freq[c]++;

        }
        vector<int>v;
        for(auto it:freq) { 
            v.push_back(it.second);
        }

        sort(v.begin(),v.end());
        int deletion =0;
        while (v.size()>k) {
            deletion+=v.front();
            v.erase(v.begin());
        }
        return deletion;
    }
};