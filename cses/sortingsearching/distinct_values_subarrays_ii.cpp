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
    ll n; cin >> n;
    int k; cin >> k;
    vector<ll> a(n); rep(i,0,n) cin >> a[i];

    ll l = 0, r = 0;
    ll ans = 0;
    map<ll,ll> vals;
    vals[a[0]] = 1;
    ll distinct = 1;
    while(r < n){
        while(distinct > k){
            vals[a[l]]--;
            if(vals[a[l]] == 0) distinct--;
            l++;
        }
        ans += r-l+1;
        r++;
        vals[a[r]]++;
        if(vals[a[r]] == 1) distinct++;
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