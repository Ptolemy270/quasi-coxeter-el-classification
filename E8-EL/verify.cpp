// Standalone C++17 checker. No SAT or input graph is needed.
// Usage: verify <case 0..8> <text label file> [--all] [--compare graph.bin] [--graph output.graph]
#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iostream>
#include <map>
#include <numeric>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;
namespace {
void need(bool ok,const string& what){if(!ok)throw runtime_error(what);}
const char* words[]={"12345678","3412345678","435412345678","23451234567812345678",
 "23435412345678","1234567812345678","123456781234567812345678",
 "1231425423465412345678","1234567812345678123456781234567812345678"};
const int sizes[]={25080,33592,38896,46305,46475,52003,64827,67200,102014};
const int orders[]={30,24,20,12,18,15,10,12,6};
const int mu[]={17342,37145,50388,71874,83300,105105,186624,202125,591251};
using V=array<int,8>;
using Map=array<unsigned char,8>; // the images of the eight simple roots
using Int=int64_t;
using Row=array<Int,8>;
// Twice the usual Euclidean coordinates.
const V base[8]={
    {1,-1,-1,-1,-1,-1,-1,1},{2,2,0,0,0,0,0,0},{-2,2,0,0,0,0,0,0},
    {0,-2,2,0,0,0,0,0},{0,0,-2,2,0,0,0,0},{0,0,0,-2,2,0,0,0},
    {0,0,0,0,-2,2,0,0},{0,0,0,0,0,-2,2,0}};
V roots[240],coeff[240];
map<V,int> number;
unsigned char refl[120][240];
Map identity;
int dot(const V& a,const V& b){return inner_product(a.begin(),a.end(),b.begin(),0);}
V coordinates(const V& x){
    V c{};c[0]=x[7];
    for(int i=7;i>=3;i--)c[i]=(x[i-1]+x[7])/2+(i==7?0:c[i+1]);
    c[1]=(x[0]+x[1]+2*c[3])/4;
    c[2]=(x[1]-x[0]+2*c[0]+2*c[3])/4;
    V check{};
    for(int i=0;i<8;i++)for(int j=0;j<8;j++)check[j]+=c[i]*base[i][j];
    need(x==check,"simple coordinates");
    return c;
}
void system8(){
    map<V,V> sorted;
    auto add=[&](V x){
        need(dot(x,x)==8,"root length");V c=coordinates(x);
        if(*min_element(c.begin(),c.end())>=0)sorted.emplace(c,x);
        else need(*max_element(c.begin(),c.end())<=0,"root sign");
    };
    for(int i=0;i<8;i++)for(int j=0;j<i;j++)for(int a:{2,-2})for(int b:{2,-2}){
        V v{};v[i]=a;v[j]=b;add(v);
    }
    for(int m=0;m<256;m++){
        V v{};int sign=1;
        for(int i=0;i<8;i++){v[i]=((m>>i)&1)?-1:1;sign*=v[i];}
        if(sign>0)add(v);
    }
    need(sorted.size()==120,"positive roots");
    int t=0;
    for(auto [c,v]:sorted){
        roots[t]=v;for(int i=0;i<8;i++)roots[t+120][i]=-v[i];++t;
    }
    for(int i=0;i<240;i++){number.emplace(roots[i],i);coeff[i]=coordinates(roots[i]);}
    need(number.size()==240,"root indexing");
    for(int i=0;i<8;i++)identity[i]=(unsigned char)number.at(base[i]);
    for(int i=0;i<120;i++)for(int j=0;j<240;j++){
        int a=dot(roots[i],roots[j]);need(a%4==0,"inner product");
        V x=roots[j];for(int k=0;k<8;k++)x[k]-=(a/4)*roots[i][k];
        refl[i][j]=(unsigned char)number.at(x);
    }
}
Map left(int t,Map p){for(auto& a:p)a=refl[t][a];return p;}
int image(const Map& p,int t){
    V x{};
    for(int j=0;j<8;j++)for(int k=0;k<8;k++)x[k]+=coeff[t][j]*roots[p[j]][k];
    return number.at(x);
}
Map compose_map(const Map& a,Map b){
    for(auto& i:b)i=(unsigned char)image(a,i);return b;
}
Map element(int ca){
    string w=words[ca];Map ans=identity;
    for(auto it=w.rbegin();it!=w.rend();it++)ans=left(identity[*it-'1'],ans);
    Map v=identity;
    for(int i=1;i<=orders[ca];i++){
        v=compose_map(ans,v);need((v==identity)==(i==orders[ca]),"group element order");
    }
    return ans;
}
// Test membership in im(I-h) by integer row reduction on the eight differences.
// Bounds are checked before products, including for rank-deficient matrices.
struct Space{
    Row perp[8];int dim=0;
    explicit Space(const Map& h){
        Row a[8]{};int pivot[8]={};bool used[8]={};
        for(int i=0;i<8;i++)for(int j=0;j<8;j++)a[i][j]=base[i][j]-roots[h[i]][j];
        for(int j=0;j<8;j++){
            int l=dim;while(l<8&&!a[l][j])l++;if(l==8)continue;
            swap(a[dim],a[l]);pivot[dim]=j;used[j]=true;
            for(int i=0;i<8;i++)if(i!=dim&&a[i][j]){
                Int b=a[dim][j],c=a[i][j],g=0;
                for(int k=0;k<8;k++){
                    a[i][k]=a[i][k]*b-a[dim][k]*c;
                    g=gcd(g,a[i][k]);
                }
                if(g)for(auto& x:a[i]){
                    x/=g;need(abs(x)<=1000000000,"integer row bound");
                }
            }
            ++dim;
        }
        for(int i=dim;i<8;i++)need(a[i]==Row{},"row reduction");
        int k=0;Int d=1;
        for(int i=0;i<dim;i++){
            d=lcm(d,abs(a[i][pivot[i]]));need(d>0&&d<=1000000000,"pivot lcm bound");
        }
        for(int j=0;j<8;j++)if(!used[j]){
            Row v{};v[j]=d;
            for(int i=0;i<dim;i++){
                v[pivot[i]]=-(d/a[i][pivot[i]])*a[i][j];
                need(abs(v[pivot[i]])<=1000000000000LL,"normal bound");
            }
            for(int i=0;i<8;i++){
                Int z=0;for(int t=0;t<8;t++)z+=v[t]*(base[i][t]-roots[h[i]][t]);
                need(z==0,"normal");
            }
            perp[k++]=v;
        }
    }
    bool contains(int t)const{
        for(int i=0;i<8-dim;i++)if(inner_product(perp[i].begin(),perp[i].end(),roots[t].begin(),Int(0)))return false;
        return true;
    }
};
struct Edge{int y,t,label=0;};
struct Vertex{Map key,h;int rank;vector<Edge> out;};
vector<Vertex> points;
int edges=0;
void construct(int ca){
    Map w=element(ca);
    points.reserve(sizes[ca]);points.push_back({identity,w,0,{}});
    int first=0,last=1;
    cout<<"E8a"<<ca<<" word="<<words[ca]<<" order="<<orders[ca]<<" ranks 1";
    // At x store h=x^{-1}w. An upward step has residual s_t h.
    for(int k=0;k<8;k++){
        struct Next{Map h;int temp;};
        map<Map,Next> next;
        for(int x=first;x<last;x++){
            auto& a=points[x];
            need(compose_map(a.key,a.h)==w,"residual invariant");
            Space space(a.h);
            need(space.dim==8-k&&Space(a.key).dim==k,"rank additivity");
            for(int t=0;t<120;t++)if(space.contains(t)){
                Map y=left(image(a.key,t)%120,a.key); // x s_t = s_{x(t)} x
                Map h=left(t,a.h);
                auto pp=next.emplace(y,Next{h,(int)next.size()});
                need(pp.first->second.h==h,"equal images, unequal residuals");
                a.out.push_back({pp.first->second.temp,t});++edges;
            }
            need(!a.out.empty(),"early sink");
        }
        cout<<" "<<next.size()<<flush;
        vector<int> rename(next.size());
        for(const auto& it:next){
            rename[it.second.temp]=(int)points.size();
            points.push_back({it.first,it.second.h,k+1,{}});
        }
        for(int x=first;x<last;x++)for(auto& e:points[x].out)e.y=rename.at(e.y);
        first=last;last=(int)points.size();
    }
    cout<<" edges="<<edges<<endl;
    need(last==first+1&&last==sizes[ca]&&points.back().key==w&&points.back().h==identity,"top");
    // Exhibit a reduced generating factorization, using the last edge at each step.
    vector<int> S;bool seen[120]={};int x=0;Map test=identity;
    cout<<"generating factorization";
    for(int i=0;i<8;i++){
        auto e=points[x].out.back();x=e.y;
        need(!seen[e.t],"factor repeated");seen[e.t]=true;S.push_back(e.t);
        test=left(image(test,e.t)%120,test);cout<<" "<<e.t;
    }
    need(test==w,"factorization");
    for(int i=0;i<(int)S.size();i++)for(int j=0;j<8;j++){
        int t=refl[S[j]][S[i]]%120;
        if(!seen[t]){S.push_back(t);seen[t]=true;}
    }
    cout<<" closure="<<S.size()<<endl;need(S.size()==120,"reflection generation");
}
void compare_graph(int ca,const char* path){
    ifstream input(path,ios::binary);need(input.good(),"read comparison graph");
    auto word=[&](){int32_t x=0;need(bool(input.read((char*)&x,4)),"comparison truncated");return x;};
    need(word()==ca&&word()==(int)points.size()&&word()==edges,"comparison header");
    for(const auto& v:points)for(auto t:v.key)need(input.get()==t,"vertex mismatch");
    for(const auto& v:points)need(word()==v.rank,"rank mismatch");
    for(int x=0;x<(int)points.size();x++)for(auto e:points[x].out)
        need(word()==x&&word()==e.y&&word()==e.t,"edge mismatch");
    need(input.get()==EOF,"comparison not at EOF");
    cout<<"MATCH all keys, ranks and covers"<<endl;
}
void labels(const string& path){
    ifstream in(path);need(in.good(),"read labels");
    int low=INT32_MAX,high=0;
    for(auto& v:points)for(auto& e:v.out){
        need(bool(in>>e.label)&&e.label>0,"positive edge labels");
        low=min(low,e.label);high=max(high,e.label);
    }
    in>>ws;need(in.eof(),"extra labels");cout<<"labels "<<low<<".."<<high<<endl;
}
using Word=array<int,8>;
struct Data{
    Word least{},rising{};
    Int paths=0;
    int hits=0;
};
vector<Data> test;
Word walk{};
void visit(int x,int d,bool up){
    Data& r=test[x];--r.paths;
    if(up)++r.hits;
    for(int i=0;i<d;i++)if(walk[i]!=r.least[i]){
        if(up||walk[i]<r.least[i])throw runtime_error("path comparison");
        break;
    }
    for(const auto& e:points[x].out){
        walk[d]=e.label;visit(e.y,d+1,up&&(d==0||walk[d-1]<e.label));
    }
}
void verify(int ca,bool all){
    int n=(int)points.size();test.resize(n);
    array<Int,9> closed{},saturated{};
    vector<int> q;vector<Int> mob(n);mob[0]=1;
    for(int s=0;s<n;s++){
        q.clear();q.push_back(s);
        test[s].paths=1;test[s].hits=1;
        for(size_t j=0;j<q.size();j++){
            int x=q[j],d=points[x].rank-points[s].rank;
            auto& from=test[x];
            if(from.hits!=1||from.rising!=from.least){
                cerr<<"non-EL interval "<<s<<" "<<x<<" length="<<d<<" rising="<<from.hits<<endl;
                throw runtime_error("EL");
            }
            ++closed[d];saturated[d]+=from.paths;
            if(x!=s)mob[x]-=mob[s];
            for(const auto& edge:points[x].out){
                auto& to=test[edge.y];
                Word z=from.least;z[d]=edge.label;
                if(!to.paths){q.push_back(edge.y);to.least=z;}
                else if(z<to.least)to.least=z;
                to.paths+=from.paths;
                if(d==0||from.rising[d-1]<edge.label){
                    ++to.hits;to.rising=z;
                }
            }
        }
        if(all){
            for(int x:q)test[x].hits=0;
            visit(s,0,true);
            for(int x:q)if(test[x].paths||test[x].hits!=1)throw runtime_error("path counts");
        }
        for(int x:q)test[x]=Data{};
    }
    need(mob.back()==mu[ca],"Mobius invariant");
    cout<<"intervals";for(auto v:closed)cout<<" "<<v;cout<<endl;
    cout<<"saturated";for(auto v:saturated)cout<<" "<<v;cout<<endl;
    cout<<"PASS E8a"<<ca<<" nontrivial="<<accumulate(closed.begin()+1,closed.end(),Int(0))
        <<" paths="<<accumulate(saturated.begin(),saturated.end(),Int(0))
        <<" mu="<<mob.back()<<" all_paths_walked="<<(all?"yes":"no")<<endl;
}
}
int main(int ac,char**av)try{
    need(ac>=3,"verify case labels [--all] [--compare graph.bin] [--graph output.graph]");
    string arg=av[1];need(arg.size()==1&&arg[0]>='0'&&arg[0]<='8',"case index");
    int ca=arg[0]-'0';bool all=false;const char* cmp=nullptr;const char* dest=nullptr;
    for(int i=3;i<ac;i++){
        if(string(av[i])=="--all")all=true;
        else if(string(av[i])=="--compare"&&i+1<ac)cmp=av[++i];
        else if(string(av[i])=="--graph"&&i+1<ac)dest=av[++i];
        else throw runtime_error("unrecognized argument");
    }
    system8();construct(ca);if(cmp)compare_graph(ca,cmp);labels(av[2]);verify(ca,all);
    if(dest){
        need(!ifstream(dest).good(),"output graph already exists");
        ofstream of(dest,ios::binary);need(of.good(),"graph output");
        for(const auto& v:points){
            of<<v.rank;for(const auto& e:v.out)of<<' '<<e.y<<' '<<e.label;
            of<<'\n';
        }
        of.close();need(of.good(),"incomplete graph output");
    }
    return 0;
}catch(const exception& e){cerr<<"REJECT "<<e.what()<<endl;return 1;}
