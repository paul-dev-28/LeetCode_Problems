class Solution {
    struct Range {
        int l,r,val;
    };
    // Range-add, range-sum Fenwick Tree
    template<class T>
    struct BIT {
        int n;
        vector<T> t1,t2;
        BIT(int n):n(n),t1(n+2,0),t2(n+2,0){}
        void update(vector<T>& t,int i,T v)
        {
            for(;i<=n;i+=i&-i)
                t[i]+=v;
        }
        T query(const vector<T>& t,int i)
        {
            T s=0;
            for(;i>0;i-=i&-i)
                s+=t[i];
            return s;
        }
        void add(int l,int r,T v)
        {
            update(t1,l,v);
            update(t1,r+1,-v);
            update(t2,l,v*(l-1));
            update(t2,r+1,-v*r);
        }
        T pref(int i)
        {
            return query(t1,i)*i-query(t2,i);
        }
        T sum(int l,int r)
        {
            return pref(r)-pref(l-1);
        }
    };
public:
    double extremumRatioSum(vector<int>& nums)
    {
        int n=nums.size();
        // maxBit[j] = max in [j..pos], invMinBit[j] = 1 / min in [j..pos]
        BIT<long long> maxBit(n);
        BIT<double> invMinBit(n);
        vector<Range> mxStack,mnStack;
        double curSum=0.0,ans=0.0;
        for(int i=0;i<n;i++)
        {
            int pos=i+1,val=nums[i];
            // 1. Update maxes using old 1/min values
            int start=pos;
            while(!mxStack.empty()&&mxStack.back().val<=val)
            {
                auto[l,r,v]=mxStack.back();
                mxStack.pop_back();
                if(v<val)
                {
                    long long diff=(long long)val-v;
                    curSum+=diff*invMinBit.sum(l,r);
                    maxBit.add(l,r,diff);
                }
                start=l;
            }
            mxStack.push_back({start,pos,val});
            maxBit.add(pos,pos,val);
            // 2. Update 1/mins using updated max values
            start=pos;
            while(!mnStack.empty()&&mnStack.back().val>=val)
            {
                auto[l,r,v]=mnStack.back();
                mnStack.pop_back();
                if(v>val)
                {
                    double diff=1.0/val-1.0/v;
                    curSum+=diff*maxBit.sum(l,r);
                    invMinBit.add(l,r,diff);
                }
                start=l;
            }
            mnStack.push_back({start,pos,val});
            invMinBit.add(pos,pos,1.0/val);
            // 3. Single-element subarray [pos, pos] has ratio 1
            curSum+=1.0;
            ans+=curSum;
        }
        return ans;
    }
};
