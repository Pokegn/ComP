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

ll n;
vector<ll> cum;

pair<ll, ll> search(ll l, ll r, ll izq, ll der, vector<vector<ll>> &dp, vector<vector<ll>> &cut){
    ll cutt = izq;
    ll val = dp[l][izq]+dp[izq+1][r]+cum[r]-(l == 0 ? 0:cum[l-1]);

    der = min(der, r-1);

    rep(i, izq, der+1){
        ll check = dp[l][i]+dp[i+1][r]+cum[r]-(l == 0 ? 0:cum[l-1]);
        if(check < val){
            val = check;
            cutt = i;
        }
    }

    return {cutt, val};
}

void filldp(ll siz, vector<vector<ll>> &dp, vector<vector<ll>> &cut){
    //l, r es el rango de posibles valores para el cut
    //a, b es el rango que estoy llenando

    ll izq = cut[0][siz-2], der = cut[1][siz-1];
    for(int l = 0, r = siz-1; r<n; l++, r++){
        auto [v1, v2] = search(l, r, izq, der, dp, cut);

        cut[l][r] = v1;
        dp[l][r] = v2;

        izq = der;
        der = (r+1 == n ? n-1:cut[l+2][r+1]);
    }
}

void solve(){
    cin >> n;
    vector<ll> a(n); rep(i,0,n) cin >> a[i];

    cum = vector<ll>(n);
    cum[0] = a[0];
    rep(i, 1, n) cum[i] = cum[i-1] + a[i];

    vector<vector<ll>> dp(n, vector<ll>(n));
    vector<vector<ll>> cut(n, vector<ll>(n));
    rep(i, 0, n) dp[i][i] = 0;
    rep(i, 0, n) cut[i][i] = i;

    rep(ii, 2, n+1){ //size
        filldp(ii, dp, cut);
    }

    cout << dp[0][n-1] << endl;
    return;
}


int main(){
    cin.tie(0)->sync_with_stdio(false);
    solve();
    return 0;
}