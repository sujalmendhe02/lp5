#include <bits/stdc++.h>
#include <omp.h>
using namespace std;

class Graph{
public:
    unordered_map<int, list<int>> graph;

    void addEdge(int v1, int v2){
        graph[v1].push_back(v2);
        graph[v2].push_back(v1);
    }

    void para_bfs(int s){
        queue<int> q;
        vector<bool> visit(graph.size(), false);

        q.push(s);
        visit[s] = true;

        while(!q.empty()){
            int size = q.size();
            vector<int> level;

            for(int i = 0; i < size; i++){
                int node = q.front();
                q.pop();

                level.push_back(node);
                cout << node << " ";
            }

            #pragma omp parallel for
            for(int k = 0; k < level.size(); k++){

                int i = level[k];

                for(auto j : graph[i]){

                    #pragma omp critical
                    {
                        if(!visit[j]){
                            visit[j] = true;
                            q.push(j);
                        }
                    }
                }
            }
        }
    }

    void solve(int s, vector<bool> &visit){

        bool alreadyVisited = false;

        #pragma omp critical
        {
            if(visit[s]){
                alreadyVisited = true;
            }
            else{
                visit[s] = true;
                cout << s << " ";
            }
        }

        if(alreadyVisited)
            return;

        #pragma omp parallel for
        for(int k = 0; k < graph[s].size(); k++){

            auto it = graph[s].begin();
            advance(it, k);

            int i = *it;

            if(!visit[i]){
                solve(i, visit);
            }
        }
    }

    void para_dfs(int s){
        vector<bool> visit(graph.size(), false);
        solve(s, visit);
    }
};

int main(){

    Graph g;

    g.addEdge(0, 1);
    g.addEdge(0, 2);
    g.addEdge(1, 3);
    g.addEdge(1, 4);
    g.addEdge(2, 5);
    g.addEdge(2, 6);

    cout << "Parallel BFS: ";
    g.para_bfs(0);

    cout << endl;

    cout << "Parallel DFS: ";
    g.para_dfs(0);

    return 0;
}
