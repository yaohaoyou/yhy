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
    const int maxn=5e5+10;
    int n,q;
    int a[maxn],b[maxn];
    ll s[maxn];
    struct SGT{
        #define ls p<<1
        #define rs p<<1|1
        #define all 1,1,n
        #define lson ls,l,mid
        #define rson rs,mid+1,r
        #define setmid int mid=(l+r)>>1
        #define setpos int p,int l,int r
        ll tr[maxn<<2],c[maxn];
        inline void pu(int p){tr[p]=max(tr[ls],tr[rs]);}
        int bryL(setpos,int pl,ll x){
            if(tr[p]<=x) return 0;
            if(l==r)return l;
            if(l>=pl){
                while(l^r){
                    setmid;
                    (tr[ls]>x)?(p=ls,r=mid):(p=rs,l=mid+1);
                }
                return l;
            }
            setmid;
            if(pl>mid)return bryL(rson,pl,x);
            int w=bryL(lson,pl,x);return w?w:bryL(rson,pl,x);
        }
        int bryR(setpos,int pr,ll x){
            if(tr[p]<=x) return 0;
            if(l==r)return l;
            if(r<=pr){
                while(l^r){
                    setmid;
                    (tr[rs]>x)?(p=rs,l=mid+1):(p=ls,r=mid);
                }
                return l;
            }
            setmid;
            if(pr<=mid)return bryR(lson,pr,x);
            int w=bryR(rson,pr,x);return w?w:bryR(lson,pr,x);
        }
        void build(setpos){if(l==r)return tr[p]=c[l],void();setmid;build(lson);build(rson);pu(p);}
    }T[3];
    int nx[maxn],pr[maxn];
    void matt(int _c){
        cin>>n>>q;
        for(int i=1;i<=n;i++)   cin>>a[i],s[i]=s[i-1]+a[i];
        for(int i=1;i<=n;i++)   cin>>b[i];
        for(int i=1;i<=n;i++)   T[0].c[i]=a[i]-s[i-1],T[1].c[i]=a[i]+s[i],T[2].c[i]=a[i];
        T[0].build(all);T[1].build(all);T[2].build(all);
        for(int i=1;i<=n;i++){nx[i]=T[2].bryL(all,i+1,a[i]<<1);if(!nx[i])nx[i]=n+1;pr[i]=T[2].bryR(all,i-1,a[i]<<1);}
        while(q--){
            int x,o=1;ll t,w;cin>>w>>x>>t;
            int p=lower_bound(b+1,b+n+1,x)-b,l,r,pl,pr;
            if(p>n||t<b[p]-x){cout<<w<<' ';continue;}
            if(w>=a[p]){
                l=r=p;t-=b[p]-x;x=b[p];
                w+=a[p];
            }
            else{
                if(p==1||w<a[p-1]){cout<<w<<' ';continue;}
                l=r=p-1;t-=b[p]-x;t-=b[p]-b[p-1];
                if(t<0){cout<<w<<' ';continue;}
                w+=a[p-1];o=0;x=b[p-1];
            }
            pl=l;pr=r;
            int stp=0;
            while(t>0){
                if(o){
                    if(r>=n)break;
                    int k=n+1;
                    if(k>=r+1){
                        int t=pr;while(t<=n&&T[0].c[t]<=w-s[r]) t=nx[t];
                        if(t)gmn(k,t);
                        pr=t;
                    }
                    if(t<b[k-1]-x)  gmn(k,max(int(upper_bound(b+1,b+n+1,x+t)-b),r+1));
                    w+=s[k-1]-s[r];
                    if(k==n+1)  break;
                    if(k-1==r)  stp++;
                    else    stp=0;
                    t-=b[k]-x;x=b[k];o=0;r=k-1;
                }
                else{
                    if(l<=1)    break;
                    int k=0;
                    {
                        int t=pl;while(t&&T[1].c[t]<=w+s[l-1])  t=OIMATT::pr[t];
                        k=pl=t;
                    }
                    if(t<x-b[k+1])  gmx(k,min(l-1,int(lower_bound(b+1,b+n+1,x-t)-b-1)));
                    w+=s[l-1]-s[k];
                    if(!k)  break;
                    if(l==k+1)  stp++;
                    else    stp=0;
                    t-=x-b[k];x=b[k];o=1;l=k+1;
                }
                if(stp>1)break;
            }
            cout<<w<<' ';
        }
        cout<<'\n';
    }
}
bool mem2;
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    int C,T=1;cin>>C>>T;for(int i=1;i<=T;i++)   OIMATT::matt(i);
    debug("%.0fms\n",double(clock())/CLOCKS_PER_SEC*1000);
}