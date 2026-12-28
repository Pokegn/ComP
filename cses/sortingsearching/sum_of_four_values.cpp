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
    vector<ll> a(n); rep(i,0,n) cin >> a[i];

    map<ll, vector<pii>> occ;
    rep(i,0,n){
        rep(j, 0, i){
            occ[a[i]+a[j]].push_back((pii){i,j});
        } 
    }

    for(auto p1: occ){ //puedo armar y
        int y = p1.first;
        for(auto indices: p1.second){
            int idx1 = indices.fi, idx2 = indices.se;
            for(auto p2: occ[x-y]){
                int idx3 = p2.fi, idx4 = p2.se;
                if(idx1 != idx3 && idx1 != idx4 && idx2 != idx3 && idx2 != idx4){
                    cout << idx1+1 << ' ' << idx2+1 << ' ' << idx3+1 << ' ' << idx4+1 << endl;
                    return;
                }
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