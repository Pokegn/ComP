#include <bits/stdc++.h>
using namespace std;
#define rep(i, a, b) for(int i=a; i<(b); ++i)
#define all(x) begin(x), end(x)
#define endl '\n'
typedef long long ll;

const ll C = 2e5, R = 450;

int a[C];
int fr[C];
int res[C];

//[l,r)
int l,r;
int distinct_values;

void movel(int pos){
    while(l < pos){
        fr[a[l]]--;
        if(fr[a[l]] == 0) distinct_values--;
        l++;
    }
    while(l > pos){
        l--;
        fr[a[l]]++;
        if(fr[a[l]] == 1) distinct_values++;
    }
}

void mover(int pos){
    while(r < pos+1){
        fr[a[r]]++;
        if(fr[a[r]] == 1) distinct_values++;
        r++;
    }
    while(r > pos+1){
        r--;
        fr[a[r]]--;
        if(fr[a[r]] == 0) distinct_values--;
    }
}

void solve(){
    int n; cin >> n;
    int q; cin >> q;

    map<int, int> m;
    int u = 0;

    rep(i, 0, n){
        cin >> a[i];
        if(m.count(a[i]) == 0) m[a[i]] = u++;
        a[i] = m[a[i]];
    }

    vector<vector<ll>> mo;
    rep(i,0,q){
        int a,b; cin >> a>> b;
        a--;
        b--;
        mo.push_back({a/R, b, a, i});
    }

    sort(all(mo));

    for(auto cur: mo){
        movel(cur[2]);
        mover(cur[1]);
        res[cur[3]] = distinct_values;
    }

    rep(i, 0, q){
        cout << res[i] << endl;
    }
}


int main(){
    cin.tie(0)->sync_with_stdio(false);
    solve();
    return 0;
}