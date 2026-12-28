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
    ll x; cin >> x;
    vector<pair<ll, int>> a(n); rep(i,0,n) cin >> a[i].fi;
    rep(i,0,n) a[i].se = i+1;
    sort(all(a));

    rep(i,0,n){
        rep(j,i+1,n){
            auto it = lower_bound(all(a), (pair<ll, int>){x-a[i].fi-a[j].fi, -1});
            if(x-a[i].fi-a[j].fi < 0) continue;
            if(x-a[i].fi-a[j].fi > a[i].fi) continue;

            if((*it).fi == x-a[i].fi-a[j].fi && (it - a.begin()) < i){
                cout << a[i].se << ' ' << a[j].se << ' ' << (*it).se << endl;
                return;
            }
        }
    }

    cout << "IMPOSSIBLE" << endl;

}


int main(){
    cin.tie(0)->sync_with_stdio(false);
    solve();
    return 0;
}