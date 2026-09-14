#include <bits/stdc++.h>
using namespace std;

// Macros and constants
#define endl ("\n")
#define pi (3.141592653589)
#define int long long
#define float double
#define pb push_back
#define mp make_pair
#define ff first
#define ss second
#define all(c) c.begin(), c.end()
#define mini(a, b, c) min(c, min(a, b))
#define mini2(a, b, c, d) min(d, min(c, min(a, b))) 
#define rrep(i,s,n) for(int i=n-1;i>=s;i--)
#define rep(i,n) for(int i=0;i<n;i++)
#define fast ios_base::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr);
#define scin(str) getline(cin, str)

// Debugging Macros
#define debug(x) cerr << #x << " = " << x << endl
#define debug2(x, y) cerr << #x << " = " << x << ", " << #y << " = " << y << endl

// Aliases and Types
using vec = vector<int>;
using pii=pair<int,int>;
using mapi=map<int,int>;
using si=set<int>;

const int mod = 1e9+7;

// Global Constants
const int dx[4]{1, 0, -1, 0}, dy[4]{0, 1, 0, -1};  // for every grid problem!!
const int N=2e5+5;

void findSubtreeSize(int node, int parent, vector<vector<int>>& adj, vector<int>& subtree, vector<int>& subtreeDist, vector<int> &cost) {
    for(auto &v : adj[node]) {
        if(v == parent) continue;
        findSubtreeSize(v, node, adj, subtree, subtreeDist, cost);
        subtree[node] += subtree[v];
        subtreeDist[node] += subtreeDist[v] + subtree[v];
    }
}

void dfs(int node, int parent, vector<vector<int>>& adj, vector<int>& subtree, vector<int> &subtreeDist, vector<int>& ans, int totalCost) {
    for(auto &v : adj[node]) {
        if(v == parent) continue;
        ans[v] += subtreeDist[v]; // Add the distance within the subtree
        ans[v] += (ans[node] - (subtree[v] + subtreeDist[v])) + (totalCost - subtree[v]); // Remove the subtree contribution from parent and make the parent as child 
        dfs(v, node, adj, subtree, subtreeDist, ans, totalCost);
    }
}


void solve(){
    int n;
    cin >> n;
    vector<int> cost(n);
    for(auto &x : cost) {
        cin >> x;
    }
    vector<vector<int>> adj(n);
    for(int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        adj[u - 1].push_back(v - 1);
        adj[v - 1].push_back(u - 1);
    }

    vector<int> subtree = cost;
    vector<int> subtreeDist(n, 0);
    findSubtreeSize(0, -1, adj, subtree, subtreeDist, cost);

    vector<int> ans(n, 0);
    ans[0] = subtreeDist[0];

    int totalCost = 0;
    for(auto &x : cost) {
        totalCost += x;
    }

    dfs(0, -1, adj, subtree,subtreeDist, ans, totalCost);

    int finalAns = LLONG_MIN;
    for(int i = 0; i < n; i++) {
        finalAns = max(finalAns, ans[i]);
    }
    cout << finalAns << endl;

}


int32_t main(){
    fast

    int t = 1;
    // cin >> t;
    while(t--){
        
        
        solve();


    }
    return 0;
}