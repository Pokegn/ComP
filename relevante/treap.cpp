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
    int y;
    int sz{1};
    Node *left, *right;
};

int size(Node *cur){
    return (cur ? cur->sz : 0);
}

void update(Node *cur){
    cur->sz = size(cur->left)+size(cur->right)+1;
}

Node* merge(Node *a, Node *b){
    if(a == nullptr) return a;
    if(b == nullptr) return b;

    if(a->y < b->y){
        b->left = merge(a, b->left);
        update(b);
        return b;
    }
    a->right = merge(a->right, b);
    update(a);
    return a;
}

pair<Node *, Node *> cut(Node *cur, int k){
    if(k==0) return {nullptr, cur};

    if(size(cur->left) < k){
        auto aux = cut(cur->right, k- size(cur->left) - 1);
        cur -> right = aux.first;
        update(cur);
        return {cur, aux.second};
    }
    auto aux = cut(cur->left,k);
    cur -> left = aux.second;
    update(cur);
    return{aux.first, cur};
}


void solve(){
    
}


int main(){
    cin.tie(0)->sync_with_stdio(false);
    solve();
    return 0;
}