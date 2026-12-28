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
    char mat[n][n];
    ll ans[n][n];
    rep(i, 0, n) rep(j, 0, n) cin >> mat[i][j];

    rep(i,0,n){
        rep(j, 0, n){
            if(mat[i][j] == '*'){
                ans[i][j] = 0;
                continue;
            } 
            if(i==0 && j==0) ans[i][j] = 1;
            else{
                ans[i][j] = 0;
                if(i-1 >= 0) ans[i][j] += ans[i-1][j];
                if(j-1 >= 0) ans[i][j] += ans[i][j-1];
                ans[i][j] %=MOD;
            }
        }
    }

    cout << ans[n-1][n-1] << endl;
}


int main(){
    cin.tie(0)->sync_with_stdio(false);
    int t=1; 
    // cin >> t;
    while(t--) solve();
    return 0;
}