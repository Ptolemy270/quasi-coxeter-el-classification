#include "common.hpp"
using Root=array<int,H>;
using W=array<B,2*N>;
struct System8{
    vector<Root>A;
    array<int,H> simple{};
    array<W,N> R;
    W id{};
    static inline int inner(const Root& a,const Root& b){
        int v=2*inner_product(a.begin(),a.end(),b.begin(),0);
        for(int e:{13,24,34,45,56,67,78}){
            int i=e/10-1,j=e%10-1;v-=a[i]*b[j]+a[j]*b[i];
        }
        return v;
    }
    static Root act(Root a,const Root& b){
        int v=inner(a,b); for(int i=0;i<H;i++)a[i]-=v*b[i]; return a;
    }
    System8(){
        set<Root> all;
        for(int i=0;i<H;i++){Root r{};r[i]=1;A.push_back(r);all.insert(r);}
        for(int j=0;j<(int)A.size();j++)for(int i=0;i<H;i++){
            auto a=act(A[j],A[i]);if(all.insert(a).second)A.push_back(a);
        }
        assert(A.size()==2*N);A.clear();
        for(auto a:all)if(*min_element(a.begin(),a.end())>=0)A.push_back(a);
        assert(A.size()==N);
        for(int j=0;j<N;j++){auto a=A[j];for(auto& i:a)i=-i;A.push_back(a);}
        map<Root,int> which;
        for(int j=0;j<2*N;j++){which[A[j]]=j;id[j]=B(j);}
        for(int i=0;i<H;i++){Root r{};r[i]=1;simple[i]=which.at(r);}
        for(int j=0;j<N;j++)for(int i=0;i<2*N;i++)R[j][i]=B(which.at(act(A[i],A[j])));
    }
    static W mul(const W& x,const W& y){W z;for(int i=0;i<2*N;i++)z[i]=x[y[i]];return z;}
    Key key(const W& x)const{Key b;for(int i=0;i<H;i++)b[i]=x[simple[i]];return b;}
    // Orbit average projects a vector onto Fix(y). Use it once per cycle.
    template<class F> void desc(const W& y,F add)const{
        bool seen[2*N]={};
        for(int i=0;i<N;i++){
            if(seen[i])continue;
            int j=i;Root s{};
            do{
                for(int k=0;k<H;k++)s[k]+=A[j][k];
                seen[j]=true;j=y[j];
            }while(j!=i);
            if(s==Root{})do{if(j<N)add(j);j=y[j];}while(j!=i);
        }
    }
    Graph make(int ca,int ord,const string& word)const{
        Graph g;g.kase=ca;
        W w=id;for(char c:word)w=mul(w,R[simple[c-'1']]);
        W v=w;int o=1;while(v!=id&&o<=ord){v=mul(v,w);o++;}assert(o==ord&&v==id);
        int nr=0;desc(w,[&](int){++nr;});assert(nr==N);
        map<Key,W> layer,next;
        layer.emplace(key(w),w);
        // Store in downward traversal order, sort each layer by the 8 images.
        for(int k=H;k>=0;k--){
            int start=(int)g.key.size(),row=(int)g.E.size();
            int sz=(int)layer.size();
            for(auto it=layer.rbegin();it!=layer.rend();++it){
                const auto& [ky,y]=*it;int iy=(int)g.key.size();g.key.push_back(ky);g.level.push_back(k);
                desc(y,[&](int t){
                    auto x=mul(y,R[t]);auto [at,ok]=next.emplace(key(x),x);assert(ok||at->second==x);
                });
            }
            map<Key,int> table;int ptr=start+sz;
            for(auto i=next.rbegin();i!=next.rend();++i)table[i->first]=ptr++;
            int iy=start;
            for(auto it=layer.rbegin();it!=layer.rend();++it,iy++){
                auto& y=it->second;
                desc(y,[&](int t){
                    Key b{};for(int i=0;i<H;i++)b[i]=y[R[t][simple[i]]];
                    g.E.push_back({table.at(b),iy,t});
                });
            }
            if(k==0)assert(sz==1&&layer.begin()->second==id&&next.empty());
            layer.swap(next);next.clear();
        }
        reverse(g.key.begin(),g.key.end());reverse(g.level.begin(),g.level.end());int n=(int)g.key.size();
        for(auto& [x,y,t]:g.E){x=n-1-x;y=n-1-y;}
        sort(g.E.begin(),g.E.end(),[](auto& a,auto& b){return tie(a.x,a.t)<tie(b.x,b.t);});
        g.index();
        v=id;set<int> spanning;int z=0;
        cout<<"root factors";
        while(!g.up[z].empty()){
            auto [x,y,t]=g.E[g.up[z][0]];v=mul(v,R[t]);cout<<" "<<t;z=y;spanning.insert(t);
        }
        assert(spanning.size()==H&&v==w);
        for(;;){
            int count=(int)spanning.size();
            for(int i:spanning)for(int j:spanning)spanning.insert(R[i][j]%N);
            if(count==(int)spanning.size())break;
        }
        cout<<" closure="<<spanning.size()<<endl;assert(spanning.size()==N);
        return g;
    }
};
void stats(const Graph& g,string tag){
    using Int=long long;
    vector<Int> mu(g.n),f(g.n);
    array<Int,9> intervals{},chains{};
    Int pairs=0,threshold=0,trans=0;
    vector<int> q;mu[0]=1;
    for(int x=0;x<g.n;x++){
        Int a=g.up[x].size(),b=g.dn[x].size(),c=a*(a-1)/2;
        pairs+=c;threshold+=c*b;trans+=c*(a-2)/3;
        q.clear();q.push_back(x);f[x]=1;
        for(int j=0;j<(int)q.size();j++){
            int y=q[j],d=g.level[y]-g.level[x];intervals[d]++;chains[d]+=f[y];
            if(y!=x)mu[y]-=mu[x];
            for(int e:g.up[y]){
                int z=g.E[e].y;if(!f[z])q.push_back(z);f[z]+=f[y];
            }
            f[y]=0;
        }
    }
    cout<<"E8a"<<g.kase<<" n="<<g.n<<" m="<<g.m<<" mu="<<mu.back()<<" pairs="<<pairs<<" threshold="<<threshold<<" trans="<<trans<<endl;
    cout<<"intervals";printv(intervals);cout<<"chains";printv(chains);
    array<int,9> size{};for(int l:g.level)size[l]++;
    cout<<"vertices";printv(size);
    map<array<int,3>,int> triples;int tri=0;
    g.rows([&](int x,int y,int len,const auto& p){
        if(len==3){
            int a=g.E[p[0].first].t,b=g.E[p[0].second].t,c=g.E[p[1].first].t+g.E[p[2].first].t-b;
            assert(a<b&&a<c&&b!=c);
            for(int j=1;j<3;j++){
                auto [e,f]=p[j];int t=g.E[e].t,u=g.E[f].t;
                assert((t==b&&u==c)||(t==c&&u==a));
            }
            triples[{a,b,c}]++;tri++;
        }
    });
    ofstream out(tag+".grp");out<<N<<" "<<triples.size()<<"\n";
    for(auto [r,count]:triples)out<<r[0]<<" "<<r[1]<<" "<<r[2]<<" "<<count<<"\n";
    cout<<"3paths="<<tri<<" oriented="<<triples.size()<<" seconds="<<now()<<endl;
}
int main(int argc,char** argv){
    assert(argc==3);System8 s;
    int ca=atoi(argv[1]);string tag="a"+to_string(ca);
    ifstream in(argv[2]);int k,idx,ord;string word;
    while(in>>k>>idx>>ord>>word)if(ca==k){
        cout<<"a"<<k<<" CHEVIE "<<idx<<" order "<<ord<<" word "<<word<<endl;
        auto g=s.make(k,ord,word);g.save(tag+".bin");stats(g,tag);return 0;
    }
    return 2;
}
