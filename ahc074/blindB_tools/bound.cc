// 二枚被覆(各窓を黒紙1枚・白紙1枚で覆う)の楽観的な手数見積もり:
// 制約(窓ごとに「黒紙が白紙より上」or 逆)を満たす並びのうち現在の並びと最長共通部分列が最大のものを
// 貪欲トポロジカル順で求め、動かす枚数 = n - LCS とする(見える/見えないは無視 → 下界寄り)。
#include <bits/stdc++.h>
using namespace std; typedef unsigned long long u64;
int N=64,K=192,P=256,R=1024; u64 A[256];
int main(int argc,char**argv){
    int CELLS=atoi(argv[1]); int seed=atoi(argv[2]); int tries=argc>3?atoi(argv[3]):20;
    char fn[200]; sprintf(fn,"/home/berry/Atc/ahc074/external_tools/in/%04d.txt",seed);
    FILE*f=fopen(fn,"r"); int n,k,p,r; fscanf(f,"%d %d %d %d",&n,&k,&p,&r); char buf[128];
    for(int i=0;i<P;i++){fscanf(f,"%s",buf);A[i]=0;for(int j=0;j<N;j++)if(buf[j]=='1')A[i]|=1ULL<<j;}
    vector<int> ord(R); for(int i=0;i<R;i++)fscanf(f,"%d",&ord[i]);
    mt19937_64 rng(seed*7+1);
    int g=N/CELLS, n2=2*g; // 紙 0..g-1 黒, g..2g-1 白
    vector<int> Bof(N),Wof(N);
    // 2-cycle(同じ2窓を共有)を避けつつランダム分割
    while(true){
        vector<int> pb(N),pw(N); iota(pb.begin(),pb.end(),0); iota(pw.begin(),pw.end(),0);
        shuffle(pb.begin(),pb.end(),rng); shuffle(pw.begin(),pw.end(),rng);
        for(int j=0;j<N;j++){Bof[pb[j]]=j/CELLS; Wof[pw[j]]=g+j/CELLS;}
        // 共有セル数チェック
        map<pair<int,int>,int> cnt; bool ok=true;
        for(int j=0;j<N;j++) if(++cnt[{Bof[j],Wof[j]}]>1) ok=false;
        if(ok)break;
    }
    vector<int> cur(n2); iota(cur.begin(),cur.end(),0);
    long long total=0; int unreal=0;
    for(int q=0;q<R;q++){
        u64 t=A[ord[q]];
        // 制約: 黒なら Bof[j] above Wof[j] (edge B->W), 白なら W->B
        vector<vector<int>> adj(n2); vector<int> indeg0(n2,0);
        for(int j=0;j<N;j++){int b=Bof[j],w=Wof[j]; if(t>>j&1){adj[b].push_back(w);indeg0[w]++;} else {adj[w].push_back(b);indeg0[b]++;}}
        vector<int> posc(n2); for(int i=0;i<n2;i++)posc[cur[i]]=i;
        int bestLCS=-1; vector<int> bestPi;
        for(int tr=0;tr<tries;tr++){
            vector<int> indeg=indeg0; vector<int> pi; 
            // 利用可能ノードのうち現在順で最も早いものを選ぶ(tr>0 ではランダムに崩す)
            set<pair<int,int>> avail; for(int i=0;i<n2;i++) if(!indeg[i]) avail.insert({posc[i],i});
            while(!avail.empty()){
                auto it=avail.begin();
                if(tr>0 && avail.size()>1 && rng()%4==0){ it=next(it, rng()%min<size_t>(avail.size(),3)); }
                int v=it->second; avail.erase(it); pi.push_back(v);
                for(int w:adj[v]) if(--indeg[w]==0) avail.insert({posc[w],w});
            }
            if((int)pi.size()<n2) break; // 閉路 → 実現不能
            // LCS = LIS of posc over pi
            vector<int> lis; for(int v:pi){int x=posc[v]; auto it=lower_bound(lis.begin(),lis.end(),x); if(it==lis.end())lis.push_back(x); else *it=x;}
            if((int)lis.size()>bestLCS){bestLCS=lis.size();bestPi=pi;}
        }
        if(bestLCS<0){unreal++; continue;}
        total+=n2-bestLCS; cur=bestPi;
    }
    printf("cells=%d seed=%d papers=%d moves/order=%.2f unrealizable=%d\n",CELLS,seed,n2,total/(double)(R-unreal),unreal);
}
