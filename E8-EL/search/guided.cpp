#include "choices.hpp"
#include <cmath>
struct Hinge:Choice{
    struct Pair{
        B a=0,b=0;
        signed char d=0;
        B weight=1;
        int x=0,r=-1;
        int loss()const{return d>0?a:(d<0?b:min(a,b));}
    };
    vector<int> offset,ptr,occ,hit,index,bad,age;
    vector<Pair> cmp;
    vector<int> zweight;
    vector<B> best;
    mt19937 rng;
    long long energy=0;
    int conflicts=0,diagonal=0,dcost,it=0,wlim=200,mode=0;
    struct Occ {int k,next,sign;};
    struct Clause {int begin,size,count,weight;};
    vector<int> head,lits;
    vector<Occ> more;
    vector<Clause> cut;
    int cb=0,cycs=0,cost=3;
    int raw()const{return conflicts+dcost*diagonal+cost*cycs;}
    void append(const vector<int>& a){
        int k=(int)cut.size(),cnt=0;
        index.push_back(-1);
        for(int t:a){
            int p=abs(t);
            more.push_back({k,head[p],t<0?-1:1});
            head[p]=(int)more.size()-1;
            lits.push_back(t);
            if(is(t))cnt++;
        }
        assert(!cnt);
        cut.push_back({(int)(lits.size()-a.size()),(int)a.size(),0,cost});
        energy+=cost;cycs++;track(cb+k,true);
    }
    int sel(int n){assert(n>0);return int(rng()%n);}
    int var(int e,int f)const{
        int i=pos[e],j=pos[f];if(i>j)swap(i,j);
        return offset[P.E[e].x]+j*(j-1)/2+i;
    }
    int turn(int i,int e)const{
        int x=P.E[e].x;
        return which[idx[x]+i*int(P.up[x].size())+pos[e]];
    }
    int np;
    Hinge(const Graph& g,string ord,int rot,int seed,int wt):Choice(g,ord,rot),rng(seed),dcost(wt){
        np=0;offset.resize(g.n);
        for(int x=0;x<g.n;x++){
            int n=(int)g.up[x].size();offset[x]=np;np+=n*(n-1)/2;
        }
        cmp.resize(np);
        for(int x=0;x<g.n;x++){
            int n=(int)g.up[x].size();assert(n<=120);
            for(int j=1;j<n;j++)for(int i=0;i<j;i++){
                int a=offset[x]+j*(j-1)/2+i;
                cmp[a].x=(x<<14)|(j<<7)|i;
            }
        }
        for(int r=0;r<(int)rows.size();r++){
            auto& z=rows[r];
            for(int j=1;j<z.size();j++)for(int i=0;i<j;i++){
                Pair& p=cmp[var(z.e[i],z.e[j])];assert(p.r==-1);p.r=r;
            }
        }
        ptr.resize(3*rows.size()+2);
        for(auto& a:diag)for(int t:a)ptr[t+1]++;
        partial_sum(ptr.begin(),ptr.end(),ptr.begin());occ.resize(ptr.back());
        vector<int> location=ptr;for(int i=0;i<(int)diag.size();i++)for(int t:diag[i])occ[location[t]++]=i;
        hit.resize(diag.size());zweight.assign(diag.size(),dcost);
        index.assign(np+diag.size(),-1);age.assign(rows.size(),-99999999);cb=(int)index.size();head.assign(3*rows.size()+1,-1);
    }
    void track(int a,bool violation){
        int& i=index[a];
        if(violation){
            if(i<0){i=(int)bad.size();bad.push_back(a);}
        }else if(i>=0){
            bad[i]=bad.back();index[bad.back()]=i;bad.pop_back();i=-1;
        }
    }
    void reset(){
        energy=conflicts=diagonal=cycs=0;
        for(int k=0;k<(int)cut.size();k++){
            auto& c=cut[k];c.count=0;
            for(int p=c.begin;p<c.begin+c.size;p++)if(is(lits[p]))c.count++;
            if(!c.count){energy+=c.weight;cycs++;}track(cb+k,!c.count);
        }
        for(int a=0;a<np;a++){
            auto& p=cmp[a];
            int x=p.x>>14,i=p.x&127,j=(p.x>>7)&127;
            int e=P.up[x][i],f=P.up[x][j];
            p.a=p.b=p.d=0;
            if(p.r>=0){
                int w=rows[p.r].e[win[p.r]];
                if(e==w)p.d=1;
                if(f==w)p.d=-1;
            }
            for(int b=0;b<(int)P.dn[x].size();b++){
                bool s=is(turn(b,e)),t=is(turn(b,f));
                p.a+=s&&!t;p.b+=t&&!s;
            }
            int loss=p.loss();energy+=(long long)p.weight*loss;conflicts+=loss;track(a,loss>0);
        }
        for(int d=0;d<(int)diag.size();d++){
            int h=0;for(int t:diag[d])h+=is(t);
            hit[d]=h;if(h==4){diagonal++;energy+=zweight[d];}
            track(np+d,h==4);
        }
    }
    template<bool real> void charge(int a,int before){
        Pair& p=cmp[a];int after=p.loss(),dv=after-before;
        if(dv){
            conflicts+=dv;energy+=p.weight*dv;
            if constexpr(real)track(a,after!=0);
        }
    }
    template<bool real> void flip(int r,int j,int d){
        auto& z=rows[r];int e=z.e[j],f=z.f[j],x=P.E[f].x,h=pos[f];
        int t=lit(r,j);
        for(int l=head[t];l>=0;l=more[l].next){
            auto& z=more[l];auto& c=cut[z.k];int before=c.count;
            c.count+=d*z.sign;
            if(before==0||c.count==0){
                int change=c.count==0?1:-1;
                energy+=change*c.weight;cycs+=change;
                if constexpr(real)track(cb+z.k,c.count==0);
            }
        }
        for(int l=ptr[t];l<ptr[t+1];l++){
            int k=occ[l],q=hit[k];hit[k]+=d;
            if(q==4||hit[k]==4){
                diagonal+=d;energy+=d*zweight[k];if constexpr(real)track(np+k,d==1);
            }
        }
        int first=idx[x]+di[e]*(int)P.up[x].size();
        for(int b:P.up[x])if(b!=f){
            int a=var(f,b);auto& p=cmp[a];
            int before=p.loss();bool s=is(which[first+pos[b]]);
            if(h<pos[b]){if(s)p.b-=d;else p.a+=d;}
            else{if(s)p.a-=d;else p.b+=d;}
            charge<real>(a,before);
        }
    }
    template<bool real> void change(int r,int j){
        auto& z=rows[r];int old=win[r];if(old==j)return;
        for(int h=1;h<z.size();h++)for(int k=0;k<h;k++){
            int a=var(z.e[k],z.e[h]);Pair& p=cmp[a];
            int before=p.loss();
            int d=pos[z.e[k]]<pos[z.e[h]]?1:-1;
            p.d=(signed char)(j==k?d:(j==h?-d:0));charge<real>(a,before);
        }
        flip<real>(r,old,-1);flip<real>(r,j,1);win[r]=(B)j;
    }
    vector<int> moves;
    void ask(int t,bool v){
        int r=row(t);if(is(t)==v)return;
        if(v)moves.push_back(t);else for(int i=0;i<rows[r].size();i++)if(i!=opt(t))moves.push_back(lit(r,i));
    }
    void suggest(int a){
        moves.clear();
        if(a>=cb){
            auto& c=cut[a-cb];assert(c.count==0);
            int lo=c.begin,hi=lo+c.size;
            if(hi-lo<=60){for(int p=lo;p<hi;p++)ask(abs(lits[p]),lits[p]>0);}
            else for(int j=0;j<60;j++){int p=lo+sel(hi-lo);ask(abs(lits[p]),lits[p]>0);}
            assert(!moves.empty());return;
        }
        if(a>=np){for(int t:diag[a-np])ask(t,false);return;}
        auto& p=cmp[a];
        int x=p.x>>14,i=p.x&127,j=(p.x>>7)&127;
        int e=P.up[x][i],f=P.up[x][j];
        if(p.r>=0)ask(lit(p.r,win[p.r]),false);
        for(int b=0;b<(int)P.dn[x].size();b++){
            int u=turn(b,e),v=turn(b,f);
            bool s=is(u),t=is(v);
            if(s&& !t &&p.d>=0){ask(u,false);ask(v,true);}
            else if(!s&&t&&p.d<=0){ask(u,true);ask(v,false);}
        }
        assert(!moves.empty());
    }
    void boost(int a,int delta){
        if(a<np){
            auto& p=cmp[a];
            if(p.weight+delta>0&&p.weight+delta<=wlim){p.weight+=delta;energy+=delta*p.loss();}
        }else if(a>=cb){
            int &z=cut[a-cb].weight;if(z+delta*cost>0&&z+delta*cost<=cost*wlim){z+=delta*cost;energy+=delta*cost;}
        }else{
            int k=a-np;if(zweight[k]+delta*dcost>0&&zweight[k]+delta*dcost<=dcost*wlim){
                zweight[k]+=delta*dcost;energy+=delta*dcost;
            }
        }
    }
    void run(string tag,int steps,int noise,int tabu,int boostP,int sec,string prior){
        if(prior!="-"){
            ifstream in(prior,ios::binary);in.read((char*)win.data(),win.size());ensure(in.good(),"prior");
            for(int i=0;i<(int)win.size();i++)assert(win[i]<rows[i].size());
        }
        reset();
        int low=raw(),round=0,reweight=0,minimum=1<<30,improved=0;
        int bias=(mode>>8)&15,mood=(mode>>12)&15;
        vector<int> raised;vector<int> dist(rows.size());
        vector<B> saved=win;
        auto fade=[&](){
            for(int a:raised){
                if(a<np){
                    Pair& p=cmp[a];
                    energy-=(p.weight-1)*p.loss();p.weight=1;
                }else if(a>=cb){
                    auto& c=cut[a-cb];if(!c.count)energy-=c.weight-cost;c.weight=cost;
                }else{
                    int k=a-np;if(hit[k]==4)energy-=zweight[k]-dcost;zweight[k]=dcost;
                }
            }
            raised.clear();reweight=it;
        };
        for(int r=0;r<(int)rows.size();r++)dist[r]=groups[rows[r].g].gap;
        auto log=[&](){
            cout<<"it="<<it<<" open="<<bad.size()<<" cmp="<<conflicts<<" diag="<<diagonal<<" cyc="<<cycs<<" raw="<<raw()<<" best="<<low<<" energy="<<energy<<" t="<<now()<<endl;
        };
        log();
        for(it=1;it<=steps&&now()<sec;it++){
            if(bad.empty()){
                assert(!raw()&&!energy);
                vector<int> lab;int sizes[9]={};int high=0;
                int nc=topology([&](const auto& cls){
                    int sz=(int)cls.size();high=max(high,sz);sizes[min(8,sz)]++;append(cls);
                },lab,150000);
                cout<<"round="<<round++<<" it="<<it<<" cycles="<<nc<<" max="<<high<<" sum="<<cut.size()<<" t="<<now()<<" sizes";printv(sizes);
                if(!nc){reset();ensure(!raw(),"validation");write(tag,lab);return;}
                low=raw();
                if(nc<minimum){minimum=nc;improved=round;saved=win;}
                if((mood&1)||it-reweight>=130000)fade();
                if((mood&2)&&round-improved>=8&&nc>minimum*2){
                    for(int i=0;i<(int)rows.size();i++)if(win[i]!=saved[i])change<true>(i,saved[i]);
                    improved=round;fade();
                }
            }
            if(it-reweight>=170000)fade();
            int a=bad[sel((int)bad.size())];suggest(a);
            int bestt=-1,n=0;long long bd=1ll<<61;
            long long base=energy;int orig=raw();
            for(int t:moves){
                int r=row(t),old=win[r];change<false>(r,opt(t));
                long long d=energy-base;
                if(it-age[r]<tabu&&raw()>=low)d+=(tabu-(it-age[r]))*(mode&1?3:1);
                if(bias){
                    int work=(int(opt(t)!=0)-int(old!=0));
                    if(bias<=3)d=1024*d+work*(bias==1?1:dist[r]+1)+int(old==saved[r])-int(opt(t)==saved[r]);
                    else d=256*d+(bias-3)*work*(dist[r]+9);
                }
                if(d<bd){bd=d;bestt=t;n=1;}
                else if(d==bd&&sel(++n)==0)bestt=t;
                change<false>(r,old);
                assert(energy==base&&orig==raw());
            }
            if(bd>=0&&sel(100)<boostP){boost(a,1);raised.push_back(a);}
            if(sel(1000)<noise&&(bd>=0||mode&2))bestt=moves[sel((int)moves.size())];
            if(!(mode&4)||bd<0||sel(100)<50){
                change<true>(row(bestt),opt(bestt));age[row(bestt)]=it;
            }
            low=min(low,raw());
            if(it%200000==0)log();
        }
        log();
        ofstream f(tag+".t",ios::binary);f.write((char*)win.data(),win.size());f.close();
        int v=raw();long long e=energy;reset();ensure(raw()==v&&energy==e,"loss mismatch");
    }
};
int main(int ac,char**av){
    if(ac<13)return 2;
    Graph g;g.load("a"+string(av[1])+".bin");
    Hinge s(g,av[2],atoi(av[3]),atoi(av[4]),atoi(av[6]));s.mode=atoi(av[12]);
    int w=(s.mode>>4)&15; s.cost=w?w:3;
    s.run(av[5],atoi(av[7]),atoi(av[8]),atoi(av[9]),atoi(av[10]),atoi(av[11]),ac>13?av[13]:"-");
}
