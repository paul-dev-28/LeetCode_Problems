class Solution {
public:
    vector<int> parent,size;
    int find(int x)
    {
        if(parent[x]==x) return x;
        return parent[x]=find(parent[x]);
    }
    bool unite(int x,int y)
    {
        x=find(x);
        y=find(y);
        if(x==y) return false;
        if(size[x]<size[y]) swap(x,y);
        parent[y]=x;
        size[x]+=size[y];
        return true;
    }
    int minOperations(vector<int>& nums)
    {
        int n=nums.size();
        unordered_map<int,int> mp;
        int id=0;
        for(int x:nums)
        {
            if(!mp.count(x))
            {
                mp[x]=id++;
            }
        }
        parent.resize(id);
        size.assign(id,1);
        iota(parent.begin(),parent.end(),0);
        int ans=0;
        for(int i=0;i<n/2;i++)
        {
            if(unite(mp[nums[i]],mp[nums[n-1-i]]))
            {
                ans++;
            }
        }
        return ans;
    }
};