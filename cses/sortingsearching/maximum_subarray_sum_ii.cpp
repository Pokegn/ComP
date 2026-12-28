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

void solve(){
    int n; cin >> n;
    int a,b; cin >> a >> b;

    vector<ll> cum(n+1);
    cum[0] = 0;
    cin >> cum[1];
    rep(i, 2, n+1){
        cin >> cum[i];
        cum[i] += cum[i-1];
    }

    ll ans = -1e17;

    multiset<ll> sums;
    rep(i, a, n+1){
        sums.insert(cum[i-(a)]);
        
        ans = max(ans, cum[i] - *sums.begin());
        
        if(i>=b) sums.erase(sums.find(cum[i-(b)]));
    }

    cout << ans << endl;
    return;
}


int main(){
    cin.tie(0)->sync_with_stdio(false);
    int t=1; 
    // cin >> t;
    while(t--) solve();
    return 0;
}