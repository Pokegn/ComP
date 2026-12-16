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

struct line{
    ll m;
    ll y;
};

ll value(line l, ll x){
    return x*l.m+l.y;
}

const ll MAXN = 4e6+1;
line st[MAXN];
line a[MAXN];

void build(ll u, ll l, ll r){
    if(l==r){
        st[u]={(ll)1e10, (ll)1e10};
        return;
    }
    ll mid =  (l+r)/2;
    build(2*u+1, l, mid);
    build(2*u+2, mid+1, r);
    st[u] = {(ll)1e10, (ll)1e10};
} //build(0, 0, n-1);

void update(ll u, ll l, ll r, line linea){
    ll mid = (l+r)/2;

    if(value(linea, mid) < value(st[u], mid)){ //linea tiene a la de arriba, st tiene al de abajo
        swap(linea, st[u]);
    }
    if(l == r) return;

    if(linea.m > st[u].m){
        update(2*u+1, l, mid, linea);
    }
    else{
        update(2*u+2, mid+1, r, linea);
    }
}

ll query(ll u, ll l, ll r, ll x){
    if(l == r) return value(st[u], x);

    ll mid = (l+r)/2;
    if(x <= mid){
        return min(value(st[u], x), query(2*u+1, l, mid, x));
    }
    return min(value(st[u], x), query(2*u+2, mid+1, r, x));
}

void solve(){
    int n; cin >> n;
    ll c; cin >> c;
    vector<ll> h(n); rep(i,0,n) cin >> h[i];

    build(0, 0, 1e6);

    vector<ll> dp(n);

    dp[0] = 0;
    update(0, 0, 1e6, line{-2*h[0], h[0]*h[0]+c});
    rep(i, 1, n){
        dp[i] = h[i]*h[i] + query(0, 0, 1e6, h[i]);
        update(0, 0, 1e6, line{-2*h[i], dp[i]+h[i]*h[i]+c});
    }
    cout << dp[n-1] << endl;
    return;
}

int main(){
    cin.tie(0)->sync_with_stdio(false);
    solve();
    return 0;
}