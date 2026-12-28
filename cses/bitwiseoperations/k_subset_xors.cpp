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
    ll k; cin >> k;
    int nchic = min(n, 31);
    vector<ll> a(n); rep(i,0,n) cin >> a[i];
    sort(all(a), greater<ll>());
    vector<ll> basis(32, -1);

    int basissize = 0;

    rep(i, 0, n){
        for(int j = 31; j>=0; j--){
            if((a[i] & (1<<j)) == 0){
                continue;
            }

            if(basis[j] == -1){
                basis[j] = a[i];
                basissize++;

                for(int k = 31; k>j; k--) if(basis[k] !=-1) basis[k] = min(basis[k], basis[j]^basis[k]);
                break;
            }

            a[i] ^= basis[j];
        }
    }

    ll nobasesz = (1<<(min(n-basissize, 20)));

    ll expo = 0;
    ll pot = 1;

    while(pot < (1<<nchic) && pot < (2e5+1)){
        expo++;
        pot*=2;
    }
    
    vector<ll> basesita;
    rep(i, 0, 32){
        ll sizee = sz(basesita);
        if((1<<sizee) >= (k)) break;
        if(basis[i] == -1) continue;
        basesita.push_back(basis[i]);
    }

    vector<ll> posibilidades;
    rep(i, 0, (1<<sz(basesita))){
        ll x = 0;
        rep(j, 0, sz(basesita)){
            if((i&(1<<j)) == 0){
                continue;
            }
            x^=basesita[j];
        }
        posibilidades.push_back(x);
    }
    sort(all(posibilidades));

    vector<ll> ans;

    rep(i, 0, sz(posibilidades)){
        rep(j, 0, nobasesz) ans.push_back(posibilidades[i]);
        if(sz(ans) > k) break;
    }

    // for(auto x: posibilidades) cout << x << ' ';
    // cout << endl;

    rep(i,0,k) cout << ans[i] << ' ';
    cout << endl;
    return;
}


int main(){
    cin.tie(0)->sync_with_stdio(false);
    solve();
    return 0;
}