#pragma once
#include "common.hpp"
using Trip=array<int,3>;
struct Row{
    Trip e,f;int g;
    int size()const{return e[2]<0?2:3;}
};
struct Group{
    Trip roots;int gap,count=0;
};
struct Choice{
    const Graph& P;
    vector<int> rank,pos,di,start,which,idx;
    vector<Row> rows;
    vector<Group> groups;
    vector<array<int,4>> diag;
    vector<B> win;
    static int lit(int r,int j){return 3*r+1+j;}
    static int row(int t){return (abs(t)-1)/3;}
    static int opt(int t){return (abs(t)-1)%3;}
    bool is(int t)const{return (win[row(t)]==opt(t))==(t>0);}
    Choice(const Graph& graph,string ord,int rotation,bool heavy=true):P(graph){
        const int n=P.n,m=P.m;
        vector<int> order(N);rank.resize(N);iota(order.begin(),order.end(),0);
        if(ord!="-"){
            ifstream in(ord);int z,q;ensure(in.good(),"read "+ord);
            while(in>>z>>q)for(int& a:order)ensure(bool(in>>a),"short priority");
        }
        assert(set<int>(order.begin(),order.end()).size()==N);
        for(int i=0;i<N;i++)rank.at(order[(i+rotation)%N])=i;
        int base=0;idx.resize(n+1);pos.resize(m);di.resize(m);
        for(int x=0;x<n;x++){
            idx[x]=base;int a=0,b=0;
            for(int e:P.up[x])pos[e]=a++;
            for(int e:P.dn[x])di[e]=b++;
            base+=a*b;
        }
        idx[n]=base;which.resize(base);start.resize(n+1);
        map<Trip,int> dict;rows.reserve(base/2);
        int prev=-1;
        P.rows([&](int x,int y,int len,const auto& p){
            int r=(int)rows.size();while(prev<x)start[++prev]=r;
            Row z{{-1,-1,-1},{-1,-1,-1},-1};
            for(int j=0;j<len;j++){
                auto [e,f]=p[j];int k=j;
                while(k&&rank[P.E[z.e[k-1]].t]>rank[P.E[e].t]){
                    z.e[k]=z.e[k-1];z.f[k]=z.f[k-1];k--;
                }
                z.e[k]=e;z.f[k]=f;
            }
            Trip a{};
            for(int j=0;j<3;j++){
                if(j>=len){a[j]=-1;continue;}
                int e=z.e[j],f=z.f[j],u=P.E[e].y;
                a[j]=P.E[e].t;
                int s=idx[u]+di[e]*int(P.up[u].size())+pos[f];assert(!which[s]);which[s]=lit(r,j);
            }
            auto [it,ok]=dict.emplace(a,(int)dict.size());
            if(ok)groups.push_back({a,rank[a[1]]-rank[a[0]]});
            z.g=it->second;groups[z.g].count++;rows.push_back(z);
        });
        while(prev<n)start[++prev]=(int)rows.size();
        assert(groups.size()==(size_t)start[1]);win.resize(rows.size());
        if(!heavy)return;
        // At most one of the two diagonal atoms of an A3 can precede all its neighbors.
        struct Info{
            int len=0;int atom[6],degree[6],ts[6][3];
            void push(int a,int z){
                int i=0;while(i<len&&atom[i]!=a)i++;
                if(i==len){assert(i<6);len++;atom[i]=a;degree[i]=0;}
                assert(degree[i]<3);ts[i][degree[i]++]=z;
            }
        };
        vector<Info> info(n);
        vector<int> seen;
        for(int x=0;x<n;x++){
            for(int r=start[x];r<start[x+1];r++){
                auto& z=rows[r];int a=P.E[z.f[0]].y;
                for(int h:P.up[a]){
                    int y=P.E[h].y;auto& it=info[y];
                    if(!it.len)seen.push_back(y);
                    for(int j=0;j<z.size();j++)it.push(z.e[j],lit(r,j));
                }
            }
            for(int y:seen){
                auto& it=info[y];assert(it.len==6||it.len==3||it.len==4);
                if(it.len==6){
                    array<int,4> c{};int b=0;for(int i=0;i<6;i++)if(it.degree[i]==2){
                        assert(b<=2);c[b++]=it.ts[i][0];c[b++]=it.ts[i][1];
                    }
                    assert(b==4);diag.push_back(c);
                }
                it.len=0;
            }
            seen.clear();
        }
    }
    void write(string tag,const vector<int>& labels)const{
        int changes=(int)count_if(win.begin(),win.end(),[](B v){return v;});
        ofstream out(tag+".fix");out<<P.kase<<" "<<changes<<"\n";
        vector<int> ord(N);for(int i=0;i<N;i++)ord[rank[i]]=i;
        for(int i:ord)out<<i<<" ";out<<"\n";
        for(int r=0;r<(int)win.size();r++)if(win[r]){
            auto& z=rows[r];
            out<<P.E[z.e[0]].x<<" "<<P.E[z.f[0]].y<<" "<<P.E[z.e[win[r]]].t<<"\n";
        }
        ensure(out.good(),"write fix");
        ofstream file(tag+".el");
        for(int v:labels)file<<v<<"\n";
        ensure(file.good(),"write el");
        cout<<"candidate "<<tag<<" changes="<<changes<<" max="<<*max_element(labels.begin(),labels.end())<<endl;
    }
    // Returns longest weighted path from a virtual source. On any cycle, learn a blocking clause.
    template<class F> int topology(F cut,vector<int>& lab,int maxcuts=25000)const{
        int m=P.m;vector<int> off(m+1,0);
        auto arcs=[&](auto emit){
            for(int r=0;r<(int)rows.size();r++){
                auto& z=rows[r];int w=win[r],t=lit(r,w);
                emit(z.e[w],z.f[w],t);
                for(int j=0;j<z.size();j++)if(j!=w){
                    emit(z.e[w],z.e[j],t);
                    emit(z.f[j],z.e[j],-lit(r,j));
                }
            }
        };
        arcs([&](int a,int,int){off[a+1]++;});
        partial_sum(off.begin(),off.end(),off.begin());
        vector<pair<int,int>> arcsAt(off[m]);vector<int> cursor=off;
        arcs([&](int a,int b,int t){arcsAt[cursor[a]++]={b,t};});
        vector<int> in(m),q(m);int c=0;
        for(auto [b,t]:arcsAt)in[b]++;
        for(int i=0;i<m;i++)if(!in[i])q[c++]=i;
        lab.assign(m,1);
        for(int j=0;j<c;j++){
            int a=q[j];
            for(int k=off[a];k<off[a+1];k++){
                auto [b,t]=arcsAt[k];lab[b]=max(lab[b],lab[a]+int(t>0));if(!--in[b])q[c++]=b;
            }
        }
        if(c==m)return 0;
        int cuts=0;vector<int> st,why,cl,mark(m);cursor=off;
        for(int i=0;i<m&&cuts<maxcuts;i++){
            if(!in[i]||mark[i])continue;
            st.push_back(i);why.push_back(0);mark[i]=1;
            while(st.size()){
                int a=st.back();
                if(cursor[a]==off[a+1]){
                    mark[a]=-1;st.pop_back();why.pop_back();continue;
                }
                auto [b,t]=arcsAt[cursor[a]++];int nb=mark[b];if(nb<0)continue;
                if(nb==0){st.push_back(b);why.push_back(t);mark[b]=(int)st.size();continue;}
                if(cuts>=20&&st.size()>nb+25)continue;
                cl.clear();for(int j=nb;j<(int)st.size();j++)cl.push_back(-why[j]);
                cl.push_back(-t);cut(cl);if(++cuts>=maxcuts)break;
            }
        }
        assert(cuts);return cuts;
    }
};
