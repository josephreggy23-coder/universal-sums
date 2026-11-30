// For each tuple (a,b,c,d,e,f): find n in [0,N) not of the form x(ax+b)/2+y(cy+d)/2+z(ez+f)/2 with x,y,z in Z (mode Z) or N (mode N)
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <vector>
#include <map>
#include <algorithm>
#include <thread>
#include <mutex>
#include <atomic>
#include <cmath>
#include <intrin.h>
typedef uint64_t u64; typedef int64_t i64;
struct Tp{int a,b,c,d,e,f;};
static u64 N; static int modeN; static std::vector<Tp> T;
static std::vector<u64> vals(int a,int b){ std::vector<u64> v; for(i64 x=0;;x++){ i64 w=x*(a*x+b)/2; if(w>=(i64)N) break; if(w>=0) v.push_back(w);} if(!modeN) for(i64 x=1;;x++){ i64 w=x*(a*x-b)/2; if(w>=(i64)N) break; if(w>=0) v.push_back(w);} std::sort(v.begin(),v.end()); v.erase(std::unique(v.begin(),v.end()),v.end()); return v; }
static std::mutex mtx; static std::atomic<size_t> nextg(0);
static std::vector<std::vector<Tp>> groups;
static void worker(){ u64 W=(N+63)/64; std::vector<u64> D(W+1),A(W); for(;;){ size_t g=nextg++; if(g>=groups.size()) break; auto&G=groups[g]; std::fill(D.begin(),D.end(),0); auto B=vals(G[0].c,G[0].d), C=vals(G[0].e,G[0].f); for(u64 u:B) for(u64 v:C){ u64 s=u+v; if(s>=N) break; D[s>>6]|=1ull<<(s&63);} 
   for(auto&t:G){ auto X=vals(t.a,t.b); std::fill(A.begin(),A.end(),0); size_t k=std::min<size_t>(X.size(),24); for(size_t i=0;i<k;i++){ u64 s=X[i]; u64 sw=s>>6; int sb=s&63; if(sb==0){ for(u64 w=sw;w<W;w++) A[w]|=D[w-sw]; } else { if(sw<W) A[sw]|=D[0]<<sb; for(u64 w=sw+1;w<W;w++) A[w]|=(D[w-sw]<<sb)|(D[w-sw-1]>>(64-sb)); } }
     std::vector<u64> ex; for(u64 w=0;w<W;w++){ u64 z=~A[w]; while(z){ unsigned long b; _BitScanForward64(&b,z); z&=z-1; u64 n=w*64+b; if(n>=N) break; bool ok=false; for(size_t i=k;i<X.size()&&X[i]<=n;i++){ u64 r=n-X[i]; if(D[r>>6]>>(r&63)&1){ok=true;break;} } if(!ok) ex.push_back(n); if(ex.size()>50) break; } if(ex.size()>50) break; }
     if(!ex.empty()){ std::lock_guard<std::mutex> l(mtx); printf("FAIL %d %d %d %d %d %d :",t.a,t.b,t.c,t.d,t.e,t.f); for(size_t i=0;i<ex.size()&&i<12;i++) printf(" %llu",ex[i]); printf("\n"); fflush(stdout);} }
 } }
int main(int argc,char**argv){ FILE*fp=fopen(argv[1],"r"); N=(u64)strtod(argv[2],0); modeN=atoi(argv[3]); int NT=atoi(argv[4]); Tp t; std::map<std::vector<int>,std::vector<Tp>> M; int cnt=0; while(fscanf(fp,"%d %d %d %d %d %d",&t.a,&t.b,&t.c,&t.d,&t.e,&t.f)==6){ M[{t.c,t.d,t.e,t.f}].push_back(t); cnt++; } for(auto&p:M) groups.push_back(p.second); fprintf(stderr,"tuples %d groups %zu N=%llu\n",cnt,groups.size(),N); std::vector<std::thread> th; for(int i=0;i<NT;i++) th.emplace_back(worker); for(auto&x:th) x.join(); printf("done\n"); }
