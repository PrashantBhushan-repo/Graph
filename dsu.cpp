#include <bits/stdc++.h>

using namespace std;

class DSU
{
public:
    vector<int> parent;
    vector<int> rank;
    vector<int> size;
    DSU(int n)
    {
        rank.resize(n + 1, 0);
        parent.resize(n + 1);
        size.resize(n + 1, 1); // it-self each node has size 1

        for (int i = 0; i <= n; i++)
        {
            parent[i] = i;
        }
    }

    int find(int node)
    {
        if (parent[node] == node)
            return node;

        return parent[node] = find(parent[node]);
    }

    void Unionbyrank(int a, int b)
    {
        int utp_a = find(a);
        int utp_b = find(b);

        if (utp_a == utp_b)
            return;

        if (rank[utp_a] > rank[utp_b])
            parent[utp_b] = utp_a;
        else if (rank[utp_a] < rank[utp_b])
            parent[utp_a] = utp_b;
        else
        {
            parent[utp_a] = utp_b;
            rank[utp_b]++;
        }
    }
    void Unionbysize(int u, int v)
    {
        int pu = find(u);
        int pv = find(v);

        if (pu == pv)
            return;

        if (size[pu] > size[pv])
        {
            size[pu] += size[pv];
            parent[pv] = pu;
        }
        else
        {
            size[pv] += size[pu];
            parent[pu] = pv;
        }
    }
};

int main()
{
    DSU dsu(7);

    // dsu.Unionbyrank(1, 2);
    // dsu.Unionbyrank(2, 3);
    // dsu.Unionbyrank(4, 5);
    // dsu.Unionbyrank(6, 7);
    // dsu.Unionbyrank(5, 6);

    // cout << "check wheather 3 and 7 belongs to same set or not:-" << endl;

    // if (dsu.find(3) == dsu.find(7))
    //     cout << "yes both are in same set" << endl;
    // else
    //     cout << "both are in differnt set" << endl;

    // dsu.Unionbyrank(3, 7);

    // cout << "after doing dsu by rank now chekc wherater both belongs to same set or not" << endl;

    // if (dsu.find(3) == dsu.find(7))
    //     cout << "yes both belongs to same set" << endl;
    // else
    //     cout << "both belongs to differnt set" << endl;

    dsu.Unionbysize(1, 2);
    dsu.Unionbysize(2, 3);
    dsu.Unionbysize(4, 5);
    dsu.Unionbysize(6, 7);
    dsu.Unionbysize(5, 6);

    cout << "check wheather 3 and 7 belongs to same set or not:-" << endl;
    if (dsu.find(3) == dsu.find(7))
        cout << "yes both are in same set" << endl;
    else
        cout << "both are in differnt set" << endl;

    dsu.Unionbysize(3, 7);

    cout << "after doing dsu by rank now chekc wherater both belongs to same set or not" << endl;

    if (dsu.find(3) == dsu.find(7))
        cout << "yes both belongs to same set" << endl;
    else
        cout << "both belongs to differnt set" << endl;
}