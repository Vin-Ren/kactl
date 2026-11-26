/**
 * Author: Adapted from KACTL
 * Source: folklore
 * Description: Implicit treap with range add, reverse and sum [l, r].
 * Customize apply, push and recalc per problem. split(t, k) takes the first k
 * elements; ins inserts before pos. Indices are 0-based.
 * Usage:
 * Node* t = 0; for (ll x : a) t = merge(t, new Node(x));
 * onRange(t, l, r, [\&](Node* m) { m->apply(v); }); // add v
 * onRange(t, l, r, [](Node* m) { m->apply(0, true); }); // reverse
 * Time: O(\log N) per split, merge or range operation.
 * Status: stress-tested
 */
#pragma once

struct Node {
	ll val, sum, add = 0;
	bool rev = false;
	void apply(ll a, bool rv = false) {
		val += a; sum += a * c; add += a;
		if (rv) swap(l, r), rev ^= 1;
	}
	void push() {
		if (add || rev) {
			for (Node* ch : {l, r}) if (ch) ch->apply(add, rev);
			add = 0; rev = false;
		}
	}
	void recalc() {
		c = 1; sum = val;
		for (Node* ch : {l, r}) if (ch) c += ch->c, sum += ch->sum;
	}

	Node *l = 0, *r = 0;
	uint32_t y = rng();
	int c = 1;
	Node(ll v) : val(v), sum(v) {}
};

int cnt(Node* n) { return n ? n->c : 0; }
pair<Node*, Node*> split(Node* n, int k) {
	if (!n) return {};
	n->push();
	if (cnt(n->l) >= k) {
		auto [L, R] = split(n->l, k);
		n->l = R; n->recalc();
		return {L, n};
	} else {
		auto [L, R] = split(n->r, k - cnt(n->l) - 1);
		n->r = L; n->recalc();
		return {n, R};
	}
}
Node* merge(Node* l, Node* r) {
	if (!l || !r) return l ? l : r;
	if (l->y > r->y) {
		l->push(); l->r = merge(l->r, r); l->recalc(); return l;
	} else {
		r->push(); r->l = merge(l, r->l); r->recalc(); return r;
	}
}
template<class F> void each(Node* n, F f) {
	if (n) { n->push(); each(n->l, f); f(n->val); each(n->r, f); }
}
Node* ins(Node* t, Node* n, int pos) {
	auto [l, r] = split(t, pos);
	return merge(merge(l, n), r);
}
template<class F> void onRange(Node*& t, int l, int r, F f) {
	if (l > r) return;
	auto [a, b] = split(t, l);
	auto [m, c] = split(b, r - l + 1);
	if (m) f(m);
	t = merge(merge(a, m), c);
}
