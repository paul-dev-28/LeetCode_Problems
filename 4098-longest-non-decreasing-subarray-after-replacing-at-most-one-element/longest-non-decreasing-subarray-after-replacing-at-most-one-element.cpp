class Solution {
public:
    int longestSubarray(vector<int>& nums)
    {
        int n=nums.size();
        vector<int> l(n,1),r(n,1);
        for(int i=1;i<n;i++)
            if(nums[i]>=nums[i-1])
                l[i]=l[i-1]+1;
        for(int i=n-2;i>=0;i--)
            if(nums[i]<=nums[i+1])
                r[i]=r[i+1]+1;
        int ans=0;
        for(int i=0;i<n;i++)
        {
            ans=max(ans,l[i]);
            ans=max(ans,r[i]);
            int x=(i>0?l[i-1]:0);
            int y=(i<n-1?r[i+1]:0);
            ans=max(ans,x+1);
            ans=max(ans,y+1);
            if(i>0 && i<n-1 && nums[i-1]<=nums[i+1])
                ans=max(ans,x+1+y);
        }
        return ans;
    }
};