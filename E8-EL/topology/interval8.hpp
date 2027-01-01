// Verification input for (1,c^5). No code from the search is needed.
#pragma once
#ifdef NDEBUG
#error "Run the checks with assertions enabled."
#endif
#include <algorithm>
#include <array>
#include <bitset>
#include <cassert>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <limits>
#include <numeric>
#include <set>
#include <stdexcept>
#include <string>
#include <tuple>
#include <unordered_map>
#include <utility>
#include <vector>
namespace E8 {
using namespace std;
using Byte = uint8_t;
using Bits = bitset<120>;
using List = vector<int>;
using Pair = pair<int, int>;
const auto epoch = chrono::steady_clock::now();
inline double elapsed() {
    return chrono::duration<double>(chrono::steady_clock::now() - epoch).count();
}
struct Input {
    ifstream f;
    explicit Input(const string &path) : f(path) {
        if (!f)
            throw runtime_error("cannot open " + path);
    }
    int number(int limit) {
        int i = -1;
        if (!(f >> i) || i < 0 || i >= limit)
            throw runtime_error("missing or invalid index");
        return i;
    }
    bool more() {
        f >> ws;
        return f.peek() != EOF;
    }
    void close() {
        assert(!more() && !f.bad());
        f.close();
    }
};
constexpr int n = 8192, top = n - 1, vertices = 102014, atoms = 120;
struct Edge {
    int from, to, label;
};
// Here rank is absolute. The local section starts at rank one.
struct Interval {
    vector<List> out, up, down;
    vector<Edge> edge;
    List rank, owner, seed;
    vector<List> image;
    vector<vector<int16_t>> preimage;
    vector<Bits> contains;
    vector<List> others;
    int arc(int x, int y) const {
        for (int t : up.at(x))
            if (edge[t].to == y)
                return t;
        throw runtime_error("not a local cover");
    }
    Interval(const string &path, const string &frameFile) {
        Input in(path);
        assert(in.number(vertices + 1) == vertices);
        out.resize(vertices);
        rank.assign(vertices, -1);
        vector<Bits> lower(vertices);
        rank[0] = 0;
        int edges = 0;
        for (int x = 0; x < vertices; x++) {
            assert(rank[x] >= 0);
            int k = in.number(121);
            edges += k;
            for (int j = 0; j < k; j++) {
                int y = in.number(vertices);
                assert(y > x && (rank[y] == -1 || rank[y] == rank[x] + 1));
                rank[y] = rank[x] + 1;
                if (x == 0)
                    lower[y].set(in.number(atoms));
                else
                    lower[y] |= lower[x];
                out[x].push_back(y);
            }
            assert(set<int>(out[x].begin(), out[x].end()).size() == size_t(k));
        }
        assert(edges == 983040 && out[0].size() == atoms);
        unordered_map<Bits, int> ids;
        for (int x = 0; x < vertices; x++)
            assert(ids.emplace(lower[x], x).second);
        assert(in.number(n + 1) == n);
        int m = in.number(60000);
        assert(m == 59904);
        for (int x = 0; x < n; x++)
            seed.push_back(in.number(vertices));
        up.resize(n);
        down.resize(n);
        for (int i = 0; i < m; i++) {
            int x = in.number(n), y = in.number(n), l = in.number(10000);
            assert(x < y && rank[seed[x]] + 1 == rank[seed[y]] && l > 0);
            edge.push_back({x, y, l});
            up[x].push_back(i);
            down[y].push_back(i);
        }
        in.close();
        for (auto &row : up) {
            // Decreasing label, increasing file index in a tie.
            stable_sort(row.begin(), row.end(),
                        [&](int a, int b) { return edge[a].label > edge[b].label; });
        }
        checkImage(seed);
        assert(seed.back() == vertices - 1 && lower[seed[0]].count() == 1 &&
               lower[seed[0]].test(114));
        Input f(frameFile);
        owner.assign(vertices, atoms);
        contains.resize(vertices);
        others.resize(vertices);
        Bits used;
        for (int s = 0; s < atoms; s++) {
            int a = f.number(atoms);
            assert(!used.test(a));
            used.set(a);
            Bits seen;
            List perm;
            for (int i = 0; i < atoms; i++) {
                int j = f.number(atoms);
                assert(!seen.test(j));
                seen.set(j);
                perm.push_back(j);
            }
            assert(perm[114] == a);
            image.emplace_back(n);
            preimage.emplace_back(vertices, -1);
            for (int x = 0; x < n; x++) {
                Bits v;
                for (int j = 0; j < atoms; j++)
                    if (lower[seed[x]].test(j))
                        v.set(perm[j]);
                auto entry = ids.find(v);
                assert(entry != ids.end());
                int y = entry->second;
                assert(rank[y] == rank[seed[x]] && v.test(a) && preimage[s][y] == -1);
                image[s][x] = y;
                preimage[s][y] = int16_t(x);
                if (owner[y] == atoms)
                    owner[y] = s;
                else
                    others[y].push_back(s);
                contains[y].set(s);
            }
            checkImage(image[s]);
        }
        f.close();
        for (int x = 1; x < vertices; x++) {
            assert(owner[x] < atoms && contains[x].count() == lower[x].count());
            if (rank[x] == 2)
                assert(others[x].size() == 1 || others[x].size() == 2);
            for (int y : out[x])
                assert(owner[y] <= owner[x]);
        }
        cout << "PASS all 120 filtered sections and " << 120 * m << " cover images in "
             << elapsed() << "s" << endl;
    }
    void checkImage(const List &v) const {
        assert(v.size() == n && rank[v.front()] == 1 && rank[v.back()] == 8);
        for (int x = 0; x < n; x++) {
            List targets;
            for (int i : up[x])
                targets.push_back(v[edge[i].to]);
            auto actual = out[v[x]];
            sort(targets.begin(), targets.end());
            sort(actual.begin(), actual.end());
            assert(targets == actual);
        }
    }
};
struct Flag {
    int base, edge, tail;
};
struct Basis {
    const Interval &G;
    List start;
    vector<Flag> cell;
    // Count suffixes before enumerating them. All cell IDs are global
    // within the section and refer to an individual weakly falling flag.
    explicit Basis(const Interval &G) : G(G), start(n + 1) {
        List size(n);
        size[top] = 1;
        for (int x = top - 1; x >= 0; x--) {
            for (int i : G.up[x]) {
                int y = G.edge[i].to;
                int d = (y == top);
                for (int j : G.up[y])
                    if (G.edge[j].label <= G.edge[i].label)
                        d += parts.at(j);
                parts[i] = d;
                size[x] += d;
            }
        }
        for (int x = 0; x < n; x++)
            start[x + 1] = start[x] + size[x];
        cell.resize(start.back());
        cell.back() = {top, -1, -1};
        for (int x = top - 1; x >= 0; x--) {
            int t = start[x];
            for (int i : G.up[x]) {
                auto e = G.edge[i];
                for (int h = start[e.to]; h < start[e.to + 1]; h++) {
                    if (e.to == top || e.label >= G.edge[cell[h].edge].label)
                        cell[t++] = {x, i, h};
                }
            }
            assert(t == start[x + 1]);
        }
        assert(cell.size() == 164072 && start[1] == 15625 && start[64] == 64000);
        for (int s = 0; s < atoms; s++)
            for (int x = 0; x < n; x++) {
                int y = G.image[s][x];
                if (G.owner[y] == s)
                    dims[G.rank[y]] += size[x];
            }
        const array<int, 9> expect{0, 1875000, 2295000, 1369440, 416628, 62640, 4320, 120, 1};
        assert(dims == expect);
        cout << "PASS dimensions";
        for (int k = 1; k <= 8; k++)
            cout << " " << dims[k];
        cout << endl;
    }
    int count() const { return int(cell.size()); }
    int degree(int j) const { return G.rank[G.seed[cell.at(j).base]]; }
    int vertex(int s, int j) const { return G.image.at(s)[cell.at(j).base]; }
    bool own(int s, int j) const { return G.owner[vertex(s, j)] == s; }
    array<int, 9> dims{};

  private:
    unordered_map<int, int> parts;
};
inline vector<List> support(const Basis &B, const string &path, int k, int wanted) {
    Input f(path);
    vector<List> r(atoms);
    int total = 0;
    while (f.more()) {
        int s = f.number(atoms), j = f.number(B.count());
        assert(B.own(s, j) && B.degree(j) == k);
        r[s].push_back(j);
        total++;
    }
    f.close();
    for (auto &v : r) {
        sort(v.begin(), v.end());
        assert(adjacent_find(v.begin(), v.end()) == v.end());
    }
    assert(total == wanted);
    return r;
}
} // namespace E8
