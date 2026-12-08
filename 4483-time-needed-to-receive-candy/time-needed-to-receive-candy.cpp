class Solution {
public:
    int candyDistribution(int numAdults,int numChildren)
    {
        int time=0;
        numChildren++;

        while(true)
        {
            int childBase=min(8,numChildren);
            int adultBase=min(4,numAdults);
            int childExtra=min(numChildren-childBase,4-adultBase);
            int adultExtra=min(numAdults-adultBase,8-childBase);

            if(childBase+childExtra==numChildren)
            {
                return time;
            }

            numChildren-=childBase+childExtra;
            numAdults-=adultBase+adultExtra;
            time+=5;
        }
    }
};