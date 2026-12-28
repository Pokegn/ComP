#include <bits/stdc++.h>
using namespace std;
template <typename T> using minheap = priority_queue<T, vector<T>, greater<T>>;
#define rep(i, a, b) for(int i=a; i<(b); ++i)
#define all(x) begin(x), end(x)
#define sz(x) (int) (x).size()
#define endl '\n'
#define pb push_back
#define fi first
#define se second
typedef long double ld;
typedef vector<int> vi;
typedef pair<int, int> pii;
typedef long long ll;
int msb(long long int x) { return 63 - __builtin_clzll(x);}
long long int pow2_lb(long long int x) { return (x == (x&-x) ? x : (2 << msb(x)));}

const int MAXN = 2e5+10;
int par[MAXN];
int sz[MAXN];
int components;
int ans[MAXN];

struct pene{
    vector<pii> vals;
};

pene st[4*MAXN];

void mete(ll u, ll l, ll r, ll s, ll e, pii val){
    if (s>r || e<l){
        return;
    }
    if(s<=l && r<=e){
        st[u].vals.push_back(val);
        return;
    }
    ll mid = (l+r)/2;
    mete(2*u+1, l, mid, s, e, val);
    mete(2*u+2, mid+1, r, s, e, val);
}

stack<vector<int>> info;

int find_parent(int u){
    if(par[u] == u) return u;
    return find_parent(par[u]);
}

void make_set(int u){
    par[u] = u;
    sz[u] = 1;
}

void join(int u, int v){
    u = find_parent(u);
    v = find_parent(v);
    if(u == v){
        info.push({-1, -1, -1, -1, -1});
        return;
    } 

    if(sz[u] < sz[v]) swap(u,v);

    info.push({v, par[v], u, sz[u], components});
    
    components--;
    par[v] = u;
    sz[u] += sz[v];
}

void rollback(){
    auto topo = info.top();
    info.pop();

    if(topo[0] == -1) return;
    int v = topo[0];
    int parentv = topo[1];
    int u = topo[2];
    int sizeu = topo[3];
    int compo = topo[4];

    par[v] = parentv;
    sz[u] = sizeu;
    components = compo;
    return;
}

void tour(ll u, ll l, ll r){
    for(auto p: st[u].vals) join(p.fi, p.se);

    if(l == r){
        ans[l] = components;
        return;
    }

    ll mid = (l+r)/2;

    tour(2*u+1, l, mid);
    rep(i,0,sz(st[2*u+1].vals)) rollback();
    tour(2*u+2, mid+1, r);
    rep(i,0,sz(st[2*u+2].vals)) rollback();
}  

void solve(){
    int n,m,q; cin >> n >> m >> q;

    rep(i, 0, n) make_set(i);

    components = n;

    map<pair<int, int>, int> starts;

    rep(i,0,m){
        int u,v; cin >> u >> v;
        u--; v--;
        if(u>v) swap(u,v);
        starts[{u,v}] = 0;
    }

    rep(i, 0, q){
        int t, a, b; cin >> t >> a >> b;
        a--;b--;
        if(a > b) swap(a,b);
        if(t==1){ //meter
            starts[{a,b}] = i+1;
        }
        else{ //sacar
            mete(0, 0, q, starts[{a,b}], i, {a,b});
            starts.erase({a,b});
        }
    }

    for(auto p: starts){
        mete(0, 0, q, p.se, q, p.fi);
    } 

    //todo metido

    tour(0, 0, q);
    rep(i, 0, q+1) cout << ans[i] << endl;
    return;
}


int main(){
    cin.tie(0)->sync_with_stdio(false);
    solve();
    return 0;
}

