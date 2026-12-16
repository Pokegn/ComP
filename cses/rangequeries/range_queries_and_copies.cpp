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
//A01571264 VIGD040103HNLLRGA9

class PST{
    struct Node{
        ll sum;
        Node *left = nullptr;
        Node *right = nullptr;
    };

    public:

    vector<Node*> roots;

    Node* build(ll l, ll r, vector<int> &a){
        Node *curr = new Node{0};
        if(l == r){
            curr->sum = a[l];
            return curr;
        }

        ll m = (l+r)/2;
        curr->left = build(l, m, a);
        curr->right = build(m+1, r, a);
        curr->sum = curr->left->sum + curr->right->sum;
        return curr;
    }

    ll query(Node *curr, ll l, ll r, ll s, ll e){//l, r es el rango de busqueda y s,e es donde estoy buscando
        if(e < l || s > r) return 0;
        if(s >= l && e <= r) return curr->sum;
        ll m = (s+e)/2;
        return query(curr->left, l, r, s, m)+ query(curr->right, l, r, m+1, e);
    }

    Node* update(Node *curr, ll val, ll idx, ll l, ll r){
        Node *newcurr = new Node{*curr};
        if(l == r){
            newcurr->sum = val;
            return newcurr;
        }
        ll m = (l+r)/2;
        if(idx <= m){
            newcurr->left = update(curr->left, val, idx, l, m);
        }
        else{
            newcurr-> right = update(curr->right, val, idx, m+1, r);
        }
        newcurr->sum = newcurr->left->sum + newcurr->right->sum;
        return newcurr;
    }

    void add(ll k){
        auto add = new Node{*roots[k-1]};
        roots.push_back(add);
    }
};

void solve(){
    int n, q; cin >> n >> q;
    vector<int> a(n); rep(i,0,n) cin >> a[i];

    PST pst; 
    pst.roots.push_back(pst.build(0, n-1, a));

    rep(i, 0, q){
        ll query; cin >> query;
        if(query == 1){ //update
            ll k, idx, x; cin >> k >> idx >> x;
            pst.roots[k-1] = pst.update(pst.roots[k-1], x, idx-1, 0, n-1);
        }
        if(query == 2){ //query
            ll k, l, r; cin >> k >> l >> r;
            cout << pst.query(pst.roots[k-1], l-1, r-1, 0, n-1) << endl;
        }
        if(query == 3){ //new
            ll k; cin >> k;
            pst.add(k);
        }
    }
}


int main(){
    cin.tie(0)->sync_with_stdio(false);
    solve();
    return 0;
}