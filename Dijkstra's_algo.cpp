#include <bits/stdc++.h>

using namespace std;

class dijkstra
{
public:
    vector<int> distance(int V, vector<int,int> adj[], int s)
    {

        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

        vector<int> dis(V, 1e9);

        dis[s] = 0;
        pq.push({0, s});

        while (!pq.empty())
        {
            pair<int, int> it = pq.top();

            int adjdist = it.first;
            int node = it.second;
            pq.pop();

            if(adjdist>dis[node]) continue;

            for (auto &p : adj[node])
            {

                if (p.first + adjdist < dis[p.second])
                {
                    dis[p.second] = p.first + adjdist;
                    pq.push({dis[p.second], p.second});
                }
            }
        }

        return dis;
    }
};