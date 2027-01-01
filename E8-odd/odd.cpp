// A standalone C++17 check of a nonzero mod-2 class with zero Sq^2.
// c++ -O2 -std=c++17 odd.cpp -o odd
// ./odd odd.bin
#ifdef NDEBUG
#error Enable the assertions.
#endif
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <map>
#include <numeric>
#include <set>
#include <unordered_map>
#include <vector>
using namespace std;

using Root = array<int,8>;
using Word = array<uint8_t,8>;
using Map = array<int,240>;
constexpr int n = 1814400;
Map reflection[120], id;
vector<Map> group;
vector<int> best[120][120];

Root reflect(Root x, const Root& y) {
    int t = 2 * inner_product(x.begin(), x.end(), y.begin(), 0);
    for (int a : {13,24,34,45,56,67,78}) {
        int i = a/10 - 1, j = a%10 - 1;
        t -= x[i]*y[j] + x[j]*y[i];
    }
    for (int i=0; i<8; ++i) x[i] -= t*y[i];
    return x;
}
Map compose(const Map& a, const Map& b) {
    Map c;
    for (int i=0; i<240; ++i) c[i] = a[b[i]];
    return c;
}
void setup(Word seed) {
    vector<Root> v(8);
    for (int i=0; i<8; ++i) v[i][i] = 1;
    set<Root> all(v.begin(),v.end());
    for (size_t i=0; i<v.size(); ++i) for (int j=0; j<8; ++j) {
        Root r = reflect(v[i],v[j]);
        if (all.insert(r).second) v.push_back(r);
    }
    assert(v.size()==240);
    map<Root,int> index;
    vector<Root> roots;
    for (auto x : all) if (*min_element(x.begin(),x.end())>=0) roots.push_back(x);
    assert(roots.size()==120);
    for (int i=0; i<120; ++i) {
        auto x=roots[i];
        for (int& a : x) a=-a;
        roots.push_back(x);
    }
    for (int i=0; i<240; ++i) index[roots[i]]=i;
    for (int i=0; i<120; ++i) for (int j=0; j<240; ++j)
        reflection[i][j]=index.at(reflect(roots[j],roots[i]));
    iota(id.begin(),id.end(),0);
    Map w=id, product=id;
    for (int j=0; j<5; ++j) for (int i=0; i<8; ++i)
        w=compose(w,reflection[index.at(v[i])]);
    for (int a : seed) product=compose(product,reflection[a]);
    assert(product==w);
    // Certify that the reflections in the seed generate the full group.
    set<int> orbit(seed.begin(),seed.end());
    vector<int> todo(orbit.begin(),orbit.end());
    for (size_t j=0; j<todo.size(); ++j) for (int i : seed) {
        int k=reflection[i][todo[j]];
        if (orbit.insert(k).second) todo.push_back(k);
    }
    assert(orbit.size()==240);
    for (int j=0; j<240; ++j) assert(w[w[w[j]]]==(j+120)%240);

    auto p = [&](Root r) {
        int i=index.at(r);
        return compose(reflection[i],reflection[w[i]%120]);
    };
    Root b=v[6]; b[7]++;
    auto a=p(v[1]);
    assert(compose(a,compose(a,a))==id);
    vector<Map> generators={w, p(v[0]), p(v[5]), compose(compose(a,a),p(b))};
    for (auto& g : generators) assert(compose(g,w)==compose(w,g));
    // Forget signs only after checking commutation on all signed roots.
    for (auto& g : generators) for (int& x : g) x%=120;
    for (int& x : id) x%=120;
    group.push_back(id);
    set<Map> seen{id};
    for (size_t j=0; j<group.size(); ++j) for (auto& g : generators) {
        auto q=compose(g,group[j]);
        if (seen.insert(q).second) group.push_back(q);
    }
    assert(group.size()==243);
    // Keep all minimizers of the first two letters to resolve ties below.
    for (int i=0; i<120; ++i) for (int j=0; j<120; ++j) {
        int m=14400;
        auto& s=best[i][j];
        for (int k=0; k<243; ++k) {
            int t=120*group[k][i]+group[k][j];
            if (t<m) {m=t; s.clear();}
            if (t==m) s.push_back(k);
        }
    }
}
Word least(const Word& u) {
    Word v=u;
    for (int k : best[u[0]][u[1]]) {
        Word q;
        for (int i=0; i<8; ++i) q[i]=uint8_t(group[k][u[i]]);
        if (q<v) v=q;
    }
    return v;
}
vector<array<int,7>> moveTo(n);
void graph() {
    Word seed={119,118,117,116,115,70,88,56};
    setup(seed);
    vector<Word> words;
    unordered_map<uint64_t,int> ids;
    ids.reserve(n);
    auto insert = [&](const Word& a) {
        auto b=least(a);
        uint64_t k=0;
        for (int x : b) k=120*k+x;
        auto q=ids.emplace(k,int(words.size()));
        if (q.second) words.push_back(b);
        assert(words.size()<=n);
        return q.first->second;
    };
    insert(seed);
    for (int i=0; i<int(words.size()); ++i) for (int j=0; j<7; ++j) {
        Word u=words[i];
        int a=u[j], b=u[j+1];
        u[j]=uint8_t(b);
        u[j+1]=uint8_t(reflection[b][a]%120);
        moveTo[i][j]=insert(u);
    }
    assert(words.size()==n);
    vector<int> ranks(n),ord(n);
    iota(ord.begin(),ord.end(),0);
    sort(ord.begin(),ord.end(),[&](int i,int j){return words[i]<words[j];});
    for (int i=0; i<n; ++i) ranks[ord[i]]=i;
    auto old=moveTo;
    for (int j=0; j<7; ++j) {
        vector<bool> seen(n);
        for (int i=0; i<n; ++i) {
            int u=old[ord[i]][j], v=old[u][j];
            assert(!seen[u] && (v==ord[i] || old[v][j]==ord[i]));
            seen[u]=true;
            moveTo[i][j]=ranks[u];
        }
    }
    cout<<"PASS group "<<group.size()<<" facets "<<n<<" moves "<<7*n<<endl;
}

