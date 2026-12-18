#include<bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi first
#define se second
#define ep emplace
#define eb emplace_back
#define debug(...) fprintf(stderr,__VA_ARGS__)
#define mems(arr,x) memset(arr,x,sizeof(arr))
#define memc(arr1,arr2) memcpy(arr1,arr2,sizeof(arr2))
#define cpy(arr1,arr2,siz) copy(arr2,arr2+siz+1,arr1)
#define fll(arr,x,siz) fill(arr,arr+siz+1,x)
using namespace std;
inline void gmn(int &x,int y){(x>y)&&(x=y);}
inline void gmx(int &x,int y){(x<y)&&(x=y);}
bool mem1;
namespace OIMATT{
    const int maxn=2e5+10,maxq=1e6+10;
    int n,q;
    int a[maxn],b[maxn];
    namespace Graph{
        #define go(x,i) for(int i=head[x],t=e[i].to;i;i=e[i].nxt,t=e[i].to)
        int cnt=1,head[maxn],deg[maxn];
        struct edge{int nxt,to;}e[maxn<<1];
        inline void add(int u,int v){e[++cnt]={head[u],v};head[u]=cnt;deg[v]++;}
        inline void adde(int u,int v){add(u,v);add(v,u);}
        void rebuild(){mems(head,0);mems(deg,0);cnt=1;}
    }
    using namespace Graph;
    vector<int> sub[maxn];
    int f[maxn],g[maxn],w[maxn],fa[maxn];
    bool vis[maxn];
    pii Q[maxq];
    int ans[maxq],gt[maxq];
    void dfs2(int u,int ft,int ban,int lm){
        int mx=0,nx=0;g[u]=0;
        go(u,i)if((t^ft)&&(t^ban)){
            dfs2(t,u,ban,lm);
            gmx(g[u],g[t]);
            if(g[u]>lm)return;
            if(w[t]>mx) nx=mx,mx=w[t];
            else    gmx(nx,w[t]);
        }
        w[u]=min((ll)mx+nx+a[u],(ll)b[u]);
        gmx(g[u],w[u]);
    }
    void dfs(int u,int ft){
        fa[u]=ft;
        sub[u].clear();
        sub[u].eb(u);
        go(u,i)if(t^ft){
            dfs(t,u);
            for(int j:sub[t])   sub[u].eb(j);
        }
        f[u]=1e9+10;
        for(int j:sub[u])dfs2(j,0,ft,f[u]),gmn(f[u],g[j]);
        go(u,i)if(t^ft)gmx(f[u],f[t]);
    }
    int rt,lm;
    vector<int> vec;
    void dfs3(int u,int ft){vec.eb(u);go(u,i)if((t^ft)&&f[t]>lm)dfs3(t,u);}
    inline bool check(int x,int w,int r){
        lm=x;
        fll(vis,0,n);vec.clear();
        dfs3(rt,0);
        int now=(vec.size()-1)*2;
        if(!w&&now)return false;
        r++;vis[rt]=true;
        while(r--){
            int mx=0,v=0;
            for(int u:vec){
                int p=u,len=0;while(p&&!vis[p])p=fa[p],len++;
                if(len>mx)  mx=len,v=u;
            }
            while(v&&!vis[v])   vis[v]=true,v=fa[v];
            now-=mx;if(now<=w)return true;
        }
        // if(rt==5&&x&&w==4)printf("now = %d\n",now);
        return now<=w;
    }
    void slv(int x){
        rt=x;
        dfs(rt,0);
        for(int i=1;i<=q;i++){
            int l=0,r=ans[i]-1,w=1e9;
            while(l<=r){
                int mid=(l+r)>>1;
                if(check(mid,Q[i].fi,Q[i].se))  w=mid,r=mid-1;
                else    l=mid+1;
            }
            if(ans[i]>=w)    ans[i]=w,gt[i]=rt;
        }
    }
    int p[maxn];
    void matt(int _c){
        rebuild();
        cin>>n>>q;
        for(int i=1;i<=n;i++)   cin>>a[i]>>b[i],gmn(a[i],b[i]);
        for(int i=1;i<n;i++){int u,v;cin>>u>>v;adde(u,v);}
        for(int i=1;i<=q;i++)   cin>>Q[i].fi>>Q[i].se,ans[i]=1e9+10;
        if(n<=12){
            for(int i=1;i<=n;i++)slv(i);
        }
        else{
            set<int> s;
            iota(p+1,p+n+1,1);
            sort(p+1,p+n+1,[&](int x,int y){return b[x]>b[y];});
            for(int i=1;i<=n;i++)if(s.size()<=1)s.ep(p[i]);
            sort(p+1,p+n+1,[&](int x,int y){return a[x]>a[y];});
            for(int i=1;i<=n;i++)if(s.size()<=1)s.ep(p[i]);
            for(int i:s)    slv(i);
        }
        // for(rt=1;rt<=n;rt++){
        //     rt=max_element(a+1,a+n+1)-a;
        //     // for(int i=1;i<=q;i++)   cout<<ans[i]<<' ';cout<<'\n';
        // }
        for(int i=1;i<=q;i++)   cout<<ans[i]<<' ';cout<<'\n';
        // for(int i=1;i<=q;i++)   cout<<gt[i]<<' ';cout<<'\n';
        // exit(0);
    }
}
bool mem2;
int main(){
    debug("%.2fMB\n",abs(&mem1-&mem2)/1024./1024);
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    int C,T=1;cin>>C>>T;for(int i=1;i<=T;i++)   OIMATT::matt(i);
}