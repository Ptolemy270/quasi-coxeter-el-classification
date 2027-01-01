// An order obstruction for [1,c^5] in W(E8). C++17, no input files.
// Coordinates are doubled. All checks remain on with -DNDEBUG.
#include <algorithm>
#include <array>
#include <bitset>
#include <chrono>
#include <iostream>
#include <numeric>
#include <set>
#include <stdexcept>
#include <vector>

using namespace std;
constexpr int n=120;
using V=array<int,8>;
using Set=bitset<n>;
using Perm=array<int,n>;
void require(bool p){if(!p)throw logic_error("consistency check");}
int ip(V a,V b){
    int z=inner_product(a.begin(),a.end(),b.begin(),0);
    require(z%4==0);return z/4;
}
V plusmul(V a,int k,V b){for(int j=0;j<8;++j)a[j]+=k*b[j];return a;}
V reflect(V r,V x){return plusmul(x,-ip(x,r),r);}
V positive(V x){return max(x,plusmul(V{},-1,x));}
V simple[8]={{1,-1,-1,-1,-1,-1,-1,1},{2,2,0,0,0,0,0,0}};
V w(V x){
    for(int i=0;i<5;++i)for(int j=7;j>=0;--j)x=reflect(simple[j],x);
    return x;
}
vector<V> lines;
int num(V r){
    r=positive(r);
    auto i=lower_bound(lines.begin(),lines.end(),r);
    require(i!=lines.end()&&*i==r);return int(i-lines.begin());
}
void setup(){
    for(int j=2;j<8;++j){simple[j][j-2]=-2;simple[j][j-1]=2;}
    // All root lines by closure of the simple roots under the simple reflections.
    set<V> pool;
    for(V x:simple)pool.insert(positive(x));
    for(size_t old=0;old!=pool.size();){
        old=pool.size();auto copy=pool;
        for(V v:copy)for(V r:simple)pool.insert(positive(reflect(r,v)));
    }
    require(pool.size()==n);lines.assign(pool.begin(),pool.end());
    const V B[]={{0,0,0,0,0,-2,2,0},{0,0,0,0,-2,0,2,0},{0,0,0,-2,0,0,2,0},
        {0,0,-2,0,0,0,2,0},{0,-2,0,0,0,2,0,0},{0,0,0,0,2,0,2,0},
        {-1,-1,-1,1,-1,1,1,1},{1,-1,1,-1,1,1,1,1}};
    for(V v:lines){
        V u=v;for(int j=7;j>=0;--j)u=reflect(B[j],u);
        require(u==w(v)&&plusmul(w(u),1,v)==u);
    }
    Set reached;
    for(V r:B)reached.set(num(r));
    for(size_t k=0;k!=reached.count();){
        k=reached.count();
        for(int i=0;i<n;++i)if(reached[i])for(V r:B)reached.set(num(reflect(r,lines[i])));
    }
    require(reached.all());
}

// If both i,j precede t then at least one member of M must precede t.
struct Rule{int t;Set M;};
vector<Rule> rules[n][n];
long long total=0;
void insert(int i,int j,int t,Set M){
    require(i!=t&&j!=t&&M.any()&&!M[t]&&!M[i]&&!M[j]);
    rules[min(i,j)][max(i,j)].push_back({t,M});++total;
}
Set one(int i){Set S;S.set(i);return S;}
Set lift(int t,int i){return one(i)|one(num(reflect(lines[t],lines[i])));}
void constraints(){
    int count=0;set<array<int,6>> seen;
    vector<V> roots=lines;
    for(V x:lines)roots.push_back(plusmul(V{},-1,x));
    for(V a:lines)for(V b:roots)if(!ip(a,b)&&ip(w(a),b)==1){
        V wa=w(a),wb=w(b);
        for(V c:roots)if(ip(a,c)==-1&&ip(b,c)==-1&&ip(wa,c)==-1&&!ip(wb,c)){
            int i=num(a),j=num(b); V ac=plusmul(a,1,c),bc=plusmul(b,1,c);
            // One rule family per pair of diagonals and set of four sides.
            int side[]={num(c),num(ac),num(bc),num(plusmul(a,1,bc))};
            sort(side,side+4);
            if(!seen.insert({min(i,j),max(i,j),side[0],side[1],side[2],side[3]}).second)continue;
            ++count;
            Set M;for(int u:side)M.set(u);
            require(M.count()==4);
            insert(i,i,j,M);insert(j,j,i,M);
            for(int t=0;t<n;++t){
                V y=w(lines[t]);
                if(ip(y,a)||ip(y,b)||ip(y,c))continue;
                Set H;for(int u:side)H|=lift(t,u);
                Set A=lift(t,i),B=lift(t,j);
                for(int u=0;u<n;++u)if(A[u])for(int v=0;v<n;++v)if(B[v])insert(u,v,t,H);
            }
        }
    }
    cout<<"raw configurations "<<count<<" rules "<<total<<endl;
}

