


#include<bits/stdc++.h>

using namespace std;

class dsu{
    public : 
    vector<int> size;
    vector<int> parent;


    dsu(int n){
        size.resize(n+1,1);
       parent.resize(n+1);
        for(int i=0;i<=n;i++){
            parent[i]=i;
        }
    }

   int  ulp_find(int u){
     if(u==parent[u])  return u;
     return parent[u]=ulp_find(parent[u]);
   }

   void unionbysize(int u,int v){
            int pu=ulp_find(u);
            int pv=ulp_find(v);

            if(pu==pv) return ;
       

            if(size[pu]>size[pv]){
                parent[pv]=pu;
                size[pu]+=size[pv];
            }
            else {
                parent[pu]=pv;
                size[pv]+=size[pu];
            }

   }
};


class solution{
    public:

   int  MintimeToswim(vector<vector<int>> grid){
        int n=grid.size();

          vector<pair<int,pair<int,int>>> cells;

          for(int i=0;i<n;i++){
            for(int j=0;j<n;j++){
                cells.push_back({grid[i][j],{i,j}});
            }
          }

          sort(cells.begin(),cells.end());  


          vector<vector<int>> vis(n,vector<int>(n,0));


       dsu Dsu(n*n);
     
          
       int dirs[4][2]={{1,0},{0,1},{-1,0},{0,-1}};  

           for(auto &cell:cells){


                int time=cell.first;
                int r=cell.second.first;
                int c=cell.second.second;

                   vis[r][c]=1;
                for(auto d:dirs){

                      int nr=d[0]+r;
                      int nc=d[1]+c;

                       
                      if(nc>=0 && nr>=0 && nc<n && nr<n && vis[nr][nc]){
                             Dsu.unionbysize(nr,nc);
                      }
                }

                if(Dsu.ulp_find(0)==Dsu.ulp_find(n*n-1)) return time;
           }


           return -1;

          
   }
};

