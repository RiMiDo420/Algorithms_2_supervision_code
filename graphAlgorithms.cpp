#include <map>
#include <set>
#include <list>
#include <string>
#include <stack>
#include <queue>
#include <functional>
#include <iostream>
#define ll long long
#define mp make_pair
using namespace std;

list<string> dfs_recurse(map<string, list<pair<pair<string, string>, ll>>>& graph, string start, set<string>& visited){
    if (visited.count(start) or !graph.count(start)){
        return list<string>();
    }
    visited.insert(start);
    list<string> returnVal =  list<string>();
    returnVal.push_back(start);
    for (pair<pair<string, string>, ll> edge:graph[start]){
        returnVal.append_range(dfs_recurse(graph, edge.first.second, visited));
    }
    return returnVal;
}

list<string> dfs(map<string, list<pair<pair<string, string>, ll>>>& graph, string start){
    if (!graph.count(start)){
        return list<string>();
    }
    set<string> visited = set<string>();
    stack<string> s = stack<string>();
    s.push(start);
    list<string> returnVal =  list<string>();
    visited.insert(start);
    while (!s.empty())
    {
        string current = s.top();
        returnVal.push_back(current);
        s.pop();
        for (pair<pair<string, string>, ll> edge:graph[current]){
            string next = edge.first.second;
            if(!(visited.count(next))){
                visited.insert(next);
                s.push(next);
            }
        }
        
    }
    
    return returnVal;
}

list<string> bfs(map<string, list<pair<pair<string, string>, ll>>>& graph, string start){
    if (!graph.count(start)){
        return list<string>();
    }
    set<string> visited = set<string>();
    queue<string> q = queue<string>();
    q.push(start);
    list<string> returnVal =  list<string>();
    visited.insert(start);
    while (!q.empty())
    {
        string current = q.front();
        returnVal.push_back(current);
        q.pop();
        for (pair<pair<string, string>, ll> edge:graph[current]){
            string next = edge.first.second;
            if(!(visited.count(next))){
                visited.insert(next);
                q.push(next);
            }
        }
        
    }
    
    return returnVal;
}

struct Comparator{
    bool operator()(pair<string, ll> a, pair<string, ll> b) {return a.second>b.second;}
};

pair<list<string>, map<string, ll>> dijkstra(map<string, list<pair<pair<string, string>, ll>>>& graph, string start){
    if (!graph.count(start)){
        return mp(list<string>(), map<string,ll>());
    }
    map<string, ll> min_dist = map<string, ll>();
    priority_queue<pair<string, ll>, vector<pair<string, ll>>, Comparator> q =  priority_queue<pair<string, ll>, vector<pair<string, ll>>, Comparator>();
    q.push(mp(start, 0));
    list<string> returnVal =  list<string>();
    min_dist[start] = 0;
    set<string> visited = set<string>();
    while (!q.empty())
    {
        string current = q.top().first;
        ll dist = q.top().second;
        returnVal.push_back(current);
        q.pop();
        if(dist == min_dist[current]){
            if (visited.count(current)) {
                cout << "negative cycle" << endl;
                throw "Negative cycle";
            }
            visited.insert(current);
            for (pair<pair<string, string>, ll> edge:graph[current]){
                string next = edge.first.second;
                ll weight = edge.second;
                if(!min_dist.contains(next)){
                    min_dist[next] =  dist+weight+1;
                }
                if(dist+weight<min_dist[next]){
                    min_dist[next] = dist+weight;
                    q.push(mp(next, dist+weight));
                }
            }
        }         
        
    }
    
    return mp(returnVal, min_dist);
}

void printL(list<string> l){
    while (!l.empty())
    {
        cout << l.front() << " ";
        l.pop_front();
    }
    cout << '\n';
    
}

void printDijks(pair<list<string>, map<string, ll>> out){
    auto l = out.first;
    while (!l.empty())
    {
        cout << l.front() << ":" << out.second[l.front()] << "  ";
        l.pop_front();
    }
    cout << '\n';

}

map<string, list<pair<pair<string, string>, ll>>> loadGraph() {
    ll n, e;
    cin >> n;
    map<string, list<pair<pair<string, string>, ll>>> graph = map<string, list<pair<pair<string, string>, ll>>>();
    for(int i = 0; i<n; i++){
        string a;
        cin >> a;
        graph[a] = list<pair<pair<string, string>, ll>>();
    }
    cin >> e;
    for(int i = 0; i<e; i++){
        string a, b;
        ll w;
        cin >> a >> b >> w;
        graph[a].push_back(mp(mp(a, b), w));
    }
    return graph;
}

int main(){
    ll T;
    cin>>T;
    for (ll t = 1; t <= T; t++) {
        auto graph = loadGraph();
        set<string> visited = set<string>();
        printL(dfs_recurse(graph, "A", visited));
        printL(dfs(graph, "A"));
        printL(bfs(graph, "A"));
        printDijks(dijkstra(graph, "A"));
    }
}