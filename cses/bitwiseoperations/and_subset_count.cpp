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

#define MOD 1000000007

ll fexp(ll a, ll b, ll m) {
    a %= m;
    ll res = 1;
    while (b > 0) {
        if (b & 1)
            res = res * a % m;
        a = a * a % m;
        b >>= 1;
    }
    return res;
} //llamas fexp(x, m-2, m)

void solve(){
    ll n; cin >> n;
    vector<ll> a(n); rep(i,0,n) cin >> a[i];
    ll lim = (1<<20);
    vector<ll> freq(lim, 0);

    rep(i,0,n){
        freq[a[i]]++;
    }

    vector<ll> dos = freq;

    for(int i=1; i<lim; i*=2){
        for(int j = 1; j<lim; j++){
            if((j&i) == 0){
                dos[j] += dos[j|i];
            } 
        }
    }

    rep(i,0,n+1){
        cout << dos[i] << ' ';
    }
    cout << endl;

    rep(i, 0, n+1){
        dos[i] = fexp(2, dos[i], MOD)-1;
    }

    // rep(i, 0, n+1){
    //     ll apagador = lim - 1 - (1<<msb(i));
    //     dos[i] -= (dos[i&apagador]);
    //     dos[i] = ((dos[i]%MOD)+MOD)%MOD;
    // }

    rep(i,0,n+1){
        cout << dos[i] << ' ';
    }
    cout << endl;
}


int main(){
    cin.tie(0)->sync_with_stdio(false);
    solve();
    return 0;
}