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

const ll C = 1e5, R = 320;

int a[C];
int fr[C];
pair<int, int> res[C];

int fr2[C];

int l, r; 
int mode;
int pared;

void movel(int pos){
    while(l > pos){
        l--;
        fr[a[l]]++;
        if(fr[a[l]] > fr[mode]) mode = a[l];
    }
    // while(l > pos){
    //     l--;
    //     fr[a[l]]++;
    //     if(fr[a[l]] == 1) distinct_values++;
    // }
}

void mover(int pos){
    while(r < pos+1){
        fr[a[r]]++;
        if(fr[a[r]] > fr[mode]) mode = a[r];
        r++;
    }
    // while(r > pos+1){
    //     r--;
    //     fr[a[r]]--;
    //     if(fr[a[r]] == 0) distinct_values--;
    // }
}

void query(vector<int> &cur){

    if(R*(cur[0]+1)-1 != pared){
        rep(i, 0, C) fr[a[i]] = 0;
        l = r = R*(cur[0]+1)-1;
        pared = l;
    }

    mover(cur[1]);

    int modeantes = mode;
    movel(cur[2]);

    res[cur[3]] = {mode, fr[mode]};
    rep(i, l, pared){ //rollback
        fr[a[i]]--;
    }
    l = pared;
    mode = modeantes;

}

void solve(){
    int n; cin >> n;
    int q; cin >> q;

    int u = 0;
    
    vi orig;

    map<int, int> m;
    rep(i, 0, n){
        cin >> a[i];
        if(m.count(a[i]) == 0) m[a[i]] = u++, orig.push_back(a[i]);
        a[i] = m[a[i]];
    }

    vector<vector<int>> mo;
    rep(i, 0, q){
        int a,b; cin >> a >> b;
        b--;
        mo.push_back({a/R, b, a, i});
    }
    
    sort(all(mo));

    for(auto cur: mo){
        if(cur[1]/R == cur[0]){
            int maxfreq = 0, mode;
            rep(i, cur[2], cur[1]+1){
                fr2[a[i]]++;
                if(fr2[a[i]] > maxfreq){
                    maxfreq = fr2[a[i]];
                    mode = a[i];
                }
            }
            res[cur[3]] = {mode, fr2[mode]};
            rep(i, cur[2], cur[1]+1) fr2[a[i]]--;
        } else{
            query(cur);
        }
    }

    rep(i,0,q){
        cout << orig[res[i].fi] << ' ' << res[i].se << endl;
    }
    return;
}


int main(){
    cin.tie(0)->sync_with_stdio(false);
    solve();
    return 0;
}