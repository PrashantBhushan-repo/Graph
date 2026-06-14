#include <bits/stdc++.h>

using namespace std;

class solution
{
public:
    Dsu dsu(n *n);

    1 1 1 1 0 1 0 1 1 0 1 0

        ["1", "1", "0", "0", "0"],
        [ "1", "1", "0", "0", "0" ],
        [ "0", "0", "1", "0", "0" ],
        [ "0", "0", "0", "1", "1" ]

        // 2-vis(n)
        //

        for (int)
    {
        for ()
        {
            if (!vis[i][j])
            {
               
                int r = i;
                int c = j;
                vis[i][j] = 1 for (int i = 0; i < 4; i++) int dr = r + dr[i];
                int dc = c + dr[j];
                if (dr > 0 && grid[i][j]==1)
                    dsu.union(r + n * j, dr + n * dc);
            }
        }

        for(int i=0 ;i<n;i++)
        {'
            if(dsu.parent(i)==i) cnt++;
    '}
         return cnt;
    }
};
