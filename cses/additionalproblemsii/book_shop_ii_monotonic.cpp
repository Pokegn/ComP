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

struct Node{
    ll val;
    Node *left = nullptr;
    Node *right = nullptr;
};

Node *first = nullptr;
Node *last = nullptr;

void delet(Node *cur){
    if(first == cur){
        first = cur->right;
        cur->right->left = nullptr;
        return;
    }
    if(last == cur){
        last = cur->left;
        cur->left->right = nullptr;
        return;
    }
    auto l = cur->left;
    cur->left->right = cur->right;
    cur->right->left = l;
    return;
}

void add(Node *cur){
    if(!last){
        first = last = cur;
        return;
    }
    last->right = cur;
    last = cur;
}

void solve(){
    ll n,x; cin >> n >> x;
    vector<ld> v(n), w(n), c(n);
    rep(i,0,n) cin >> w[i];
    rep(i,0,n) cin >> v[i];
    rep(i,0,n) cin >> c[i];

    rep(i, 0, n){

    }

    vector<ll> values, weights;
    rep(i, 0, n){
        ll count = 1;
        while(c[i] > 0){
            ll remove;
            if(c[i] >= count) remove = count;
            else remove = c[i];
            values.push_back(remove*v[i]);
            weights.push_back(remove*w[i]);
            c[i] -= remove;
            count*=2;
        }
    }

    vector<ll> best(x+1, -1);
    best[0] = 0;

    rep(j, 0, sz(weights)){
        for(int i=x; i>=0; i--){
            if(i-weights[j] < 0) continue;
            if(best[i-weights[j]] == -1) continue;
            best[i] = max(best[i], best[i-weights[j]]+values[j]);
        }
    }

    ll ans = 0;
    rep(i, 0, x+1){
        ans = max(ans, best[i]);
    }
    cout << ans << endl;
    return;
}


int main(){
    cin.tie(0)->sync_with_stdio(false);
    solve();
    return 0;
}