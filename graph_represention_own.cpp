#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <map>
#include <list>
#include <set>
#include <unordered_map>

using namespace std;

// first way of graph represention:-

class GraphAdjencyList
{
private:
    unordered_map<int, vector<int>> AdjencyList;

public:
    void addedge(int u, int v, bool isDirected = false)
    {
        AdjencyList[u].push_back(v);
        if (!isDirected)
        {
            AdjencyList[v].push_back(u);
        }
    }

    void display()
    {
        // adjency list:-

        for (auto &pair : AdjencyList)
        {
            cout << pair.first << "->";
            for (auto &neighbour : pair.second)
            {
                cout << neighbour << " ";
            }
            cout << "\n";
        }
    }

    bool hasedge(int u, int v)
    {
        if (!AdjencyList.count(u))
            return false;

        for (auto &neighbour : AdjencyList[u])
        {
            if (neighbour == v)
                return true;
        }

        return false;
    }
};

class GraphAdjencyMatrix{
    private: vector<vector<int>> matrix;
    int vertices;

    public: 

    GraphAdjencyMatrix(int v):vertices(v){
       matrix.assign(v,vector<int>(v,0));
    }

    void addedge(int u,int v,bool isdirected =false){
         matrix[u][v]=1;
         if(!isdirected)matrix[v][u]=1;
    }
    bool isedge(int u,int v){
        return matrix[u][v]==1;
    }


  void display(){
    for(int i=0;i<vertices;i++)
    {
        for(int j=0;j<vertices;j++){
            cout<<matrix[i][j]<<" ";
        }
        cout<<endl;
    }
  }
    

};

int main()
{
    GraphAdjencyList g;

    g.addedge(0, 1, false);
    g.addedge(1, 2, false);
    g.addedge(2, 3, false);
    g.addedge(3, 4, false);
    g.addedge(5, 6, false);
    g.addedge(6, 7, false);
    g.addedge(7, 8, false);
    g.addedge(0, 9, false);
    g.display();

    cout << g.hasedge(2, 5);




    GraphAdjencyMatrix gm(7);

    gm.addedge(2,1,false);
    gm.addedge(2,4,false);
    gm.addedge(1,4,false);
    gm.addedge(0,4,false);
    gm.addedge(2,4,false);
    gm.addedge(3,5,false);
    gm.addedge(2,0,false);

    gm.display();
}
