class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        sort(nums.begin(),nums.end());
        int n=nums.size();
        long long a=0,b=0;
        for(int x:nums) {
            long long v=abs(1LL*x);
            if(v>=a) {
                b=a;
                a=v;
            }
            else if(v>b) b=v;
        }
        long long ans=100000LL*a*b;
        ans=max(ans,1LL*nums[n-1]*nums[n-2]*nums[n-3]);
        ans=max(ans,1LL*nums[n-1]*nums[0]*nums[1]);
        return ans;
    }
};