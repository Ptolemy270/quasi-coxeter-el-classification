// Second, independent proof of lower homology via the actual order complex.
// C++17. Input-free. Does not use the classification, Gram matrices or Hurwitz transitivity.
#ifdef NDEBUG
#error Assertions must be enabled.
#endif
#define main unused_search_main
#include "search/make.cpp"
#undef main
#include <bitset>
#include <functional>
#include <sstream>

using Code = array<B,N>;
struct Cell {
    int parent, x, size, stab;
    // y -> (representative child, permutation sending y to that representative)
    map<int,pair<int,int>> extend;
    vector<int> boundary;
};
struct Complex {
    Graph g;
    vector<Code> group;
    vector<int> inverse;
    vector<array<int,N>> next;
    vector<Key> path;
    vector<vector<int>> upper;
    vector<Cell> cells;
    array<vector<int>,8> bySize;
    array<long long,8> raw{};
    vector<int> ordinal;

    void init() {
        System8 s;
        string word;
        for(int i=0;i<5;i++)word+="12345678";
        g=s.make(8,6,word);
        assert(g.n==102014 && g.m==983040);
        W w=s.id;
        for(char c:word)w=s.mul(w,s.R[s.simple[c-'1']]);
        auto lines=[](const W& a){
            Code p;
            for(int i=0;i<N;i++)p[i]=a[i]%N;
            return p;
        };
        set<Code> generators;
        for(int i=0;i<N;i++){
            W a=s.mul(s.R[i],s.R[w[i]%N]);
            assert(s.mul(w,a)==s.mul(a,w));
            generators.insert(lines(a));
        }
        map<Code,int> ids;
        auto add=[&](const Code& x){
            if(ids.emplace(x,(int)group.size()).second)group.push_back(x);
        };
        add(lines(s.id));
        for(int k=0;k<(int)group.size();k++)for(const auto& a:generators){
            Code p;
            for(int i=0;i<N;i++)p[i]=a[group[k][i]];
            add(p);
        }
        for(const auto& a:group){
            Code p;
            for(int i=0;i<N;i++)p[a[i]]=i;
            inverse.push_back(ids.at(p));
        }
        assert(group.size()==77760);
        cout<<"centralizing line permutations "<<group.size()<<endl;
        next.resize(g.n);
        path.resize(g.n);
        upper.resize(g.n);
        for(auto [x,y,t]:g.E){
            assert(!next[x][t]);
            next[x][t]=y;
            path[y]=path[x];
            path[y][g.level[x]]=B(t);
        }
    }
    // Conjugate a vertex by conjugating the right factors of one reduced path.
    int image(int a,int x)const{
        int y=0;
        for(int i=0;i<g.level[x];i++){
            y=next[y][group[a][path[x][i]]];
            assert(y>0);
        }
        return y;
    }
    const vector<int>& candidates(int x){
        auto& q=upper[x];
        if(!q.empty()||g.level[x]>=7)return q;
        vector<char> seen(g.n);
        q.push_back(x);
        for(int k=0;k<(int)q.size();k++)for(int h:g.up[q[k]]){
            int y=g.E[h].y;
            if(y==g.n-1||seen[y])continue;
            seen[y]=1;q.push_back(y);
        }
        q.erase(q.begin());
        sort(q.begin(),q.end());
        return q;
    }
    void walk(int x,int parent,int k,const vector<int>& stab){
        assert(!stab.empty() && group.size()%stab.size()==0);
        raw[k]+=group.size()/stab.size();
        const int a=(int)cells.size();
        cells.push_back({parent,x,k,(int)stab.size(),{},{}});
        ordinal.push_back((int)bySize[k].size());
        bySize[k].push_back(a);
        for(int y:candidates(x))if(!cells[a].extend.count(y)){
            int child=(int)cells.size();
            vector<int> sub;
            for(int p:stab){
                int z=image(p,y);
                cells[a].extend.emplace(z,make_pair(child,inverse[p]));
                if(z==y)sub.push_back(p);
            }
            walk(y,a,k+1,sub);
        }
        assert(cells[a].extend.size()==candidates(x).size());
    }
    void build(){
        vector<int> full(group.size());iota(full.begin(),full.end(),0);
        walk(0,-1,0,full);
        for(int a=1;a<(int)cells.size();a++){
            vector<int> flag;
            for(int j=a;j;j=cells[j].parent)flag.push_back(cells[j].x);
            reverse(flag.begin(),flag.end());
            int k=cells[a].size;
            assert((int)flag.size()==k);
            for(int i=0;i<k;i++){
                vector<int> f=flag;
                f.erase(f.begin()+i);
                int b=0;
                for(int j=0;j<k-1;j++){
                    auto [c,p]=cells[b].extend.at(f[j]);
                    b=c;
                    assert(image(p,f[j])==cells[b].x);
                    if(p)for(int r=j+1;r<k-1;r++)f[r]=image(p,f[r]);
                }
                assert(cells[b].size==k-1);
                cells[a].boundary.push_back(b);
            }
        }
        for(int a=1;a<(int)cells.size();a++){
            int k=cells[a].size;
            auto& d=cells[a].boundary;
            for(int i=0;i<k;i++)for(int j=0;j<i;j++){
                assert(d[i]!=d[j]);
                assert(cells[d[i]].boundary[j]==cells[d[j]].boundary[i-1]);
            }
        }
        long long chi=0,chiRaw=0;
        for(int i=0;i<=7;i++){
            int n=(int)bySize[i].size(),sign=(i%2)?1:-1;
            cout<<"dimension "<<i-1<<" orbits "<<n<<" faces "<<raw[i]<<endl;
            chi+=sign*n;chiRaw+=sign*raw[i];
        }
        assert(raw[7]==440899200 && chiRaw==591251 && chi==20);
        cout<<"reduced Euler (orbit, full) "<<chi<<" "<<chiRaw<<endl;
    }
    void top()const{
        // Transpose the boundary. Each row is an unoriented ridge incidence mod 2.
        constexpr int n=5670;
        assert(bySize[7].size()==n);
        vector<bitset<n>> rows(bySize[6].size());
        for(int c:bySize[7])for(int b:cells[c].boundary)rows[ordinal[b]].flip(ordinal[c]);
        vector<int> pivot(n,-1);
        int rk=0;
        for(int i=0;i<(int)rows.size();i++){
            auto& v=rows[i];
            for(int j=0;j<n;j++)if(v[j]){
                if(pivot[j]<0){pivot[j]=i;rk++;break;}
                v^=rows[pivot[j]];
            }
        }
        cout<<"mod 2 top boundary rank "<<rk<<" rational top bound "<<n-rk<<endl;
        assert(rk==5651 && n-rk<20);
        cout<<"LOWER RATIONAL HOMOLOGY IS NONZERO"<<endl;
    }
    // Optional cross-check. All orbit and boundary computations above are finished.
    // Recover the numbering of the paper directly on the interval. No Gram matrices.
    int orbit(const Key& tuple)const{
        array<int,8> flag{};
        int x=0;
        for(int j=0;j<8;j++) {
            x=next[x][tuple[j]];
            assert(x>0 && g.level[x]==j+1);
            flag[j]=x;
        }
        assert(x==g.n-1);
        int a=0;
        for(int j=0;j<7;j++){
            auto [b,p]=cells[a].extend.at(flag[j]);
            assert(image(p,flag[j])==cells[b].x);
            if(p)for(int h=j+1;h<7;h++)flag[h]=image(p,flag[h]);
            a=b;
        }
        return a;
    }
    void compare(const char *table,const char *pairFile)const{
        System8 s;
        // Root line IDs in the positive simple-coordinate order of Section 21.
        // The first expansion of h in the factorization on page 2.
        vector<Key> words{{112,106,107,26,36,23,100,53}};
        vector<int> full{orbit(words[0])};
        set<int> seen{full[0]};
        for(int a=0;a<(int)words.size();a++){
            for(int j=0;j<7;j++){
                Key h=words[a];
                int x=h[j],y=h[j+1];
                h[j]=B(y);
                h[j+1]=B(s.R[y][x]%N);
                int b=orbit(h);
                if(seen.insert(b).second){words.push_back(h);full.push_back(b);}
            }
        }
        assert(full.size()==bySize[7].size());
        vector<int> indices(cells.size(),-1);
        array<vector<int>,8> ordered;
        for(int mask=0;mask<128;mask++){
            for(int b:full){
                int k=7;
                for(int j=6;j>=0;j--)if(!(mask&(1<<j))){
                    b=cells[b].boundary[j];
                    k--;
                }
                assert(cells[b].size==k);
                if(indices[b]<0){
                    indices[b]=(int)ordered[k].size();
                    ordered[k].push_back(b);
                }
            }
        }
        ofstream out(table,ios::binary);
        int entries=0;
        for(int k=0;k<8;k++){
            assert(ordered[k].size()==bySize[k].size());
            for(int b:ordered[k]){
                out<<k;
                for(int row:cells[b].boundary){
                    assert(indices[row]>=0);
                    out<<" "<<indices[row];
                    ++entries;
                }
                out<<"\n";
            }
        }
        out.close();
        assert(out.good());
        cout<<"ordered face orbits "<<cells.size()<<" deletion entries "<<entries<<endl;
        ifstream data(pairFile);
        assert(data.good());
        int n=(int)ordered[5].size(),num[2]={};
        vector<int> z(n),u(n),dz(ordered[4].size());
        for(int i=0;i<2;i++){
            auto& v=i?u:z;
            string line;
            while(getline(data,line)){
                if(!line.empty()&&line.back()=='\r')line.pop_back();
                if(line.empty())break;
                istringstream row(line);
                int t=0,c=0;
                row>>t>>c;
                assert(row && 0<=t && t<n && v[t]==0 && c!=0);
                assert(-9<=c && c<=9 && (i||c==1||c==-1));
                v[t]=c;num[i]++;
            }
        }
        assert(num[0]==42 && num[1]==4658);
        int value=0;
        for(int t=0;t<n;t++){
            value+=z[t]*u[t];
            int a=z[t];
            for(int b:cells[ordered[5][t]].boundary){dz[indices[b]]+=a;a=-a;}
        }
        assert(all_of(dz.begin(),dz.end(),[](int x){return x==0;}));
        for(int a:ordered[6]){
            int v=0,sign=1;
            for(int b:cells[a].boundary){v+=sign*u[indices[b]];sign=-sign;}
            assert(v==0);
        }
        assert(value==12);
        cout<<"INCIDENCE PAIR PASS: cycle "<<num[0]<<" cocycle "<<num[1]<<" pairing "<<value<<endl;
    }
};
int main(int argc,char** argv){
    assert(argc==1 || argc==3);
    Complex X;
    X.init();X.build();X.top();
    if(argc==3)X.compare(argv[1],argv[2]);
    return 0;
}
