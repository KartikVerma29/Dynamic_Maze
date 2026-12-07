#pragma once
#include <vector>

class UnionFind{
private:
   std::vector<int> parent, rank;
   
public:
   UnionFind(int N): parent(N), rank(N,0){
      for(int i=0; i<N; i++) parent[i]=i;
   }

   int find(int idx){
      if(idx==parent[idx]) return idx;
      return parent[idx] = find(parent[idx]);
   }

   bool unite(int u, int v){
      int pu = find(u), pv = find(v);
      if(pu==pv) return false;
      if(rank[pu]<rank[pv]) std::swap(pu,pv);
      parent[pv]=pu;
      if(rank[pv]==rank[pu]) rank[pu]++;
      return true;
   }

};
