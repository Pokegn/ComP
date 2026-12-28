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
    vector<ll> a(n); rep(i,0,n) cin >> a[i];
    sort(all(a), greater<ll>());
    vector<ll> basis(32, -1);
 
    rep(i, 0, n){
        for(int j = 31; j>=0; j--){
            if((a[i] & (1<<j)) == 0){
                continue;
            }
 
            if(basis[j] == -1){
                basis[j] = a[i];
 
                for(int k = 31; k>j; k--) if(basis[k] !=-1) basis[k] = min(basis[k], basis[j]^basis[k]);
                break;
            }
 
            a[i] ^= basis[j];
        }
    }
 
    ll ans = 0;
    for(int i=31; i>=0; i--){
        if(basis[i]!=-1){
            ans = max(ans, ans^basis[i]);
            // cout << i << ' ' << basis[i] << endl;
        }
    } 
    cout << ans << endl;
}
 
 
int main(){
    cin.tie(0)->sync_with_stdio(false);
    solve();
    return 0;
}