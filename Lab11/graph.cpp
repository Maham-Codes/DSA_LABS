#include <iostream>
#include <vector>
#include <list>
#include <queue>
#include <stack>
#include <algorithm>
#include <chrono>
using namespace std;
using namespace std::chrono;

//task 1&2: adjacency matrix 
class graph_matrix {
public:
    int v; // number of nodes
    vector<vector<int>> adj;

    graph_matrix(int nodes){
        v = nodes;
        adj.resize(v, vector<int>(v,0));
    }

    // add an edge
    void add_edge(int u, int w){
        if(u>=v || w>=v) return;
        adj[u][w]=1;
        adj[w][u]=1; // undirected
    }

    // delete an edge
    void delete_edge(int u, int w){
        if(u>=v || w>=v) return;
        adj[u][w]=0;
        adj[w][u]=0;
    }

    // add node
    void add_node(){
        v++;
        adj.resize(v);
        for(auto &row : adj) row.resize(v,0);
        cout << "node " << v-1 << " added.\n";
    }

    // print adjacency matrix
    void print_matrix(){
        cout << "adjacency matrix:\n";
        for(auto row : adj){
            for(int val : row) cout << val << " ";
            cout << endl;
        }
    }

    // bfs
    void bfs(int start){
        vector<bool> visited(v,false);
        queue<int> q;
        visited[start]=true;
        q.push(start);
        cout << "bfs: ";
        while(!q.empty()){
            int u = q.front(); q.pop();
            cout << u << " ";
            for(int i=0;i<v;i++){
                if(adj[u][i] && !visited[i]){
                    visited[i]=true;
                    q.push(i);
                }
            }
        }
        cout << endl;
    }

    //dfs helper
    void dfs_util(int u, vector<bool> &visited){
        visited[u]=true;
        cout << u << " ";
        for(int i=0;i<v;i++){
            if(adj[u][i] && !visited[i]) dfs_util(i,visited);
        }
    }

    // dfs
    void dfs(int start){
        vector<bool> visited(v,false);
        cout << "dfs: ";
        dfs_util(start,visited);
        cout << endl;
    }



    void dfs_stack(int start){
    vector<bool> visited(v, false);
    stack<int> st;

    st.push(start);

    cout << "dfs (stack): ";

    while(!st.empty()){
        int u = st.top();
        st.pop();

        if(!visited[u]){
            visited[u] = true;
            cout << u << " ";
        }

        // push neighbors in REVERSE order
        for(int i = v-1; i >= 0; i--){
            if(adj[u][i] && !visited[i]){
                st.push(i);
            }
        }
    }

    cout << endl;
}

};

//task 1&2: adjacency list 
class graph_list {
public:
    int v;
    vector<list<int>> adj;

    graph_list(int nodes){
        v = nodes;
        adj.resize(v);
    }

    void add_edge(int u, int w){
        if(u>=v || w>=v) return;
        adj[u].push_back(w);
        adj[w].push_back(u);
        adj[u].sort();
        adj[w].sort();
    }

    void delete_edge(int u, int w){
        if(u>=v || w>=v) return;
        adj[u].remove(w);
        adj[w].remove(u);
    }

    void add_node(){
        v++;
        adj.resize(v);
        cout << "node " << v-1 << " added.\n";
    }

    void print_list(){
        cout << "sorted adjacency list:\n";
        for(int i=0;i<v;i++){
            cout << i << ": ";
            for(int x : adj[i]) cout << x << " ";
            cout << endl;
        }
    }

    void bfs(int start){
        vector<bool> visited(v,false);
        queue<int> q;
        visited[start]=true;
        q.push(start);
        cout << "bfs: ";
        while(!q.empty()){
            int u = q.front(); q.pop();
            cout << u << " ";
            for(int x: adj[u]){
                if(!visited[x]){
                    visited[x]=true;
                    q.push(x);
                }
            }
        }
        cout << endl;
    }

    // void dfs_util(int u, vector<bool> &visited){
    //     visited[u]=true;
    //     cout << u << " ";
    //     for(int x: adj[u]){
    //         if(!visited[x]) dfs_util(x,visited);
    //     }
    // }

    // void dfs(int start){
    //     vector<bool> visited(v,false);
    //     cout << "dfs: ";
    //     dfs_util(start,visited);
    //     cout << endl;
    // }
    void dfs(int start){
    dfs_stack(start);
   }

