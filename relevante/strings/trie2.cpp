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

int trie[5000000][2];
int trie_pos;

string ntos(ll n){
    string s = "";
    rep(i, 0, 32){
        if(n%2 == 0) s+='0';
        else s+='1';
    }
    reverse(all(s));
    return s;
}

ll stonum(string s){
    ll ans = 0;
    rep(i,0,32){
        ans += (1<<(31-i))*((ll) s[i]-'0');
    }
    return ans;
}

void solve(){
    int n; cin >> n;

    string maxi = "";
    rep(i,0,32) maxi += "0";

    rep(i,0,n){
        ll x; cin >> x;
        string s = ntos(x);

        int cur = 0;
        rep(j, 0, 32){
            int idx = (int)(s[j]-'0');
            if(trie[cur][idx] == 0) trie[cur][idx] = ++trie_pos;
            cur = trie[cur][idx];
        }


        cur = 0;
        string candidato = "";
        rep(j, 0, 32){
            int idx = (int)('1'-s[j]); //al que quiero ir
            if(trie[cur][idx] == 0){
                cur = trie[cur][1-idx];
                candidato += ('0'+1-idx);
            } 
            else{
                cur = trie[cur][idx];
                candidato += '0'+idx;
            }
        }
        maxi = max(candidato, maxi);
    }

    ll ans = stonum(maxi);


}


int main(){
    cin.tie(0)->sync_with_stdio(false);
    solve();
    return 0;
}