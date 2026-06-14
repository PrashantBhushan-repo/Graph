#include<bits/stdc++.h>
// Mehthod 1: using dfs ,pathvisited ...


class solution{

    private:
     bool dfs(int node,vector<int> adj[],int vis[],int dfsvis[]){
        vis[node]=1;
        dfsvis[node]=1;

        for(auto &neigh:adj[node]){
            if(!dfsvis[neigh]){
               if (dfs(neigh,adj,vis,dfsvis)) return true;
            }
            else if(dfsvis[neigh])
            return true;
        }
        dfsvis[node]=0;
        return false;
     }
    public:
    bool iscylce(int N,vector<int> adj[])
    {
        int vis[N],dfsvis[N];

        memset(vis,0,sizeof(vis));
        memset(dfsvis,0,sizeof(dfsvis));

        for(int i=0;i<N;i++){
            if(!vis[i])
           return  dfs(i,adj,vis,dfsvis);
        }

        return false;
    }
};





// Method 2: using khan's algo (topo sort using queues similar like bfs)  // if size of topo vector < v then cyclic exist..



class solution {
    public:

  bool  iscycle(int V,vector<int> adj[]){

    vector<int> indegree(V,0);
    vector<int> topo;


    for(int i=0;i<V;i++){
        for(auto e:adj[i]){
            indegree[e]++;
        }
    }

    queue<int> q;


    for(int i=0;i<V;i++){
        if(!indegree[i])q.push(i);
    }



    while(!q.empty()){
        int node=q.front();
        q.pop();

        topo.push_back(node);

        for(auto &neigh:adj[node]){
             indegree[neigh]--;
             if(indegree[neigh]==0){
                q.push(neigh);
             }
        }
    }

    return topo.size()!=V;   // cycle exist....
  }
};





// Method for detection of cycle in directed graph:- // using topo sort with dfs + stack:-



class Soluton{
    public:
    
       void dfs(int node,vector<int> adj[],vector<int> &vis,stack<int> &topo){

          vis[node]=1;

          for(auto &neigh:adj[node]){
              if(!vis[neigh])
              dfs(neigh,adj,vis,topo);
          }

          topo.push(node);
       }


       bool iscycle(int V,vector<int> adj[]){
        stack<int> topo;
        vector<int> vis(V,0);

          for(int i=0;i<V;i++){
            if(!vis[i])
            dfs(i,adj,vis,topo);
          }
       }
 
};

