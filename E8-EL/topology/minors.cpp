// Check integer ranks and nonvanishing of the indicated mod-two class.
// Usage: minors GRAPH HINT_DIRECTORY
#include "integral.hpp"
using namespace E8;
constexpr int stride = 64000;
struct Pending {
    Column history, remaining;
};
struct Across {
    const Matrices &M;
    const Interval &G;
    map<int, Pending> live;
    vector<array<int, 3>> hints[atoms];
    int used = 0, issued = 0, maxLive = 0, largest = 0;
    Across(const Matrices &M, string path) : M(M), G(M.G) {
        Input in(path);
        while (in.more()) {
            int s = in.number(atoms), r = in.number(15625);
            int u = in.number(atoms), j = in.number(stride);
            assert(u < s && j >= 15625);
            hints[s].push_back({r, u, j});
        }
        in.close();
    }
    void adjust(Column &v, const Column &w, int q) {
        // Sorted merge with exact cancellations.
        Column z;
        z.reserve(v.size() + w.size());
        auto i = v.cbegin(), j = w.cbegin();
        while (i != v.end() || j != w.end()) {
            int key = (i == v.end()   ? j->first
                       : j == w.end() ? i->first
                                      : min(i->first, j->first));
            long long a = 0;
            if (i != v.end() && i->first == key) {
                a += i->second;
                ++i;
            }
            if (j != w.end() && j->first == key) {
                a += (long long)q * j->second;
                ++j;
            }
            if (a) {
                int b = checked(a);
                z.push_back({key, b});
                largest = max(largest, abs(b));
            }
        }
        v = std::move(z);
    }
    static int at(const Column &x, int i) {
        auto it = lower_bound(x.begin(), x.end(), Pair{i, numeric_limits<int>::min()});
        return it != x.end() && it->first == i ? it->second : 0;
    }
    void step(int s, const Ledger &D, const List &extra) {
        unordered_map<int, Column> cache;
        const auto &B = M.B;
        auto extend = [&](Pending &v, Column &sol) {
            sort(sol.begin(), sol.end());
            for (auto [j, a] : sol) {
                assert(B.own(s, j) && B.degree(j) == 2);
                v.history.push_back({s * stride + j, a});
            }
        };
        // All previous pivot rows have already been cleared. Only the
        // projections to not-yet-processed sections still have to be kept.
        for (auto &[name, z] : live) {
            Sparse y;
            Column next;
            for (auto [code, a] : z.history) {
                int u = code / stride, j = code % stride, x = B.vertex(u, j);
                if (G.contains[x].test(s)) {
                    auto it = cache.find(code);
                    if (it == cache.end())
                        it = cache.emplace(code, M.across(u, j, s)).first;
                    accumulateColumn(y, it->second, a);
                }
                if (G.others[x].back() > s)
                    next.push_back({code, a});
            }
            auto [corr, left] = D.clear(Column(y.begin(), y.end()));
            z.history = std::move(next);
            extend(z, corr);
            z.remaining = std::move(left);
        }
        set<int> seen;
        for (auto [r, u, j] : hints[s]) {
            int name = u * stride + j;
            assert(seen.insert(r).second && D.pos[r] >= D.num);
            auto &p = live.at(name);
            int v = at(p.remaining, r);
            assert(abs(v) == 1);
            for (auto &[id, z] : live)
                if (id != name) {
                    int q = -v * at(z.remaining, r);
                    if (q) {
                        adjust(z.remaining, p.remaining, q);
                        adjust(z.history, p.history, q);
                        assert(!at(z.remaining, r));
                    }
                }
            used++;
            live.erase(name);
        }
        // This stronger condition makes the full minor a product of the
        // displayed units, with no discarded equations along the way.
        for (const auto &[id, z] : live)
            assert(z.remaining.empty());
        for (int j : extra) {
            auto [corr, left] = D.clear(M.diagonal[j]);
            assert(left.empty());
            int code = s * stride + j;
            auto [it, fresh] = live.try_emplace(code);
            assert(fresh);
            corr.push_back({j, 1});
            extend(it->second, corr);
            issued++;
        }
        maxLive = max(maxLive, int(live.size()));
    }
};
int main(int argc, char **argv) {
    if (argc != 3)
        return 2;
    string dir = string(argv[2]) + "/";
    Interval G(argv[1], dir + "frames120.txt");
    Basis B(G);
    Matrices M(B);
    auto alpha = support(B, dir + "fourth.mod2", 3, 231005);
    Input f(dir + "pivots.txt");
    auto pairFromFile = [&]() {
        int r = f.number(B.count()), j = f.number(B.count());
        assert(B.degree(r) + 1 == B.degree(j));
        return Pair{r, j};
    };
    int reusable = f.number(B.count() + 1);
    vector<Pair> common;
    for (int i = 0; i < reusable; i++)
        common.push_back(pairFromFile());
    Across test(M, dir + "cross.txt");
    array<int, 9> lb{};
    int outside = 0;
    for (int s = 0; s < atoms; s++) {
        vector<Pair> piv[9];
        List mark(B.count()); // positive if chosen as row, negative for column
        auto put = [&](Pair p) {
            auto [r, j] = p;
            int k = B.degree(j);
            assert(B.own(s, r) && B.own(s, j) && !mark[r] && !mark[j]);
            mark[r] = k;
            mark[j] = -k;
            piv[k].push_back(p);
        };
        for (Pair p : common)
            if (B.own(s, p.second))
                put(p);
        assert(f.number(atoms) == s);
        int next = f.number(B.count() + 1), carry = f.number(B.count() + 1);
        for (int t = 0; t < next; t++)
            put(pairFromFile());
        List extra;
        for (int j = 0; j < carry; j++) {
            int a = f.number(stride);
            assert(B.degree(a) == 2 && B.own(s, a) && mark[a] == 0);
            mark[a] = -2;
            extra.push_back(a);
        }
        // The fourth cocycle is disjoint from the row set of the D4 minor.
        for (int j : alpha[s]) {
            assert(mark[j] != 4);
            outside += !mark[j];
        }
        for (int k = 2; k <= 8; k++) {
            Ledger D(M.diagonal, piv[k], k == 2);
            if (k == 2)
                test.step(s, D, extra);
            lb[k] += D.num;
        }
        if (s % 20 == 19)
            cout << "sections " << s + 1 << " extra pivots " << test.used << " t " << elapsed()
                 << endl;
    }
    f.close();
    assert(test.issued == 2049 && test.used == test.issued && test.live.empty() && outside == 1);
    lb[2] += test.used;
    cout << "PASS extra pivots " << test.used << " max pending " << test.maxLive
         << " max merge coefficient " << test.largest << endl;
    cout << "PASS fourth support misses all D4 pivot rows and uses one unpaired coordinate"
         << endl;
    cout << "unit minors D2 through D8";
    for (int k = 2; k <= 8; k++)
        cout << " " << lb[k];
    cout << endl;
    array<int, 9> gap{};
    for (int k = 1; k <= 8; k++) {
        gap[k] = B.dims[k] - lb[k] - (k == 8 ? 0 : lb[k + 1]);
        assert(gap[k] == (k == 1 ? 591250 : k == 3 ? 1 : 0));
    }
    for (int k = 2; k <= 8; k++)
        assert(!gap[k] || !gap[k - 1]);
    cout << "PASS all ranks over every field. Integral reduced homology is free, "
         << "rank 1 in degree 4, rank 591250 in degree 6. " << elapsed() << "s" << endl;
}
