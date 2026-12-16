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

typedef uint64_t ull;

struct H {
    ull x; H(ull x=0) : x(x) {}
    H operator+ (H o) { return x + o.x + (x+o.x < x); }
    H operator- (H o) { return *this + ~o.x; }
    H operator* (H o) { auto m = (__uint128_t)x * o.x;
        return H((ull)m) + (ull)(m>>64); }
        
        ull get() const { return x + !~x; }
        bool operator==(H o) const { return get() == o.get(); }
        bool operator< (H o) const { return get() < o.get(); }
    };
    
vector<H> depthhash(1e6);
static const H C = (ll)1e11+3;

H hashvector(vector<H> &s){ 
    H h(676767); 
    for(auto c:s) h = h*C+c; 
    return h*(sz(s))*sz(s);
}

H hashtree(ll cur, ll par, ll depth, vector<vector<ll>> &g){
    if((sz(g[cur]) == 1) && (par != -1)) return H(6767)*depthhash[depth] + H(42067);
    vector<H> childrenhashes;
    for(auto u: g[cur]){
        if(u == par) continue;
        childrenhashes.push_back({hashtree(u, cur, depth+1, g)});
    }
    sort(all(childrenhashes));
    return hashvector(childrenhashes);
}

void solve(){
    int n; cin >> n;

    vector<vector<ll>> t1(n), t2(n);

    rep(i, 0, n-1){
        int u,v; cin >> u >> v;
        u--; v--;
        t1[u].push_back(v);
        t1[v].push_back(u);
    }

    rep(i, 0, n-1){
        int u,v; cin >> u >> v;
        u--; v--;
        t2[u].push_back(v);
        t2[v].push_back(u);
    }

    H hash1 = hashtree(0, -1, 67, t1);
    H hash2 = hashtree(0, -1, 67, t2);

    if(hash1 == hash2){
        cout << "YES" << endl;
    }
    else
    cout << "NO" << endl;
    return;
}

int main(){
    cin.tie(0)->sync_with_stdio(false);

    rep(i, 0, 1e6) depthhash[i] = H(rand());
    int t; cin >> t;
    while(t--)
    solve();
    return 0;
}