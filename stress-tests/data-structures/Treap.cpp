#include "../utilities/template.h"
mt19937 rng(123456);
#include "../../content/data-structures/Treap.h"

void destroy(Node* t) {
	if (t) { destroy(t->l); destroy(t->r); delete t; }
}
void check(Node* t, const vector<ll>& a) {
	assert(cnt(t) == sz(a));
	assert((t ? t->sum : 0) == accumulate(all(a), 0LL));
	vector<ll> actual;
	each(t, [&](ll x) { actual.push_back(x); });
	assert(actual == a);
}
int main() {
	rng.seed(123456);
	mt19937 gen(789);
	rep(test,0,300) {
		Node* t = 0;
		vector<ll> a;
		rep(it,0,1000) {
			int n = sz(a), op = gen() % 7;
			int l = n ? gen() % n : 0, r = n ? gen() % n : -1;
			if (n && l > r) swap(l, r);
			ll v = int(gen() % 2001) - 1000;
			if (op == 0 || !n) {
				int pos = gen() % (n+1);
				t = ins(t, new Node(v), pos);
				a.insert(a.begin()+pos, v);
			} else if (op == 1) {
				onRange(t, l, r, [&](Node* m) { m->apply(v); });
				rep(i,l,r+1) a[i] += v;
			} else if (op == 2) {
				onRange(t, l, r, [](Node* m) { m->apply(0, true); });
				reverse(a.begin()+l, a.begin()+r+1);
			} else if (op == 3) {
				ll sum = 0;
				onRange(t, l, r, [&](Node* m) { sum = m->sum; });
				assert(sum == accumulate(a.begin()+l, a.begin()+r+1, 0LL));
			} else if (op == 4) {
				int k = gen() % (n+1);
				auto [x, y] = split(t, k);
				assert(cnt(x) == k && cnt(y) == n-k);
				assert((x ? x->sum : 0) == accumulate(a.begin(), a.begin()+k, 0LL));
				t = merge(x, y);
			} else if (op == 5) {
				onRange(t, 0, n-1, [&](Node* m) { m->apply(v, true); });
				for (ll& x : a) x += v;
				reverse(all(a));
			} else {
				onRange(t, l, l-1, [](Node*) { assert(false); });
			}
			// Leave tags pending across operations; periodically check traversal.
			assert(cnt(t) == sz(a));
			assert(t->sum == accumulate(all(a), 0LL));
			if (it % 17 == 0) check(t, a);
		}
		check(t, a); destroy(t);
	}
	Node* empty = 0;
	onRange(empty, 0, -1, [](Node*) { assert(false); });
	cout << "Tests passed!" << endl;
}
