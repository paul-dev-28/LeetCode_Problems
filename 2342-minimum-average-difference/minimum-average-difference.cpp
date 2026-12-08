class Solution {
public:
    int minimumAverageDifference(vector<int>& nums)
    {
        int n=nums.size(),ans=0;
        long long sum=0,left=0,mn=LLONG_MAX;
        for(int x:nums)
            sum+=x;
        for(int i=0;i<n;i++)
        {
            left+=nums[i];
            long long a=left/(i+1);
            long long b=(i==n-1)?0:(sum-left)/(n-i-1);
            long long diff=abs(a-b);
            if(diff<mn)
            {
                mn=diff;
                ans=i;
            }
        }
        return ans;
    }
};