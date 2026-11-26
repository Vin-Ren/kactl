/**
 * Author: Richard Alison, adapted for KACTL
 * License: WTFPL
 * Source: cp-cheatsheet-keraktelor
 * Description: Capacity-scaling Dinic; disable scaling for unit capacities.
 * addEdge accepts reverse capacity. Signed flows are in e[id].flow, id in gr[u].
 * calc returns additional flow for the same terminals; leftOfMinCut gives
 * the source side afterward.
 * Time: $O(VE\log U)$ with scaling, $U=\max(1,\max \text{capacity})$.
 * Without scaling: $O(V^2E)$ general, $O((V+E)\sqrt E)$ unit capacities,
 * $O((V+E)\sqrt V)$ bipartite matching.
 * Status: Stress-tested
 */
#pragma once

struct Dinic {
	struct Edge {
		int v;
		ll cap, flow;
	};
	vector<vector<int>> gr;
	vector<Edge> e;
	vi idx, lv, q;
	bool scaling;
	Dinic(int n, bool scaling = true)
		: gr(n), idx(n), lv(n), q(n), scaling(scaling) {}

	void addEdge(int from, int to, ll cap, ll rcap = 0) {
		gr[from].push_back(sz(e));
		e.push_back({to, cap, 0});
		gr[to].push_back(sz(e));
		e.push_back({from, rcap, 0});
	}
	bool bfs(int s, int t, ll lim) {
		fill(all(lv), -1);
		lv[s] = 0;
		q[0] = s;
		for (int head = 0, tail = 1; head < tail && lv[t] < 0; ++head) {
			int u = q[head];
			for (int id : gr[u]) {
				Edge& edge = e[id];
				if (lv[edge.v] < 0 && edge.cap - edge.flow >= lim) {
					lv[edge.v] = lv[u] + 1;
					q[tail++] = edge.v;
				}
			}
		}
		return lv[t] >= 0;
	}
	ll dfs(int u, int t, ll left) {
		if (!left || u == t) return left;
		for (int& i = idx[u]; i < sz(gr[u]); ++i) {
			int id = gr[u][i];
			Edge& edge = e[id];
			if (lv[edge.v] != lv[u] + 1) continue;
			ll add = dfs(edge.v, t, min(left, edge.cap - edge.flow));
			if (add) {
				edge.flow += add;
				e[id ^ 1].flow -= add;
				return add;
			}
		}
		return 0;
	}
	ll calc(int s, int t) {
		assert(s != t);
		ll res = 0, lim = 1;
		if (scaling) {
			ll largest = 0;
			for (auto& edge : e) largest = max(largest, edge.cap - edge.flow);
			while (lim <= largest / 2) lim <<= 1;
		}
		for (; lim; lim >>= 1) {
			while (bfs(s, t, lim)) {
				fill(all(idx), 0);
				while (ll add = dfs(s, t, LLONG_MAX)) res += add;
			}
		}
		return res;
	}
	bool leftOfMinCut(int v) { return lv[v] >= 0; }
};
