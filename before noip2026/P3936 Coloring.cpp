#include<bits/stdc++.h>
using namespace std;
const int maxn=55;
const double eps=1e-15;
int n,m,c;
int res=1e9;
int a[maxn],b[maxn][maxn],ans[maxn][maxn];
mt19937 matt(chrono::system_clock::now().time_since_epoch().count());
inline int rd(){return abs(int(matt()));}
inline int f(){
    int cnt=0;
    for(int i=1;i<=n;i++){
        for(int j=1;j<=m;j++){
            if(i<n&&b[i][j]!=b[i+1][j])  cnt++;
            if(j<m&&b[i][j]!=b[i][j+1])  cnt++;
        }
    }
    return cnt;
}
inline void changeans(int w){
    if(res<w)   return;
    res=w;
    for(int i=1;i<=n;i++)
        for(int j=1;j<=m;j++)   ans[i][j]=b[i][j];
}
inline void init(){
    for(int i=1,k=1,lst=a[k];i<=n;i++){
        for(int j=1;j<=m;j++){
            b[i][j]=k;
            if(!--lst)lst=a[++k];
        }
    }
}
inline int change(int x1,int y1){
    int now=0;
    if(x1>1)    now+=(b[x1][y1]!=b[x1-1][y1]);
    if(x1<n)    now+=(b[x1][y1]!=b[x1+1][y1]);
    if(y1>1)    now+=(b[x1][y1]!=b[x1][y1-1]);
    if(y1<m)    now+=(b[x1][y1]!=b[x1][y1+1]);
    return now;
}
void SA(){
    init();int lst=f();changeans(lst);
    for(double T=3000;T>eps;T*=0.9999){
        int x1=rd()%n+1,y1=rd()%m+1,x2=rd()%n+1,y2=rd()%m+1,now=lst;
        if(b[x1][y1]==b[x2][y2])    continue;
        now-=change(x1,y1)+change(x2,y2);
        swap(b[x1][y1],b[x2][y2]);
        now+=change(x1,y1)+change(x2,y2);
        if(now<lst||exp((lst-now)/T)*INT_MAX>rd()){
            if(now<res) changeans(now);
            lst=now;
        }
        else    swap(b[x1][y1],b[x2][y2]);
    }
}
int main(){
    scanf("%d%d%d",&n,&m,&c);
    for(int i=1;i<=c;i++)   scanf("%d",&a[i]);
    int cnt=0;
    while(clock()<4.5*CLOCKS_PER_SEC)   SA(),cnt++;
    fprintf(stderr,"cnt = %d\n",cnt);
    for(int i=1;i<=n;i++){
        for(int j=1;j<=m;j++)   printf("%d ",ans[i][j]);
        puts("");
    }
    fprintf(stderr,"res = %d\n",res);
}