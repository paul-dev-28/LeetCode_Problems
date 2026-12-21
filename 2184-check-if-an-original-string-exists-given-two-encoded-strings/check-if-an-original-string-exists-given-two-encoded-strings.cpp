class Solution {
public:
    bool possiblyEquals(string s1,string s2)
    {
        int n=s1.size(),m=s2.size();
        vector<bitset<2000>> vis((n+1)*(m+1));
        auto dfs=[&](auto&& self,int i,int j,int d)->bool
        {
            if(i==n&&j==m)
                return d==0;
            if(vis[i*(m+1)+j].test(d+1000))
                return false;
            vis[i*(m+1)+j].set(d+1000);
            if(i<n&&isdigit(s1[i])&&d<=0)
            {
                int val=0;
                for(int k=i;k<n&&isdigit(s1[k]);k++)
                {
                    val=val*10+(s1[k]-'0');
                    if(self(self,k+1,j,d+val))
                        return true;
                }
            }
            else if(j<m&&isdigit(s2[j])&&d>=0)
            {
                int val=0;
                for(int k=j;k<m&&isdigit(s2[k]);k++)
                {
                    val=val*10+(s2[k]-'0');
                    if(self(self,i,k+1,d-val))
                        return true;
                }
            }
            else if(d==0)
                return i<n&&j<m&&s1[i]==s2[j]&&self(self,i+1,j+1,0);
            else if(d<0)
                return i<n&&self(self,i+1,j,d+1);
            else
                return j<m&&self(self,i,j+1,d-1);
            return false;
        };
        return dfs(dfs,0,0,0);
    }
};
