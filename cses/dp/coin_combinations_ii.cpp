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
const ll MOD = 1e9+7;

void solve(){
    int n; cin >> n;
    ll x; cin >> x;

    vector<ll> coins(n); rep(i,0,n) cin >> coins[i];
    vector<ll> ways(x+1, 0);
    ways[0] = 1;
    for(auto c: coins){
        rep(i, 1, x+1){
            if(i-c >= 0){
                ways[i] += ways[i-c];
                ways[i]%=MOD;
            }
        }
    }

    cout << ways[x] << endl;
    return;
}


int main(){
    cin.tie(0)->sync_with_stdio(false);
    int t=1; 
    // cin >> t;
    while(t--) solve();
    return 0;
}