// Only the FIRST TWO atoms of an order are reduced by symmetry.
// The quotient uses connected components on unordered pairs, without group enumeration.
vector<vector<int>> pairs_to_test(){
    set<Perm> gens;
    for(V r:lines){
        auto g=[&](V v){return reflect(r,reflect(w(r),v));};
        Perm p;Set image;
        for(int j=0;j<n;++j){
            V v=lines[j];require(g(w(v))==w(g(v)));
            p[j]=num(g(v));image.set(p[j]);
        }
        require(image.all());gens.insert(p);
    }
    vector<vector<int>> starts;
    bool done[n][n]={};
    for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)if(!done[i][j]){
        starts.push_back({i,j});
        vector<pair<int,int>> Q={{i,j}};done[i][j]=true;
        for(size_t h=0;h<Q.size();++h){
            auto [a,b]=Q[h];
            for(auto& p:gens){
                int x=min(p[a],p[b]),y=max(p[a],p[b]);
                if(!done[x][y]){done[x][y]=true;Q.emplace_back(x,y);}
            }
        }
        cout<<"pair "<<i<<" "<<j<<" orbit "<<Q.size()<<endl;
    }
    return starts;
}

// For each target we collect only those requirements not yet met.
vector<Set> missing[n];
bool check_pair(int i,int j){
    for(auto r:rules[i][i])if(r.t==j)return false;
    return true;
}
long long visits[n+1]={},opens[n+1]={};
constexpr size_t bound=12;
using Prefix=array<unsigned char,bound>;
using Nodes=vector<Prefix>;
void expand(const Prefix& S,size_t k, Nodes& output){
    ++visits[k];
    Set placed;
    for(size_t j=0;j<k;++j)placed.set(S[j]);
    for(auto& v:missing)v.clear();
    for(size_t u=0;u<k;++u)for(size_t v=u;v<k;++v)for(auto &r:rules[S[u]][S[v]])
        if(!placed[r.t]&&(r.M&placed).none())missing[r.t].push_back(r.M);
    // Optimistically ignore all requirements that are not triggered yet.
    Set ready;
    for(int t=0;t<n;++t)if(!placed[t]&&missing[t].empty())ready.set(t);
    Set reachable=placed|ready;
    while(!reachable.all()){
        Set old=reachable;
        for(int t=0;t<n;++t)if(!reachable[t]){
            bool ok=true;
            for(Set m:missing[t])if((m&reachable).none()){ok=false;break;}
            if(ok)reachable.set(t);
        }
        if(old==reachable)return;
    }
    ++opens[k];
    for(int t=0;t<n;++t)if(ready[t]){
        auto child=S;size_t pos=k;
        while(pos&&child[pos-1]>t){child[pos]=child[pos-1];--pos;}
        child[pos]=static_cast<unsigned char>(t);
        output.push_back(move(child));
    }
}
int main(){
    setup();constraints();
    for(auto start:pairs_to_test()){
        int i=start[0],j=start[1];
        if(!check_pair(i,j)&&!check_pair(j,i)){cout<<"blocked pair "<<i<<" "<<j<<endl;continue;}
        Prefix seed{};copy(start.begin(),start.end(),seed.begin());Nodes frontier={seed};
        for(size_t k=2;!frontier.empty();++k){
            if(k>=bound){cout<<"ORDER NOT EXCLUDED"<<endl;return 1;}
            Nodes next;
            for(auto& S:frontier)expand(S,k,next);
            sort(next.begin(),next.end());next.erase(unique(next.begin(),next.end()),next.end());
            cout<<i<<" "<<j<<" size "<<k<<" visited "<<frontier.size()<<" next "<<next.size()<<endl;
            frontier.swap(next);
        }
    }
    for(int k=2;k<=n&&visits[k];++k)cout<<"size "<<k<<" checked "<<visits[k]<<" open "<<opens[k]<<endl;
    cout<<"NO ORDER"<<endl;
}
