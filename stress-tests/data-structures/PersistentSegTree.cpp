#include "../utilities/template.h"
#include "../../content/data-structures/PersistentSegTree.h"

int main() {
	mt19937 rng(432871);
	for (int n = 1; n <= 60; ++n) {
		vector<ll> initial(n);
		for (ll& value : initial) value = ll(rng()) - (1LL << 31);
		PersistentSegTree<ll> st(initial);
		vector<int> roots{st.root};
		vector<vector<ll>> versions{initial};
		assert(sz(st.tree) == 2 * n - 1);
		for (int it = 0; it < 1000; ++it) {
			int version = rng() % sz(roots);
			int pos = rng() % n;
			ll value = (ll(rng()) << 20) - (1LL << 51);
			auto next = versions[version];
			next[pos] = value;
			int before = sz(st.tree);
			int root = st.update(roots[version], pos, value);
			assert(sz(st.tree) - before <= 2 + __lg(n));
			roots.push_back(root);
			versions.push_back(next);
			if (it % 10 == 0) {
				roots.push_back(roots[version]);
				versions.push_back(versions[version]);
			}
			for (int trial = 0; trial < 5; ++trial) {
				int v = rng() % sz(roots);
				int l = rng() % n, r = rng() % n;
				if (l > r) swap(l, r);
				ll expected = accumulate(versions[v].begin() + l,
					versions[v].begin() + r + 1, 0LL);
				assert(st.query(roots[v], l, r) == expected);
			}
			assert(st.query(st.root, 0, n-1) ==
				accumulate(all(initial), 0LL));
		}
	}
	// Noncommutative addition checks that query preserves element order.
	PersistentSegTree<string> words(vector<string>{"a", "b", "c"});
	int root = words.update(words.root, 1, "XY");
	assert(words.query(words.root, 0, 2) == "abc");
	assert(words.query(root, 0, 2) == "aXYc");
	assert(words.query(root, 1, 2) == "XYc");
	assert(words.query(root, 1, 1) == "XY");
	assert(words.query(root, 2, 1).empty());
	PersistentSegTree<int> single(vector<int>{4});
	assert(single.query(single.update(single.root, 0, -3), 0, 0) == -3);
	assert(single.query(single.root, 0, 0) == 4);
	cout << "Tests passed!" << endl;
}
