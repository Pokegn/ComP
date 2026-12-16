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
    vector<ll> a(n); rep(i,0,n) cin >> a[i];
    ll lim = (1<<20);
    vector<ll> freq(lim, 0);

    rep(i,0,n){
        freq[a[i]]++;
    }

    vector<ll> uno = freq;
    vector<ll> dos = freq;
    vector<ll> tres = freq;

    for(int i=1; i<lim; i*=2){
        for(int j = 1; j<lim; j++){
            if((j&i) == 0){
                uno[j|i] += uno[j]; //los que estan contenidos
                dos[j] += dos[j|i];
            } 
        }
    }

    rep(i, 1, lim){
        tres[i] = uno[lim-1-i];
    }

    rep(i,0,n){
        cout << uno[a[i]] << ' ' << dos[a[i]] << ' ' << n-tres[a[i]] << endl;
    }
}


int main(){
    cin.tie(0)->sync_with_stdio(false);
    solve();
    return 0;
}