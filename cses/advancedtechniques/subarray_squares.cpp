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

vector<ll> cum;

pair<ll, ll> find_cut(ll l, ll r, ll m, ll k, vector<vector<ll>> &dp, vector<ll> &a){
    r = min(r, m);

    ll cut = l;
    ll val = dp[l][k-1]+(cum[m]-cum[l])*(cum[m]-cum[l]);
    rep(i, l, r+1){
        ll candidate = dp[i][k-1] + (cum[m]-cum[i])*(cum[m]-cum[i]);
        if(val > candidate){
            val = candidate;
            cut = i;
        }
    }
    return {cut, val};
}

void filldp(ll l, ll r, ll a, ll b, ll i, vector<vector<ll>> &dp, vector<ll> &vec){
    //l, r es el rango de posibles valores para el cut
    //a, b es el rango que estoy llenando
    if(a<0) a = 0;
    if(b>=sz(vec)) b = sz(vec)-1;
    
    if(b<a) return;
    ll m = (a+b)/2;

    auto resp = find_cut(l, r, m, i, dp, vec);
    ll cut = resp.fi;
    dp[m][i] = resp.se;
    filldp(l, cut, a, m-1, i, dp, vec);
    filldp(cut, r, m+1, b, i, dp, vec);
}

void solve(){
    ll k,n; cin >> n >> k;
    k--;
    vector<ll> a(n); rep(i,0,n) cin >> a[i];

    cum = vector<ll>(n);
    cum[0] = a[0];
    rep(i, 1, n) cum[i] = cum[i-1] + a[i];

    vector<vector<ll>> dp(n, vector<ll>(k+1));
    rep(i, 0, n) dp[i][0] = cum[i]*cum[i];

    rep(ii, 1, k+1){
        filldp(ii-1, n-1, ii, n-1, ii, dp, a);
    }

    cout << dp[n-1][k] << endl;
    return;
}


int main(){
    cin.tie(0)->sync_with_stdio(false);
    solve();
    return 0;
}