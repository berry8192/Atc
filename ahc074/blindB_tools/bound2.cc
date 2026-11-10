// 「汎用紙」の楽観的見積もり: 紙の集合 F(各 c マス、模様はある目標の一部を写したもの)を固定し、
// 注文 a→b で変える必要がある窓 a^b を、「b と全マス一致する紙」のマスだけで覆うのに要する最小枚数(貪欲 set cover)。
// 見える/見えない・差し込み深さ・ゴミは一切無視した下界寄りの値。1 マス紙(黒白 64 組)は常に使えるとみなす。
#include <bits/stdc++.h>
using namespace std; typedef unsigned long long u64;
int N=64,P=256,R=1024; u64 A[256];
int main(int argc,char**argv){
    int seed=atoi(argv[1]); int nbig=atoi(argv[2]); // 1マス紙以外の枚数 (残り 192-128=64 … or 任意)
    vector<int> sizes; for(int i=3;i<argc;i++) sizes.push_back(atoi(argv[i])); // 大きさの候補をローテーション
    char fn[200]; sprintf(fn,"/home/berry/Atc/ahc074/external_tools/in/%04d.txt",seed);
    FILE*f=fopen(fn,"r"); int n,k,p,r; if(fscanf(f,"%d %d %d %d",&n,&k,&p,&r)!=4)return 1; char buf[128];
    for(int i=0;i<P;i++){if(fscanf(f,"%s",buf)!=1)return 1;A[i]=0;for(int j=0;j<N;j++)if(buf[j]=='1')A[i]|=1ULL<<j;}
    vector<int> ord(R); for(int i=0;i<R;i++)if(fscanf(f,"%d",&ord[i])!=1)return 1;
    mt19937_64 rng(seed+99);
    vector<u64> cov(nbig), col(nbig);
    for(int i=0;i<nbig;i++){ int c=sizes[i%sizes.size()]; u64 m=0; while(__builtin_popcountll(m)<c) m|=1ULL<<(rng()%64); cov[i]=m; col[i]=A[rng()%P]&m; }
    long long total=0, singles=0, bigs=0;
    for(int q=1;q<R;q++){
        u64 a=A[ord[q-1]], b=A[ord[q]]; u64 need=a^b;
        // b と全マス一致する紙
        vector<u64> usable; for(int i=0;i<nbig;i++) if((col[i]^(b&cov[i]))==0) usable.push_back(cov[i]);
        int moves=0;
        while(need){
            int bi=-1,bc=0; for(int i=0;i<(int)usable.size();i++){int c=__builtin_popcountll(usable[i]&need); if(c>bc){bc=c;bi=i;}}
            if(bc>=2){ need&=~usable[bi]; moves++; bigs++; }
            else { moves+=__builtin_popcountll(need); singles+=__builtin_popcountll(need); need=0; }
        }
        total+=moves;
    }
    printf("seed=%d nbig=%d sizes=",seed,nbig); for(int s:sizes)printf("%d,",s);
    printf(" moves/order=%.2f (big %.2f, single %.2f)\n", total/(double)(R-1), bigs/(double)(R-1), singles/(double)(R-1));
}
