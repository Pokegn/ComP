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

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
int rd() { return uniform_int_distribution<int>(0,1e9)(rng);}

struct Node{
    ll val;
    ll sum;
    int y = rd();
    int sz{1};
    int rev = 0;
    Node *left = nullptr;
    Node *right = nullptr;
};

int size(Node *cur){
    return (cur ? cur->sz:0);
}

ll sum(Node *cur){
    return (cur ? cur->sum:0);
}

void update(Node *cur){
    cur->sum = sum(cur->left) + sum(cur->right) + cur->val;
    cur->sz = size(cur->left) + size(cur->right) + 1;
}

Node* reverse(Node *cur){
    if(cur == nullptr) return nullptr;
    if(cur->left) cur->left->rev++;
    if(cur->right) cur->right->rev++;
    swap(cur->left, cur->right);
    update(cur);
    cur->rev = 0;
    return cur;
}

Node* merge(Node *a, Node *b){
    if(!a) return b;
    if(!b) return a;

    if((a->rev)%2 == 1) reverse(a);
    if((b->rev)%2 == 1) reverse(b);
    
    if(a->y < b->y){
        b->left = merge(a, b->left);
        update(b);
        return b;
    }
    a->right = merge(a->right, b);
    update(a);
    return a;
}

pair<Node*, Node*> cut(Node* cur, int k){
    if(k == 0) return {nullptr ,cur};
    if((cur->rev)%2 == 1){
        reverse(cur);
    } 
    
    if(size(cur->left) < k){
        auto aux = cut(cur->right, k-size(cur->left)-1);
        cur->right = aux.first;
        update(cur);
        return {cur, aux.second};
    }
    auto aux = cut(cur->left, k);
    cur->left = aux.second;
    update(cur);
    return {aux.first, cur};
}


void print(Node *cur){
    if(cur == nullptr) return;
    if((cur->rev)%2 == 1){
        reverse(cur);
    }
    print(cur->left);
    cout << (char)(cur->val);
    print(cur->right);
    return;
}

void solve(){
    int n,m; cin >> n >> m;
    vector<ll> arr(n); rep(i,0,n) cin >> arr[i];

    Node *root = nullptr;
    rep(i,0,n){
        auto coso = new Node{arr[i], arr[i]};
        root = merge(root, coso);
    }

    rep(i,0,m){
        int t; cin >> t;
        if(t == 1){
            int a, b; cin >> a >> b;
            auto [uno, dostres] = cut(root, a-1);
            auto [dos, tres] = cut(dostres, b-a+1);
            dos->rev++;
            dostres = merge(dos, tres);
            root = merge(uno, dostres);
        }
        if(t == 2){
            int a, b; cin >> a >> b;
            auto [uno, dostres] = cut(root, a-1);
            auto [dos, tres] = cut(dostres, b-a+1);
            cout << sum(dos) << endl;
            dostres = merge(dos, tres);
            root = merge(uno, dostres);
        }
    }

    // print(root);
    // cout << endl;
    return;
}


int main(){
    cin.tie(0)->sync_with_stdio(false);
    solve();
    return 0;
}