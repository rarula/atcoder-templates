#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// from https://github.com/rarula/atcoder-templates
// edge_idx は追加するすべての辺で一意な非負整数とする (無向辺では内部で同じ edge_idx を持つ2本の辺として登録される)
struct CycleDetection {
private:
    struct Edge {
        int from, to;
        int idx;
        Edge(int from, int to, int idx) : from(from), to(to), idx(idx) {}
    };
    int n;
    vector<vector<Edge>> g;

public:
    // n 頂点 0 辺のグラフを作る
    // O(n)
    CycleDetection(int n) : n(n), g(n) {}

    // 頂点 u と v を双方向に結ぶ、辺番号が edge_idx の無向辺を追加する
    // 償却 O(1)
    void add_edge(int u, int v, int edge_idx) {
        assert(0 <= u && u < n);
        assert(0 <= v && v < n);
        assert(0 <= edge_idx);
        g[u].emplace_back(u, v, edge_idx);
        g[v].emplace_back(v, u, edge_idx);
    }

    // 頂点 from から to へ、辺番号が edge_idx の有向辺を追加する
    // 償却 O(1)
    void add_directed_edge(int from, int to, int edge_idx) {
        assert(0 <= from && from < n);
        assert(0 <= to && to < n);
        assert(0 <= edge_idx);
        g[from].emplace_back(from, to, edge_idx);
    }

    // 辺素なサイクルを1つ見つけて巡回順で返す。見つからなかったとき空列を返す。
    // 自己ループや多重辺、非連結なグラフに対応する
    // O(n + m)
    vector<Edge> find_cycle() const {
        vector<bool> seen(n, false), finished(n, false);
        vector<Edge> history, cycle;
        auto dfs = [&](auto self, int v, int last_edge_idx) -> bool {
            seen[v] = true;
            for (auto e : g[v]) {
                if (last_edge_idx == e.idx) continue;
                if (finished[e.to]) continue;
                history.push_back(e);
                if (seen[e.to] && !finished[e.to]) return true;
                bool found = self(self, e.to, e.idx);
                if (found) return true;
                history.pop_back();
            }
            finished[v] = true;
            return false;
        };
        for (int i = 0; i < n; i++) {
            if (!seen[i] && !finished[i]) {
                bool found = dfs(dfs, i, -1);
                if (found) {
                    int s = history.back().to;
                    int v = s;
                    do {
                        cycle.push_back(history.back());
                        v = history.back().from;
                        history.pop_back();
                    } while (v != s);
                    reverse(cycle.begin(), cycle.end());
                    break;
                }
            }
        }
        return cycle;
    }
};
