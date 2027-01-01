#pragma once
#include "interval8.hpp"
#include <map>
namespace E8 {
using Column = vector<Pair>;
using Table = vector<Column>;
// All integer operations in elimination are additions of single products.
// Bound both stored inputs before multiplying in signed 64-bit arithmetic.
inline int checked(long long a) {
    if (a < -1000000000LL || a > 1000000000LL)
        throw runtime_error("coefficient limit");
    return int(a);
}
using Sparse = map<int, int>;
inline void add(Sparse &v, int i, long long delta) {
    int a = checked(v[i] + delta);
    if (a)
        v[i] = a;
    else
        v.erase(i);
}
inline void accumulateColumn(Sparse &v, const Column &w, int q) {
    for (auto [r, a] : w)
        add(v, r, (long long)a * q);
}
struct Matrices {
    const Basis &B;
    const Interval &G;
    Table diagonal;
    vector<Table> L;
    // L[e] is the operation of prepending e to a flag above its upper endpoint.
    const Column &entry(int e, int j) const {
        int y = G.edge[e].to;
        assert(B.cell[j].base == y);
        return L[e].at(j - B.start[y]);
    }
    Column apply(int e, const Column &w) const {
        Sparse v;
        for (auto [r, a] : w)
            accumulateColumn(v, entry(e, r), a);
        return Column(v.begin(), v.end());
    }
    explicit Matrices(const Basis &B) : B(B), G(B.G), diagonal(B.count()), L(G.edge.size()) {
        int terms = 0;
        for (int x = top - 1; x >= 0; x--) {
            // For each two-step endpoint, tabulate the possible midpoints.
            map<int, vector<Pair>> paths;
            for (int i : G.up[x])
                for (int j : G.up[G.edge[i].to])
                    paths[G.edge[j].to].push_back({i, j});
            int next = B.start[x];
            for (int i : G.up[x]) {
                int y = G.edge[i].to;
                for (int t = B.start[y]; t < B.start[y + 1]; t++) {
                    int j = B.cell[t].edge;
                    Column v;
                    if (j < 0 || G.edge[i].label >= G.edge[j].label) {
                        assert(B.cell[next].edge == i && B.cell[next].tail == t);
                        v = {{next++, 1}};
                    } else {
                        int z = G.edge[j].to;
                        Sparse a;
                        for (auto [h, k] : paths.at(z))
                            if (h != i) {
                                assert(G.edge[h].label > G.edge[i].label);
                                for (auto [s, b] : entry(k, B.cell[t].tail))
                                    accumulateColumn(a, entry(h, s), -b);
                            }
                        v.assign(a.begin(), a.end());
                    }
                    for (auto [r, a] : v) {
                        assert(B.cell[r].base == x && (a == 1 || a == -1));
                        terms++;
                        diagonal[t].push_back({r, a});
                    }
                    L[i].push_back(std::move(v));
                }
            }
            assert(next == B.start[x + 1]);
            // Directly test the missing-rank relation on every basis suffix.
            for (auto &[z, p] : paths) {
                assert(p.size() == 2 || p.size() == 3);
                for (int r = B.start[z]; r < B.start[z + 1]; r++) {
                    Sparse a;
                    for (auto [h, k] : p)
                        for (auto [s, b] : entry(k, r))
                            accumulateColumn(a, entry(h, s), b);
                    assert(a.empty());
                }
            }
        }
        assert(terms == 1445760);
        cout << "PASS straightening and all two-step identities, " << terms << " entries in "
             << elapsed() << "s" << endl;
    }
    // Only D2 needs off-diagonal columns. The source is a falling flag
    // in section s. Its actual vertices determine the flag in section t.
    Column across(int s, int j, int t) const {
        assert(B.degree(j) == 2 && B.own(s, j) && s < t);
        List path{0};
        for (int u = j; u >= 0; u = B.cell[u].tail) {
            int y = G.preimage[t][B.vertex(s, u)];
            assert(y >= 0);
            path.push_back(y);
        }
        assert(path.size() == 8 && path.back() == top);
        Column v{{B.start[top], 1}};
        for (int h = 6; h >= 0; h--)
            v = apply(G.arc(path[h], path[h + 1]), v);
        return v;
    }
};
// Unit minors. A ledger is the column echelon form restricted to specified
// rows, together with the column operations needed to lift coordinates.
struct Ledger {
    const Table &original;
    List pos, cols, rows, sign;
    Table vectors, operations;
    int num;
    Ledger(const Table &A, const vector<Pair> &hints, bool keepComplement)
        : original(A), pos(A.size(), -1), num(int(hints.size())) {
        for (auto [x, y] : hints) {
            assert(pos[x] < 0);
            pos[x] = int(rows.size());
            rows.push_back(x);
            cols.push_back(y);
        }
        if (keepComplement)
            for (int x = 0; x < 15625; x++)
                if (pos[x] < 0) {
                    pos[x] = int(rows.size());
                    rows.push_back(x);
                }
        assert(!keepComplement || rows.size() == 15625);
        for (int k = 0; k < num; k++) {
            Sparse a;
            for (auto [i, u] : original[cols[k]])
                if (pos[i] >= 0)
                    add(a, pos[i], u);
            Column ops;
            while (!a.empty() && a.begin()->first < k) {
                auto [r, z] = *a.begin();
                int h = -z * sign[r];
                accumulateColumn(a, vectors[r], h);
                assert(!a.count(r));
                if (keepComplement)
                    ops.push_back({r, h});
            }
            assert(!a.empty() && a.begin()->first == k && abs(a.begin()->second) == 1);
            sign.push_back(a.begin()->second);
            operations.push_back(std::move(ops));
            vectors.emplace_back(a.begin(), a.end());
        }
    }
    // Add a combination of the given D2 pivot columns so that no pivot
    // row remains. Verify equality with the original uneliminated columns.
    pair<Column, Column> clear(const Column &in) const {
        assert(rows.size() == 15625);
        List a(rows.size()), c(num);
        for (auto [i, v] : in)
            a[pos[i]] = checked((long long)a[pos[i]] + v);
        for (int i = 0; i < num; i++)
            if (a[i]) {
                c[i] = -a[i] * sign[i];
                for (auto [r, z] : vectors[i])
                    a[r] = checked(a[r] + (long long)z * c[i]);
                assert(!a[i]);
            }
        Column sol, rem;
        for (int i = num; i < int(rows.size()); i++)
            if (a[i])
                rem.push_back({rows[i], a[i]});
        for (int i = num - 1; i >= 0; i--)
            if (c[i]) {
                for (auto [r, z] : operations[i])
                    c[r] = checked(c[r] + (long long)z * c[i]);
                sol.push_back({cols[i], c[i]});
            }
        List y(rows.size());
        for (auto [i, v] : in)
            y[i] = checked((long long)y[i] + v);
        for (auto [j, h] : sol)
            for (auto [i, v] : original[j])
                y[i] = checked(y[i] + (long long)h * v);
        for (auto [i, v] : rem)
            y[i] = checked((long long)y[i] - v);
        for (int v : y)
            assert(v == 0);
        return {sol, rem};
    }
};
} // namespace E8
