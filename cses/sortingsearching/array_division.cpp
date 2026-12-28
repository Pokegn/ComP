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
    ll k; cin >> k;
    vector<ll> a(n); rep(i,0,n) cin >> a[i];

    ll maxi = -1;
    rep(i,0,n) maxi = max(maxi, a[i]);

    ll l = maxi, r = 1e16;
    while(l < r){
        ll m = (l+r)/2;

        ll need = 1;
        ll cum = 0;
        rep(i,0,n){
            cum += a[i];
            if(cum > m){
                need++, cum = a[i];
            }
        }
        if(need <= k){
            r = m;
        }
        else l = m+1;
    }
    cout << l << endl;
    return;
}
 
 
int main(){
    cin.tie(0)->sync_with_stdio(false);
    int t=1; 
    // cin >> t;
    while(t--) solve();
    return 0;
}