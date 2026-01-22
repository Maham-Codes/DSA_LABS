#include <bits/stdc++.h>
using namespace std;

// ============================
// union find for kruskal
// ============================
struct dsu {
    vector<int> p, r;
    dsu(int n){
        p.resize(n);
        r.assign(n,0);
        for(int i=0;i<n;i++) p[i]=i;
    }
    int find(int x){
        return p[x]==x ? x : p[x]=find(p[x]);
    }
    bool unite(int a,int b){
        a=find(a); b=find(b);
        if(a==b) return false;
        if(r[a]<r[b]) swap(a,b);
        p[b]=a;
        if(r[a]==r[b]) r[a]++;
        return true;
    }
};

// simple edge
struct edge { int u,v,w; };

// ============================
// kruskal mst
// ============================
int kruskal(int n, vector<edge> &edges, vector<edge> &mst){
    sort(edges.begin(), edges.end(), [](edge &a, edge &b){
        return a.w < b.w;
    });

    dsu d(n);
    int cost = 0;

    for(auto &e : edges){
        if(d.unite(e.u,e.v)){
            mst.push_back(e);
            cost += e.w;
            if(mst.size()==n-1) break;
        }
    }
    if(mst.size()!=n-1) return INT_MAX;
    return cost;
}

// ============================
// prim mst (after redundancy)
// ============================
int prim(int n, vector<vector<pair<int,int>>> &adj){
    vector<int> dist(n, INT_MAX);
    vector<bool> used(n,false);

    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;

    dist[0]=0;
    pq.push({0,0});
    int total = 0;

    while(!pq.empty()){
        auto cur = pq.top(); pq.pop();
        int d = cur.first, u = cur.second;
        if(used[u]) continue;

        used[u]=true;
        total += d;

        for(auto &p : adj[u]){
            int v=p.first, w=p.second;
            if(!used[v] && w < dist[v]){
                dist[v]=w;
                pq.push({w,v});
            }
        }
    }

    for(bool x : used) if(!x) return INT_MAX;
    return total;
}

// ============================
// dijkstra for shortest path
// ============================
vector<int> dijkstra(int n, vector<vector<pair<int,int>>> &adj, int src){
    vector<int> dist(n, INT_MAX), par(n,-1);
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;

    dist[src]=0;
    pq.push({0,src});

    while(!pq.empty()){
        auto cur = pq.top(); pq.pop();
        int d=cur.first, u=cur.second;
        if(d!=dist[u]) continue;

        for(auto &p:adj[u]){
            int v=p.first, w=p.second;
            if(dist[v] > dist[u]+w){
                dist[v]=dist[u]+w;
                par[v]=u;
                pq.push({dist[v],v});
            }
        }
    }
    return par;
}

// ============================
// main program
// ============================
int main(){

    // cities
    vector<string> city = {
        "islamabad","lahore","karachi","peshawar","quetta","multan","faisalabad"
    };
    int n = city.size();

    // basic connections
    vector<pair<int,int>> base = {
        {0,1},{0,3},{1,2},{2,4},{3,4},{4,5},{5,6},{1,5},{2,6}
    };

    // 3 providers
    vector<vector<edge>> prov(3);
    srand(time(0));

    // random weights per provider
    for(auto &p:base){
        int u=p.first, v=p.second;
        for(int k=0;k<3;k++){
            edge e;
            e.u=u; e.v=v;
            e.w = (rand()%40)+10 + k; 
            prov[k].push_back(e);
        }
    }

    // ============================
    // run kruskal for each provider
    // ============================
    vector<vector<edge>> mst(3);
    vector<int> cost(3);

    for(int k=0;k<3;k++){
        cost[k] = kruskal(n, prov[k], mst[k]);
        cout << "provider " << k+1 << " cost (kruskal): " << cost[k] << "\n";
    }

    // choose cheapest provider
    int best = min_element(cost.begin(), cost.end()) - cost.begin();
    cout << "\nbest provider = " << best+1 << "\n\n";

    // ============================
    // redundancy: city 0,1,2 must have degree >= 2
    // ============================
    vector<int> critical = {0,1,2};
    vector<int> deg(n,0);

    for(auto &e:mst[best]){
        deg[e.u]++; deg[e.v]++;
    }

    // add cheapest extra edges
    for(int c : critical){
        while(deg[c] < 2){
            int pick=-1, bestw=INT_MAX;
            for(int i=0;i<prov[best].size();i++){
                auto e=prov[best][i];
                if(e.u==c || e.v==c){
                    bool taken=false;
                    for(auto &m:mst[best]){
                        if((m.u==e.u && m.v==e.v)||(m.u==e.v && m.v==e.u)){
                            taken=true;
                        }
                    }
                    if(!taken && e.w < bestw){
                        bestw=e.w; pick=i;
                    }
                }
            }
            if(pick==-1) break;
            auto e=prov[best][pick];
            mst[best].push_back(e);
            deg[e.u]++; deg[e.v]++;
        }
    }

    // ============================
    // build adjacency and run prim
    // ============================
    vector<vector<pair<int,int>>> adj(n);
    for(auto &e:mst[best]){
        adj[e.u].push_back({e.v,e.w});
        adj[e.v].push_back({e.u,e.w});
    }

    int after_prim = prim(n, adj);
    cout << "prim cost after redundancy: " << after_prim << "\n\n";

    // ============================
    // build best-edge graph for dijkstra
    // ============================
    vector<vector<pair<int,int>>> comb(n);

    for(auto &p:base){
        int u=p.first, v=p.second;
        int bestw=INT_MAX;

        for(int k=0;k<3;k++){
            for(auto &e:prov[k]){
                if((e.u==u&&e.v==v)||(e.u==v&&e.v==u))
                    bestw = min(bestw, e.w);
            }
        }

        comb[u].push_back({v,bestw});
        comb[v].push_back({u,bestw});
    }

    // shortest route from islamabad(0) to karachi(2)
    auto par = dijkstra(n, comb, 0);
    vector<int> path;
    for(int cur=2; cur!=-1; cur=par[cur]) path.push_back(cur);
    reverse(path.begin(), path.end());

    cout << "shortest path islamabad -> karachi:\n";
    for(int i=0;i<path.size();i++){
        cout << city[path[i]];
        if(i+1<path.size()) cout << " -> ";
    }
    cout << "\n";

    system("pause");
    return 0;
}