// One bit per orbit of faces, ordered by the least refining facet.
struct Components {
    vector<int> root;
    Components() : root(n) {iota(root.begin(),root.end(),0);}
    int find(int i) {
        while (i!=root[i]) {root[i]=root[root[i]]; i=root[i];}
        return i;
    }
    void omit(int j) {
        for (int i=0; i<n; ++i) {
            int a=find(i), b=find(moveTo[i][j]);
            root[max(a,b)]=min(a,b);
        }
        for (int i=0; i<n; ++i) find(i);
    }
};
struct Tape {
    ifstream in;
    int used=0, x=0;
    explicit Tape(const char* path) : in(path,ios::binary) {assert(in);}
    int get() {
        if (used%8==0) {x=in.get(); assert(x>=0);}
        int bit=(x>>(used%8))&1;
        ++used;
        return bit;
    }
};
int main(int argc,char** argv) {
    assert(argc==2);
    Tape file(argv[1]);
    graph();
    vector<unsigned> f(n);
    vector<int> defect(n), parity(n);
    int nf=0,ng=0,sz=0,wf=0,wg=0;
    unsigned pairBit[128]={};
    int pos=0;
    for (int j=0; j<7; ++j) {
        Components a;
        a.omit(j);
        vector<int> value(n);
        for (int i=0; i<n; ++i) {
            if (a.root[i]==i) {value[i]=file.get(); ++ng; wg+=value[i];}
            parity[i]^=value[a.root[i]];
        }
        for (int k=j+1; k<7; ++k) {
            auto b=a;
            b.omit(k);
            int pair=(1<<j)|(1<<k);
            unsigned t=pairBit[pair]=1u<<pos++;
            for (int i=0; i<n; ++i) {
                if (b.root[i]==i) {value[i]=file.get(); ++nf; wf+=value[i];}
                if (value[b.root[i]]) {f[i]|=t; defect[i]^=pair;}
            }
        }
    }
    assert(ng==5140800 && nf==5387040);
    cout<<"PASS faces "<<ng<<" and "<<nf<<". Weights g "<<wg<<" f "<<wf<<endl;
    vector<unsigned> terms;
    for (int u=0; u<128; ++u) {
        int p=0,q=0,k=0;
        for (int j=0; j<7; ++j) if (u&(1<<j)) {
            ++k;
            if ((j+k)%2) p|=1<<j;
            else q|=1<<j;
        }
        if (k==4 && pairBit[p] && pairBit[q]) terms.push_back(pairBit[p]|pairBit[q]);
    }
    assert(terms.size()==9);
    int raw=0;
    for (int i=0; i<n; ++i) {
        assert(defect[i]==0);
        int square=0;
        for (unsigned t : terms) square^=((t&f[i])==t);
        assert(parity[i]==square);
        raw+=square;
    }
    cout<<"PASS delta f = 0, f cup_2 f = delta g. Raw weight "<<raw<<endl;

    // The cycle has support only at ranks 3 to 7.
    Components a;
    a.omit(0); a.omit(1);
    vector<int> support;
    int pairing=0;
    for (int i=0; i<n; ++i) if (a.root[i]==i) {
        ++sz;
        if (file.get()) {support.push_back(i); pairing^=(f[i]&1u);}
    }
    assert(sz==152640 && file.used==10680480 && file.in.peek()==EOF);
    for (int j=2; j<7; ++j) {
        auto b=a;
        b.omit(j);
        vector<bool> v(n);
        for (int i : support) v[b.root[i]].flip();
        for (bool x : v) assert(!x);
    }
    assert(pairing==1);
    cout<<"PASS cycle "<<support.size()<<" pairing "<<pairing<<" bits "<<file.used<<endl;
    return 0;
}
