class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs)
    {
        unordered_map<int,vector<int>> adj;
        unordered_map<int,int> in,out;
        for(auto &p:pairs)
        {
            adj[p[0]].push_back(p[1]);
            out[p[0]]++;
            in[p[1]]++;
        }
        int st=pairs[0][0];
        for(auto &[u,v]:out)
        {
            if(v>in[u])
            {
                st=u;
                break;
            }
        }
        stack<int>s;
        vector<int>path;
        s.push(st);
        while(!s.empty())
        {
            int u=s.top();
            if(!adj[u].empty())
            {
                int v=adj[u].back();
                adj[u].pop_back();
                s.push(v);
            }
            else
            {
                path.push_back(u);
                s.pop();
            }
        }
        reverse(path.begin(),path.end());
        vector<vector<int>>ans;
        for(int i=1;i<path.size();i++)
            ans.push_back({path[i-1],path[i]});
        return ans;
    }
};