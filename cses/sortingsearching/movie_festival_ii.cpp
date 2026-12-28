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

    vector<pii> movies(n);
    rep(i,0,n) cin >> movies[i].fi >> movies[i].se;

    vector<vector<int>> al;
    rep(i, 0, n) al.push_back({movies[i].se, movies[i].fi, i});
    sort(all(al));

    if(n <= k){
        cout << n << endl;
        return;
    }

    int ans = 0;
    multiset<int> libera;
    int libres = k;

    rep(i, 0, n){
        if(sz(libera) > 0 && al[i][1] >= *libera.begin()){ //si empieza despues de que la primerita termina
            ans++;
            auto it = libera.upper_bound(al[i][1]);
            it--;
            libera.erase(libera.find(*it));
            libera.insert(al[i][0]);
        }
        else{
            if(libres > 0){
                ans++;
                libera.insert(al[i][0]);
                libres--;
            }
        }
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