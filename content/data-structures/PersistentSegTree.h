/**
 * Author: KACTL
 * License: CC0
 * Description: Persistent point assignment and range sum [l, r].
 * update returns a new root; old roots remain valid. Initially use root.
 * Requires nonempty input, addition and identity T{}.
 * Time: Build O(N), update/query O(\log N). Each update adds O(\log N) nodes.
 * Status: stress-tested
 */
#pragma once

template<class T> struct PersistentSegTree {
	struct Node { T val; int l, r; };
	vector<Node> tree;
	int n, root;
	PersistentSegTree(const vector<T>& a) : n(sz(a)) {
		assert(n > 0); root = build(a, 0, n-1);
	}
	int node(T val, int l = -1, int r = -1) {
		tree.push_back({val, l, r}); return sz(tree) - 1;
	}
	int join(int l, int r) { return node(tree[l].val + tree[r].val, l, r); }
	int build(const vector<T>& a, int l, int r) {
		if (l == r) return node(a[l]);
		int m = (l + r) / 2;
		return join(build(a, l, m), build(a, m+1, r));
	}
	int update(int v, int pos, T val) { return update(v, pos, val, 0, n-1); }
	int update(int v, int pos, T val, int l, int r) {
		if (l == r) return node(val);
		int m = (l + r) / 2, left = tree[v].l, right = tree[v].r;
		if (pos <= m) left = update(left, pos, val, l, m);
		else right = update(right, pos, val, m+1, r);
		return join(left, right);
	}
	T query(int v, int l, int r) const { return query(v, l, r, 0, n-1); }
	T query(int v, int ql, int qr, int l, int r) const {
		if (qr < l || r < ql) return T{};
		if (ql <= l && r <= qr) return tree[v].val;
		int m = (l + r) / 2;
		return query(tree[v].l, ql, qr, l, m) +
			query(tree[v].r, ql, qr, m+1, r);
	}
};
