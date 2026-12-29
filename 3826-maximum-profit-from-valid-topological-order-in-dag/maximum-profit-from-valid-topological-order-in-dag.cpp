class Solution {
public:
    int maxProfit(int n,vector<vector<int>>& edges,vector<int>& score)
    {
        if(edges.empty())
        {
            sort(score.begin(),score.end());
            int ans=0;
            for(int i=0;i<n;i++)
                ans+=score[i]*(i+1);
            return ans;
        }
        int tot=1<<n;
        vector<int> pre(n,0);
        for(auto& e:edges)
            pre[e[1]]|=1<<e[0];
        vector<int> dp(tot,INT_MIN);
        dp[0]=0;
        for(int mask=0;mask<tot;mask++)
        {
            if(dp[mask]==INT_MIN)
                continue;
            int pos=__builtin_popcount(mask)+1;
            int rem=(tot-1)^mask;
            while(rem)
            {
                int u=__builtin_ctz(rem);
                rem&=rem-1;
                if((mask&pre[u])==pre[u])
                {
                    int nm=mask|(1<<u);
                    dp[nm]=max(dp[nm],dp[mask]+score[u]*pos);
                }
            }
        }
        return dp[tot-1];
    }
};
