// Direct simplicial cochain check on every full flag. Neither the matrices
// of minors.cpp nor a list of orbit representatives are used here.
// Usage: steenrod GRAPH HINT_DIRECTORY
#include "interval8.hpp"
using namespace E8;
constexpr int facets = 3674160;
// One full flag is a word of seven edges in a section. Omit positions
// in {1,...,6}, or, for the global calculation, include position 0.
struct First {
    array<int, 6> one;
    array<int, 5> adjacent;
    int both(int i, int j, int k) const {
        assert(0 <= j && j < k && k < 6);
        return k == j + 1 ? adjacent[j] : one[j] - (i - one[k]);
    }
};
struct Order {
    const Interval &G;
    List first, cnt, local;
    vector<First> face;
    explicit Order(const Interval &G)
        : G(G), first(n), cnt(n), local(G.edge.size()), face(facets) {
        cnt[top] = 1;
        // Traverse in reverse order of the basis enumeration.
        for (int x = top - 1; x >= 0; x--)
            for (auto it = G.up[x].rbegin(); it != G.up[x].rend(); it++) {
                local[*it] = cnt[x];
                cnt[x] += cnt[G.edge[*it].to];
                if (!x)
                    first[G.edge[*it].to] = local[*it];
            }
        assert(cnt[0] == facets);
        // For a path of length 2 or 3, the least possible contribution
        // to the DFS index is attained at its first refinement.
        vector<unordered_map<int, int>> best(n);
        auto put = [&](int x, int y, int a) {
            auto [i, inserted] = best[x].emplace(y, a);
            if (!inserted)
                i->second = min(i->second, a);
        };
        for (int x = 0; x < top; x++)
            for (int a : G.up[x])
                for (int b : G.up[G.edge[a].to]) {
                    int y = G.edge[b].to, u = local[a] + local[b];
                    put(x, y, u);
                    for (int c : G.up[y])
                        put(x, G.edge[c].to, u + local[c]);
                }
        array<int, 8> v{}, s{};
        int seen = 0;
        auto dfs = [&](auto &go, int h) -> void {
            if (h < 7) {
                int x = v[h];
                for (auto it = G.up[x].rbegin(); it != G.up[x].rend(); it++) {
                    v[h + 1] = G.edge[*it].to;
                    s[h + 1] = s[h] + local[*it];
                    go(go, h + 1);
                }
                return;
            }
            int i = s[7];
            assert(seen++ == i);
            for (int l = 2; l <= 3; l++)
                for (int a = 0; a + l <= 7; a++) {
                    int j = i - (s[a + l] - s[a]) + best[v[a]].at(v[a + l]);
                    assert(j >= 0 && j <= i);
                    if (l == 2)
                        face[i].one[a] = j;
                    else
                        face[i].adjacent[a] = j;
                }
        };
        dfs(dfs, 0);
        assert(seen == facets);
    }
};
struct Formula {
    unsigned pairBit[7][7]{};
    vector<Byte> table;
    // table[z] packs the seven coboundary defects below one flag
    // in bits 0..6, and the value of f cup_2 f in bit 7.
    Formula() : table(1u << 21) {
        unsigned count = 0;
        for (int i = 0; i <= 6; i++)
            for (int j = i + 1; j <= 6; j++) {
                unsigned h = 1u << count++;
                pairBit[i][j] = pairBit[j][i] = h;
                for (unsigned v = 0; v < h; v++)
                    table[h + v] = Byte(table[v] ^ (1 << i) ^ (1 << j));
            }
        assert(count == 21);
        // The two faces are [0,a] U [b,c] and [a,b] U [c,6].
        // Each omits exactly two positions when a-b+c=3.
        auto missing = [&](unsigned v) {
            List u;
            for (int j = 0; j <= 6; j++)
                if (!(v & (1 << j)))
                    u.push_back(j);
            assert(u.size() == 2);
            return pairBit[u[0]][u[1]];
        };
        int terms = 0;
        for (int a = 0; a < 7; a++)
            for (int b = a + 1; b < 7; b++)
                for (int c = b + 1; c < 7; c++)
                    if (a - b + c == 3) {
                        unsigned p = 0, q = 0;
                        for (int i = 0; i <= 6; i++) {
                            if (i <= a || (i >= b && i <= c))
                                p |= 1 << i;
                            if (i >= c || (i >= a && i <= b))
                                q |= 1 << i;
                        }
                        unsigned mask = missing(p) | missing(q);
                        terms++;
                        for (unsigned v = 0; v < table.size(); v++)
                            if ((v & mask) == mask)
                                table[v] ^= 128;
                    }
        assert(terms == 9);
    }
};
struct CheckSq {
    const Basis &B;
    const Interval &G;
    Order O;
    Formula form;
    List offset, count, cost;
    vector<Byte> upper, mid;
    long long tested = 0, raw = 0, added = 0;
    CheckSq(const Basis &B, const string &dir)
        : B(B), G(B.G), O(G), offset(vertices), count(vertices), cost(G.edge.size()) {
        // Number suffixes by their true first vertex, in the actual graph.
        array<int, 9> sizes{};
        count.back() = 1;
        for (int x = vertices - 1; x > 0; x--) {
            for (int y : G.out[x])
                count[x] += count[y];
            int d = G.rank[x];
            offset[x] = sizes[d];
            sizes[d] += count[x];
        }
        assert(sizes[3] == 37091520 && sizes[2] == 178459200);
        upper.resize(sizes[3]);
        mid.resize(sizes[2]);
        auto a = support(B, dir + "fourth.mod2", 3, 231005);
        auto b = support(B, dir + "fifth.mod2", 2, 505122);
        for (int t = 0; t < atoms; t++) {
            frame(t);
            auto locate = [&](int j) {
                int k = offset[B.vertex(t, j)];
                while (B.cell[j].edge >= 0) {
                    k += cost[B.cell[j].edge];
                    j = B.cell[j].tail;
                }
                return k;
            };
            for (int j : a[t]) {
                Byte &x = upper.at(locate(j));
                assert(!x);
                x = 1;
            }
            for (int j : b[t]) {
                Byte &x = mid.at(locate(j));
                assert(!x);
                x = 128;
            }
        }
        cout << "PASS supports on actual flags at " << elapsed() << "s" << endl;
    }
    void frame(int t) {
        for (int i = 0; i < int(G.edge.size()); i++) {
            int x = G.image[t][G.edge[i].from], y = G.image[t][G.edge[i].to];
            int a = 0;
            for (int u : G.out[x]) {
                if (u == y)
                    break;
                a += count[u];
            }
            cost[i] = a;
        }
    }
    // List full flags whose rank-two vertex is the local vertex y.
    // Pass the section index and both actual suffix indices to the callback.
    template <class F> void visit(int t, int y, F f) const {
        int cur = O.first[y];
        auto suffix = [&](auto &go, int x, int j, int k) -> void {
            if (x == top) {
                f(cur++, j, k);
                return;
            }
            for (auto it = G.up[x].rbegin(); it != G.up[x].rend(); it++) {
                int a = *it;
                go(go, G.edge[a].to, j + cost[a], k + cost[a]);
            }
        };
        for (auto it = G.up[y].rbegin(); it != G.up[y].rend(); it++) {
            int a = *it, z = G.edge[a].to;
            suffix(suffix, z, offset[G.image[t][y]] + cost[a], offset[G.image[t][z]]);
        }
        assert(cur == O.first[y] + O.cnt[y]);
    }
    void extend() {
        // Missing rank 1. The bit for omission of both 1 and 2 is given.
        // Each other bit is assigned at the first refinement of that face.
        vector<Byte> chosen(facets);
        int used = 0, corrections = 0;
        for (int t = 0; t < atoms; t++) {
            frame(t);
            for (int e : G.up[0]) {
                int y = G.edge[e].to;
                if (G.owner[G.image[t][y]] != t)
                    continue;
                visit(t, y, [&](int i, int j, int k) {
                    unsigned u = upper[k], fresh = 0;
                    for (int h = 1; h < 6; h++) {
                        int z = O.face[i].one[h];
                        assert(z >= O.first[y]);
                        if (z == i) {
                            if (!fresh)
                                fresh = 1u << h;
                        } else
                            u |= chosen[z] & (1u << h);
                    }
                    if (form.table[u] & 1u) {
                        assert(fresh);
                        chosen[i] = Byte(fresh);
                        u |= fresh;
                        corrections++;
                    } else
                        chosen[i] = 0;
                    assert(!(form.table[u] & 1u) && !(mid[j] & 127));
                    mid[j] |= Byte(u | 64);
                    used++;
                });
            }
        }
        assert(used == int(mid.size()) && corrections == 8871914);
        for (Byte v : mid)
            assert(v & 64);
        vector<Byte>().swap(upper);
        cout << "PASS " << used << " faces missing the first rank in " << elapsed() << "s"
             << endl;
    }
    void section(int t) {
        frame(t);
        // The remaining entries of the 4-cochain and of a 5-cochain
        // are stored only at the first refinement of their defining face.
        vector<unsigned> a(facets);
        vector<Byte> b(facets);
        int next = 0;
        for (auto it = G.up[0].rbegin(); it != G.up[0].rend(); it++) {
            int y = G.edge[*it].to;
            visit(t, y, [&](int i, int index, int) {
                assert(i == next++);
                tested++;
                auto &ref = O.face[i];
                unsigned z = mid[index] & 63u;
                // Bit h in 0..5 denotes omission of positions 0 and h+1.
                for (int j = 0; j < 6; j++)
                    for (int k = j + 1; k < 6; k++) {
                        int r = ref.both(i, j, k);
                        assert(r >= 0 && r <= i);
                        z |= a[r] & form.pairBit[j + 1][k + 1];
                    }
                unsigned d = form.table[z] & 127u;
                assert(!(d & 1u));
                if (d) {
                    // Toggle pairs of omitted positions to solve the odd rows.
                    int p = 1;
                    while (!(d & (1u << p)))
                        p++;
                    for (int q = p + 1; q <= 6; q++)
                        if (d & (1u << q)) {
                            assert(ref.both(i, p - 1, q - 1) == i);
                            a[i] |= form.pairBit[p][q];
                        }
                    z |= a[i];
                }
                assert(!(form.table[z] & 127u));
                // On every top simplex require Sq^2(f) = delta(g), where g
                // is prescribed on faces missing position zero and extended
                // at previously unset faces elsewhere.
                unsigned sq = form.table[z] >> 7;
                raw += sq;
                unsigned r = sq ^ (mid[index] >> 7), fresh = 0;
                for (int j = 0; j < 6; j++) {
                    int p = ref.one[j];
                    if (p == i) {
                        if (!fresh)
                            fresh = 1u << j;
                    } else
                        r ^= (b[p] >> j) & 1u;
                }
                if (r) {
                    assert(fresh);
                    b[i] = Byte(fresh);
                    added++;
                }
                unsigned verify = mid[index] >> 7;
                for (int j = 0; j < 6; j++)
                    verify ^= (b[ref.one[j]] >> j) & 1u;
                assert(verify == sq);
            });
        }
        assert(next == facets);
    }
    void run() {
        extend();
        for (int t = 0; t < atoms; t++) {
            section(t);
            if (t % 20 == 19)
                cout << "sections " << t + 1 << " flags " << tested << " square " << raw << " t "
                     << elapsed() << endl;
        }
        assert(tested == 440899200 && raw == 11973444);
        cout << "PASS all delta f = 0 and f cup_2 f = delta g, added " << added
             << " entries of g above atoms. " << elapsed() << "s" << endl;
    }
};
int main(int argc, char **argv) {
    if (argc != 3)
        return 2;
    string folder = string(argv[2]) + "/";
    Interval G(argv[1], folder + "frames120.txt");
    Basis B(G);
    CheckSq test(B, folder);
    test.run();
}
