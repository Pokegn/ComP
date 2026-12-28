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
 
int m = 5001;
vector<bool> is_prime(m+1, true);
vector<int> primes;
vector<int> minprime(m, -1);

long long fexp(long long a, long long b, long long m) {
    a %= m;
    long long res = 1;
    while (b > 0) {
        if (b & 1)
            res = res * a % m;
        a = a * a % m;
        b >>= 1;
    }
    return res;
}

void solve(){
    int n; cin >> n;
    vector<bitset<669>> roge;
    vector<ll> a(n); rep(i,0,n) cin >> a[i];

    rep(i, 0, n){
        bitset<669> bs;
        ll num = a[i];
        rep(j, 0, 669){
            while(num%primes[j] == 0){
                bs[j] = !bs[j];
                num/=primes[j];
            }
        }
        roge.push_back(bs);
    }
    vector<bitset<669>> basis(669);
    
    ll ans = 0;
    rep(i, 0, n){
        bitset<669> cur = roge[i];
        for(int j = 668; j>=0; j--){
            if(!cur[j]){ //este ni prendido lo tiene
                continue;
            }

            if(!basis[j][j]){
                basis[j] = cur;
                ans++;
                break;
            }

            cur ^= basis[j];
        }
    }

    cout << fexp(2, n-ans, 1000000007) << endl;
    return;
}
 
 
int main(){
    cin.tie(0)->sync_with_stdio(false);
    is_prime[0] = is_prime[1] = false;
    for (int i = 2; i <= m; i++) {
        if (is_prime[i] && (long long)i * i <= m) {
            for (int j = i * i; j <= m; j += i){
                if(minprime[j] == -1) minprime[j] = i;
                is_prime[j] = false;
            }
        }
    }
    for(int i=2; i<=m; i++){
        if(is_prime[i]) primes.push_back(i);
    }
    solve();
    return 0;
}