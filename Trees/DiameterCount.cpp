#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp> 
#include <ext/pb_ds/tree_policy.hpp> 
using namespace __gnu_pbds; 
  
// #define ordered_set tree<int, null_type,less<int>, rb_tree_tag,tree_order_statistics_node_update>
template<typename T>
using ordered_set = tree<
    T,
    null_type,
    std::less<T>,
    rb_tree_tag,
    tree_order_statistics_node_update>; 

using namespace std;
#define int long long
#define all(x) x.begin(),x.end()
#define bug(...) __f (#__VA_ARGS__, __VA_ARGS__)
template <typename Arg1>
void __f (const char* name, Arg1&& arg1) { cout << name << " : " << arg1 << endl; }
template <typename Arg1, typename... Args>
void __f (const char* names, Arg1&& arg1, Args&&... args)
{
    const char* comma = strchr (names + 1, ',');
    cout.write (names, comma - names) << " : " << arg1 << " | "; __f (comma + 1, args...);
}
#define f(i,n) for(int i=0;i<n;i++)
#define fl(i,a,n,b) for(int i=a;i<=n;i+=b)
#define bl(i,a,n,b) for(int i=a;i>=n;i+=b)
#define pb(x) push_back(x)
#define ppb() pop_back()
#define vi vector<int>
#define vvi vector<vector<int>>
#define vvvi vector<vector<vector<int>>>
#define nl cout<<"\n";
#define fe first
#define se second
#define INP(v) for(auto&it: v)cin>>it;
#define OPT(v) for(auto& it: v) cout<<it<<" "; nl;
#define in(x) cin>>x;
#define vpi vector<pair<int,int>> 
const int M = 1e9+7;
const int mod =998244353;
const int N = 2e6+10;
void out(int x){ if(x) cout<<"YES\n";else cout<<"NO\n";}


int binExp(int a,int b){
    if(b==0) return 1;
    if(b%2) return a*binExp(a,b-1);
    return binExp((a*a),b/2);
}
 
int modExp(int a,int b,int mm=M){
  a%=mm;
  if(b==0) return 1;
  if(b%2) return (a%mm*(modExp((a*a)%mm,b/2,mm)%mm))%mm;
  return (modExp((a*a)%mm,b/2,mm)%mm);
}

bool cmp(pair<int,int>& a,pair<int,int>& b){
    return a.fe-a.se>b.fe-b.se;
}

void print(vvi mat){
    for(auto&it: mat){
        for(auto&i: it){
            cout<<i<<" ";
        }
        nl;
    }
}

using state = pair<int,pair<int,int>>;

vi parent,depth;
vvi adj;

void dfs(int node,int par,int dep){
    parent[node]=par;
    depth[node]=dep;

    for(auto&it: adj[node]){
        if(it!=par)
            dfs(it,node,dep+1);
    }
}



int dfs2(int node,int par,int dep){
    int cnt =0;
    bug(node,dep);
    if(dep==0)
        return 1;
    for(auto&it : adj[node]){
        if(it!=par){
            cnt = cnt+dfs2(it,node,dep-1);
        }
    }
    return cnt;
}

int oneCenter(int center,int dep){

    int sum =0;
    int ans =0;
    for(auto&it: adj[center]){
        int curCnt = dfs2(it,center,dep);
        // bug(it,curCnt);
        ans = ans + curCnt*sum;
        sum+=curCnt;
    }
    return ans;
}

int twoCenter(int center1,int center2,int dep){
    int cnt1 =0,cnt2=0;

    for(auto&it: adj[center1]){
        if(it!=center2){
            cnt1+=dfs2(it,center1,dep-1);
        }
    }

    for(auto&it: adj[center2]){
        if(it!=center1){
            cnt2+=dfs2(it,center2,dep-1);
        }
    }

    // bug(cnt1,cnt2);

    return cnt1*cnt2;
}

void testCase()
{   
    int n;
    cin>>n;
    adj.resize(n+1);parent.resize(n+1,0),depth.resize(n+1,0);
    f(i,n-1){
        int u,v; cin>>u>>v;
        adj[u].pb(v);
        adj[v].pb(u);
    }

    dfs(1,0,0);
    int end =1,val=0;
    f(i,n)
        if(depth[i+1]>val)
            val=depth[i+1],end=i+1;
    // bug(end);
    dfs(end,0,0);

    int start =1;val=0;
    f(i,n)
        if(depth[i+1]>val)
            val=depth[i+1],start=i+1;
    // bug(start);

    vi path;
    while(start!=0){
        path.pb(start);
        start=parent[start];
    }

    int len = path.size();
    int center1=-1,center2=-1,center=-1;
    
    if(len%2==0)
        center1=path[len/2],center2=path[len/2-1];
    else
        center=path[len/2];
    
    if(center==-1)
        bug(center1,center2);
    else
        bug(center);

    bug(len);

    int ans =1; 
    if(center!=-1){
        ans =oneCenter(center,len/2-1);
    }
    else{
        ans =twoCenter(center1,center2,(len-1)/2);
    }

    cout<<ans;

    nl;    

}   

void precompute(){
    
}   

signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    precompute();
    int t=1;
    // cin>>t;
    while(t--) testCase();
 
    return 0;      
}

