#include "../utilities/template.h"

#include "../../content/graph/Dinic.h"
#include "../../content/graph/EdmondsKarp.h"

// Bump allocator, to speed the test up and get rid of malloc performance noise
static char buf[1 << 23];
static size_t bufi = sizeof buf;
void* operator new(size_t s) {
	assert(s < bufi);
	return (void*)&buf[bufi -= s];
}
void operator delete(void*) noexcept {}
void operator delete(void*, size_t) noexcept {}

int main() {
	rep(it,0,500000) {
		bufi = sizeof buf;
		int n = 2 + rand() % 10;
		int s = rand() % n;
		int t = rand() % (n - 1);
		if (t >= s) t++;
		Dinic plain(n, false);
		Dinic dinic(n);
		vector<unordered_map<int, int>> ek(n);

		int m = rand() % 40;
		rep(eit,0,m) {
			int a = rand() % n;
			int b = rand() % n;
			int c = rand() % 4;
			int d = rand() % 4 == 0 ? rand() % 3 + 1 : 0;
			plain.addEdge(a, b, c, d);
			dinic.addEdge(a, b, c, d);
			ek[a][b] += c;
			ek[b][a] += d;
		}
		auto origEk = ek;

		ll flow = dinic.calc(s, t);
		assert(flow == plain.calc(s, t));
		assert(flow == edmondsKarp(ek, s, t));

		vector<ll> flows(n);
		rep(i,0,n) for (int id : dinic.gr[i]) {
			auto &e = dinic.e[id];
			assert(e.flow <= e.cap);
			assert(e.flow == -dinic.e[id ^ 1].flow);
			flows[i] += e.flow;
		}
		assert(flow == flows[s]);
		assert(flow == -flows[t]);
		rep(i,0,n) if (i != s && i != t) assert(flows[i] == 0);

		// Conservation of flow for EdmondsKarp
		vector<ll> ekFlows(n);
		rep(i,0,n) for(auto &e: origEk[i]) {
			int nc = ek[i][e.first];
			assert(nc >= 0);
			int flow = e.second - nc;
			if (flow > 0) {
				ekFlows[i] += flow;
				ekFlows[e.first] -= flow;
			}
		}
		assert(flows == ekFlows);

		ll acrossCut = 0;
		assert(dinic.leftOfMinCut(s));
		assert(!dinic.leftOfMinCut(t));
		rep(i,0,n) for (int id : dinic.gr[i]) {
			auto &e = dinic.e[id];
			if (dinic.leftOfMinCut(i) && !dinic.leftOfMinCut(e.v)) {
				assert(e.cap == e.flow);
				acrossCut += e.cap;
			}
		}
		assert(acrossCut == flow);

	}

	for (bool scaling : {false, true}) {
		Dinic flow(3, scaling);
		ll large = 1LL << 50;
		flow.addEdge(0, 1, large);
		flow.addEdge(1, 2, large);
		assert(flow.calc(0, 2) == large);
		assert(flow.calc(0, 2) == 0);
		flow.addEdge(0, 2, 7);
		assert(flow.calc(0, 2) == 7);
		assert(flow.leftOfMinCut(0) && !flow.leftOfMinCut(2));
	}

	cout << "Tests passed!" << endl;
}
