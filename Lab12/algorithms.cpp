#include <bits/stdc++.h>
using namespace std;
// simple disjoint set (union find) for kruskal
struct dsu {
    vector<int> parent, rankv;

    dsu(int n){
        parent.resize(n);
        rankv.resize(n,0);
        for(int i=0;i<n;i++) parent[i]=i;
    }

    int find(int x){
        if(parent[x]==x) return x;
        return parent[x] = find(parent[x]);
    }

    bool unite(int a, int b){
        a=find(a); b=find(b);
        if(a==b) return false;
        if(rankv[a] < rankv[b]) swap(a,b);
        parent[b]=a;
        if(rankv[a]==rankv[b]) rankv[a]++;
        return true;
    }
};

// edge structure
struct edge {
    int u,v,w;
};

// kruskal mst
int kruskal(int n, vector<edge> &edges, vector<edge> &mst){
    sort(edges.begin(), edges.end(), [](auto &a, auto &b){ return a.w < b.w; });

    dsu d(n);
    int total = 0;

    for(auto &e : edges){
        if(d.unite(e.u, e.v)){
            mst.push_back(e);
            total += e.w;
            if(mst.size()==n-1) break;
        }
    }

    if(mst.size()!=n-1) return INT_MAX;
    return total;
}

// prim mst using priority queue
int prim(int n, vector<vector<pair<int,int>>> &adj){
    vector<int> dist(n, INT_MAX);
    vector<bool> used(n,false);

    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;

    dist[0]=0;
    pq.push(make_pair(0,0));

    int total=0;

    while(!pq.empty()){
        pair<int,int> top = pq.top();
        pq.pop();
        int d = top.first;
        int u = top.second;

        if(used[u]) continue;

        used[u]=true;
        total+=d;

        for(auto &p : adj[u]){
            int v=p.first, w=p.second;
            if(!used[v] && w < dist[v]){
                dist[v]=w;
                pq.push(make_pair(w,v));
            }
        }
    }

    for(bool x:used) if(!x) return INT_MAX;
    return total;
}


// dijkstra for shortest path
vector<int> dijkstra(int n, vector<vector<pair<int,int>>> &adj, int src){
    vector<int> dist(n, INT_MAX);
    vector<int> parent(n, -1);

    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;

    dist[src]=0;
    pq.push(make_pair(0,src));

    while(!pq.empty()){
        pair<int,int> top = pq.top();
        pq.pop();
        int d = top.first;
        int u = top.second;

        if(d!=dist[u]) continue;

        for(auto &p : adj[u]){
            int v=p.first, w=p.second;
            if(dist[v] > dist[u] + w){
                dist[v] = dist[u] + w;
                parent[v] = u;
                pq.push(make_pair(dist[v], v));
            }
        }
    }

    return parent;
}

// main 
int main(){
    // cities
    vector<string> city = {
        "islamabad","lahore","karachi","peshawar","quetta","multan","faisalabad"
    };

    int n = city.size();

    //base connections
    vector<pair<int,int>> base = {
        {0,1},{0,3},{1,2},{2,4},{3,4},{4,5},{5,6},{1,5},{2,6}
    };

    //generate 3 providers
    vector<vector<edge>> prov(3);
    srand(time(0));

    for(auto &p: base){
        int u=p.first, v=p.second;
        for(int k=0;k<3;k++){
            edge e;
            e.u=u;
            e.v=v;
            e.w = (rand()%50) + 10 + k*3;
            prov[k].push_back(e);
        }
    }

    /*
    using kruskal mst for each provider
    this builds mst for provider 1, 2 and 3 separately */ 
    vector<int> cost(3);
    vector<vector<edge>> mst(3);

    for(int k=0;k<3;k++){
        // >>> here we call kruskal <<<
        cost[k] = kruskal(n, prov[k], mst[k]);
        cout << "provider " << k+1 << " mst cost (kruskal) = " << cost[k] << "\n";
    }

    //pick cheapest provider mst
    int best = min_element(cost.begin(), cost.end()) - cost.begin();
    cout << "\nbest provider = " << best+1 << "\n\n";

    //redundancy: islamabad, lahore, karachi
    vector<int> critical = {0,1,2};
    vector<int> deg(n,0);

    for(auto &e : mst[best]){
        deg[e.u]++;
        deg[e.v]++;
    }

    //(adding extra edges until critical cities have >= 2 connections)
    for(int c : critical){
        while(deg[c] < 2){
            int pick=-1, minw=INT_MAX;

            for(int i=0;i<prov[best].size();i++){
                edge e = prov[best][i];
                if(e.u==c || e.v==c){
                    bool already=false;
                    for(auto &x:mst[best]){
                        if((x.u==e.u && x.v==e.v)||(x.u==e.v && x.v==e.u))
                            already=true;
                    }
                    if(!already && e.w < minw){
                        minw=e.w;
                        pick=i;
                    }
                }
            }

            if(pick==-1) break;

            mst[best].push_back(prov[best][pick]);
            deg[prov[best][pick].u]++;
            deg[prov[best][pick].v]++;
        }
    }

    //create adjacency list from modified mst
    vector<vector<pair<int,int>>> adj(n);

    for(auto &e : mst[best]){
        adj[e.u].push_back(make_pair(e.v,e.w));
        adj[e.v].push_back(make_pair(e.u,e.w));
    }

    /*
    using prim’s algorithm
    we run prim on the modified graph (after redundancy) to get the final mst cost
    */ 
    int prim_cost_total = prim(n, adj);   // <<< here we call prim >>>

    cout << "prim mst cost after redundancy = " << prim_cost_total << "\n\n";

    // shortest path using dijkstra (best per-edge provider)
    vector<vector<pair<int,int>>> comb(n);

    for(auto &p: base){
        int u=p.first, v=p.second;
        int bestw=INT_MAX;

        for(int k=0;k<3;k++){
            for(auto &e:prov[k]){
                if((e.u==u && e.v==v)||(e.u==v&&e.v==u)){
                    bestw=min(bestw, e.w);
                }
            }
        }

        comb[u].push_back(make_pair(v,bestw));
        comb[v].push_back(make_pair(u,bestw));
    }

    int src = 0; //isluu
    int dst = 2; //khii

    auto parent = dijkstra(n, comb, src);

    vector<int> path;
    for(int cur=dst;cur!=-1;cur=parent[cur]) path.push_back(cur);
    reverse(path.begin(), path.end());

    cout << "shortest path from islamabad to karachiiii:\n";
    for(int i=0;i<path.size();i++){
        cout << city[path[i]];
        if(i+1<path.size()) cout << " -> ";
    }
    cout << "\n";

    system("Pause");
    return 0;
}