    void dfs_stack(int start){
    vector<bool> visited(v, false);
    stack<int> st;

    st.push(start);

    cout << "dfs (stack): ";

    while(!st.empty()){
        int u = st.top();
        st.pop();

        if(!visited[u]){
            visited[u] = true;
            cout << u << " ";
        }

        // push neighbors in reverse order so DFS goes left-to-right
        for(auto it = adj[u].rbegin(); it != adj[u].rend(); ++it){
            int x = *it;
            if(!visited[x]){
                st.push(x);
            }
        }
    }

    cout << endl;
}

};

//task 3: experiiimental compariiison 
class graph_compare {
public:
    int nodes, edges;
    vector<pair<int,int>> edge_list;

    graph_compare(int n, int e){
        nodes=n;
        edges=e;
        for(int i=0;i<edges;i++){
            int u = rand()%nodes;
            int v = rand()%nodes;
            if(u!=v) edge_list.push_back({u,v});
        }
    }

    void run_experiment(){
        graph_matrix gm(nodes);
        graph_list gl(nodes);

        //adjacecy matrix add dges
        auto start = high_resolution_clock::now();
        for(auto e: edge_list) gm.add_edge(e.first,e.second);
        auto stop = high_resolution_clock::now();
        auto dur_matrix_add = duration_cast<microseconds>(stop-start).count();

        //adjacency matrix bfs
        start = high_resolution_clock::now();
        gm.bfs(0);
        stop = high_resolution_clock::now();
        auto dur_matrix_bfs = duration_cast<microseconds>(stop-start).count();

        //adjacency matrix dfs
        start = high_resolution_clock::now();
        gm.dfs(0);
        stop = high_resolution_clock::now();
        auto dur_matrix_dfs = duration_cast<microseconds>(stop-start).count();

        //adjacency list add edges
        start = high_resolution_clock::now();
        for(auto e: edge_list) gl.add_edge(e.first,e.second);
        stop = high_resolution_clock::now();
        auto dur_list_add = duration_cast<microseconds>(stop-start).count();

        //adjacency list bfs
        start = high_resolution_clock::now();
        gl.bfs(0);
        stop = high_resolution_clock::now();
        auto dur_list_bfs = duration_cast<microseconds>(stop-start).count();

        //adjacency list dfs
        start = high_resolution_clock::now();
        gl.dfs(0);
        stop = high_resolution_clock::now();
        auto dur_list_dfs = duration_cast<microseconds>(stop-start).count();

        //print comparison
        cout << "\nexecution time comparison (microseconds)\n";
        cout << "operation\tmatrix\tlist\n";
        cout << "add edges\t" << dur_matrix_add << "\t" << dur_list_add << "\n";
        cout << "bfs\t\t" << dur_matrix_bfs << "\t" << dur_list_bfs << "\n";
        cout << "dfs\t\t" << dur_matrix_dfs << "\t" << dur_list_dfs << "\n";
    }
};
//kaam khatam
int main(){
    cout << "task 1&2: adjacency matrix\n";
    graph_matrix gm(3);
    gm.add_edge(0,1);
    gm.add_edge(0,2);
    gm.add_edge(1,2);
    cout << "graph after adding edges:\n";
    gm.print_matrix();

    gm.delete_edge(0,1);
    cout << "\ngraph after deleting edge (0,1):\n";
    gm.print_matrix();

    gm.add_node();
    gm.add_edge(3,2);
    cout << "\ngraph after adding node 3 and connecting to 2:\n";
    gm.print_matrix();

    cout << "\ntraversals from node 0:\n";
    gm.bfs(0);
    gm.dfs(0);

    cout << "\ntask 1&2: adjacency list\n";
    graph_list gl(3);
    gl.add_edge(0,1);
    gl.add_edge(0,2);
    gl.add_edge(1,2);
    cout << "graph after adding edges:\n";
    gl.print_list();

    gl.delete_edge(0,1);
    cout << "\ngraph after deleting edge (0,1):\n";
    gl.print_list();

    gl.add_node();
    gl.add_edge(3,2);
    cout << "\ngraph after adding node 3 and connecting to 2:\n";
    gl.print_list();

    cout << "\ntraversals from node 0:\n";
    gl.bfs(0);
    gl.dfs(0);

    cout << "\ntask 3: experimental comparison\n";
    graph_compare gc(10,50); 
    gc.run_experiment();

    system("pause");
    return 0;
}
