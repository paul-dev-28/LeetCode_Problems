class Solution {
public:
    vector<int> arrayChange(vector<int>& nums,vector<vector<int>>& operations)
    {
        unordered_map<int,int> mp;
        int n=nums.size();
        for(int i=0;i<n;i++)
            mp[nums[i]]=i;
        for(auto &op:operations)
        {
            int x=op[0],y=op[1];
            int idx=mp[x];
            nums[idx]=y;
            mp.erase(x);
            mp[y]=idx;
        }
        return nums;
    }
};