// 1) in un-iderected graph:-

#include <iostream>
#include <bits/stdc++.h>

using namespace std;

class cycle
{
public:
    bool dfs(int node, int parent, vector<int> &vis, vector<vector<int>> &adj)
    {
        vis[node] = 1;

        for (auto &neigh : adj[node])
        {
            if (!vis[neigh])
            {
                if (dfs(neigh, node, vis, adj) == true)
                    return true;
            }
            else if (neigh != parent)
                return true;
        }
        return false;
    }
    bool hascycle(int v, vector<vector<int>> &adj)
    {
        vector<int> vis(v, 0);
        for (int i = 0; i < v; i++)
        {
            if (!vis[i])
            {
                if (dfs(i, -1, vis, adj))
                    return true;
            }
        }

        return false;
    }
};

// cycle dectection using bfs:-

class cycle
{
public:
    bool hascycle(int v, vector<vector<int>> &adj)
    {
        vector<int> vis(v, 0);

        // take case of disconneted gaph also may be in other ocmponet cycle possibel:-

        for (int i = 0; i < v; i++)
        {
            if (!vis[i])
            {
                queue<pair<int, int>> q;
                q.push({i, -1});

                vis[i] = 1;

                while (!q.empty())
                {
                    pair<int, int> p = q.front();
                    int node = p.first;
                    int parent = p.second;
                    q.pop();

                    for (auto &neigh : adj[node])
                    {
                        if (!vis[neigh])
                        {
                            q.push({neigh, node});
                            vis[neigh] = 1;
                        }
                        else if (neigh != parent)
                            return true;
                    }
                }
            }
        }

        return false;
    }
};

// cycle detection using dsu in un-directed grpah:-

class DSU
{

public:
    vector<int> parent;
    vector<int> rank;

    DSU(int v)
    {
        parent.resize(v + 1);
        rank.resize(v + 1, 0);
        for (int i = 0; i <= v; i++)
        {
            parent[i] = i;
        }
    }
    int find(int node)
    {
        if (node == parent[node])
            return node;
        return parent[node] = find(parent[node]);
    }
    void Unionbyrank(int u, int v)
    {
        int pu = find(u);
        int pv = find(v);

        if (pu == pv)
            return;

        if (rank[pu] > rank[pv])
            parent[pv] = pu;
        else if (rank[pu] < rank[pv])
            parent[pu] = pv;
        else
        {
            parent[pu] = pv;
            rank[pv]++;
        }
    }
};

bool iscycle(int v, vector<vector<int>> edges)
{
    DSU dsu(v);
    for (auto &e : edges)
    {
        int u = e[0];
        int w = e[1];

        if (dsu.find(u) == dsu.find(w))
            return true;

        dsu.Unionbyrank(u, w);
    }

    return false;
}