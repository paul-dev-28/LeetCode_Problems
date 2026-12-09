class Solution {
public:
    bool matchReplacement(string s,string sub,vector<vector<char>>& mappings)
    {
        bool can_map[128][128]={};
        for(int i=0;i<128;i++)
            can_map[i][i]=true;
        for(auto &m:mappings)
            can_map[(unsigned char)m[0]][(unsigned char)m[1]]=true;
        int n=s.size(),m=sub.size();
        for(int i=0;i<=n-m;i++)
        {
            int j=0;
            while(j<m && can_map[(unsigned char)sub[j]][(unsigned char)s[i+j]])
                j++;
            if(j==m) 
                return true;
        }
        return false;
    }
};