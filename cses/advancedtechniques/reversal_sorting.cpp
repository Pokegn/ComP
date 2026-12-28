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
    int val;
    Node *parent;
    int y = rd();
    int sz{1};
    int rev = 0;
    Node *left = nullptr;
    Node *right = nullptr;
};

int size(Node *cur){
    return (cur ? cur->sz:0);
}

void update(Node *cur){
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

    if((a->rev)%2 == 1) a = reverse(a);
    if((b->rev)%2 == 1) b = reverse(b);
    
    if(a->y < b->y){
        if(b->left) b->left->parent = nullptr;
        auto aux = merge(a, b->left);
        b->left = aux;
        if(aux) aux->parent = b;
        update(b);
        return b;
    }
    if(a->right) a->right->parent = nullptr;
    auto aux = merge(a->right, b);
    a->right = aux;
    if(aux) aux->parent = a;
    update(a);
    return a;
}

pair<Node*, Node*> cut(Node* cur, int k){
    if(k == 0){
        cur->parent = nullptr;
        return {nullptr ,cur};
    }

    if(k == size(cur)){
        cur->parent = nullptr;
        return {cur, nullptr};
    }

    if((cur->rev)%2 == 1){
        reverse(cur);
    } 
    
    if(size(cur->left) < k){
        if(cur->right) cur->right->parent = nullptr;
        auto aux = cut(cur->right, k-size(cur->left)-1);
        cur->right = aux.first;
        if(aux.first) aux.first->parent = cur;
        update(cur);
        cur->parent = nullptr;
        return {cur, aux.second};
    }
    if(cur->left) cur->left->parent = nullptr;
    auto aux = cut(cur->left, k);
    cur->left = aux.second;
    if(aux.second) aux.second->parent = cur;
    update(cur);
    cur->parent = nullptr;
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

int find_rank(Node *cur){
    vector<Node*> camino;

    Node *v = cur;
    while(v){
        camino.pb(v);
        v = v->parent;
    }
    reverse(all(camino));
    for(auto u : camino){
        if(u->rev % 2 == 1)
            reverse(u);
    }

    ll rank_song = size(cur->left)+1;

    while(cur->parent){
        if(cur == cur->parent->right) rank_song += size(cur->parent->left)+1;
        cur = cur->parent;
    }

    return rank_song;
    
}

void solve(){
    int n; cin >> n;
    
    vi arr(n); rep(i,0,n) cin >> arr[i];

    Node *root = nullptr;
    vector<Node*> nodito(n+1);
    rep(i,0,n){
        auto coso = new Node{arr[i]};
        nodito[arr[i]] = coso;
        root = merge(root, coso);
    }

    vector<pii> ans;

    rep(i,0,n){
        int a = i+1;
        update(nodito[i+1]);
        if((nodito[i+1]->rev)%2 == 1) reverse(nodito[i+1]);
        int b = find_rank(nodito[i+1]);
        if(a==b) continue;
        ans.push_back({a,b});
        // cout << a << ' ' << b << endl;
        auto [uno, dostres] = cut(root, a-1);
        auto [dos, tres] = cut(dostres, b-a+1);
        dos->rev++;
        dostres = merge(dos, tres);
        root = merge(uno, dostres);
    }

    cout << sz(ans) << endl;
    for(auto p: ans){
        cout << p.fi << ' ' << p.se << endl;
    }

    return;
}


int main(){
    cin.tie(0)->sync_with_stdio(false);
    solve();
    return 0;
}