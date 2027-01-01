#pragma once
#include <algorithm>
#include <array>
#include <stdexcept>
#include <cassert>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <limits>
#include <map>
#include <numeric>
#include <queue>
#include <random>
#include <set>
#include <string>
#include <tuple>
#include <unordered_map>
#include <utility>
#include <vector>
using namespace std;
inline const auto t0=chrono::steady_clock::now();
inline double now(){return chrono::duration<double>(chrono::steady_clock::now()-t0).count();}
inline void ensure(bool test,const string& message){if(!test)throw runtime_error(message);}
constexpr int N=120,H=8;
using B=uint8_t;
using Key=array<B,H>;
struct Edge{int x,y,t;};
struct Graph{
    int kase,n,m;
    vector<Key> key;
    vector<int> level;
    vector<Edge> E;
    vector<vector<int>> up,dn;
    void index(){
        n=(int)level.size();m=(int)E.size();up.resize(n);dn.resize(n);
        for(int i=0;i<m;i++){
            auto [x,y,t]=E[i];up[x].push_back(i);dn[y].push_back(i);
            assert(x<y&&level[x]+1==level[y]&&0<=t&&t<N);
        }
    }
    void save(string file)const{
        ofstream out(file,ios::binary);int head[]={kase,n,m};
        out.write((char*)head,sizeof(head));out.write((char*)key.data(),n*sizeof(Key));
        out.write((char*)level.data(),n*sizeof(int));out.write((char*)E.data(),m*sizeof(Edge));
        ensure(out.good(),"write graph");
    }
    void load(string file){
        ifstream in(file,ios::binary);int head[3];
        in.read((char*)head,sizeof(head));ensure(in.good(),"read "+file);kase=head[0];n=head[1];m=head[2];
        key.resize(n);level.resize(n);E.resize(m);
        in.read((char*)key.data(),n*sizeof(Key));in.read((char*)level.data(),n*sizeof(int));in.read((char*)E.data(),m*sizeof(Edge));
        ensure(in.good(),"short graph");index();
    }
    // All rank-two intervals in canonical order (x,y); each path is a pair of edge indices.
    template<class F> void rows(F process)const{
        vector<array<pair<int,int>,3>> paths(n);
        vector<int> endpoints,cnt(n);
        for(int x=0;x<n;x++){
            for(int e:up[x])for(int f:up[E[e].y]){
                int y=E[f].y;
                if(cnt[y]==0)endpoints.push_back(y);
                assert(cnt[y]<3);paths[y][cnt[y]++]={e,f};
            }
            sort(endpoints.begin(),endpoints.end());
            for(int y:endpoints){
                assert(cnt[y]>=2);process(x,y,cnt[y],paths[y]);cnt[y]=0;
            }
            endpoints.clear();
        }
    }
};
template<class A> void printv(const A& a){for(auto x:a)cout<<" "<<+x;cout<<endl;}
