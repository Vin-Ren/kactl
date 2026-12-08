#include "../utilities/template.h"
#include "../../content/data-structures/XorBasis.h"

void test(const vector<ll>& a) {
	XorBasis e;
	set<ll> span{0};
	for (ll x : a) {
		auto next = span;
		for (ll v : span) next.insert(v^x);
		assert(e.add(x) == (next.size() != span.size()));
		span = next;
		assert(is_sorted(all(e.basis)));
		rep(i,0,sz(e.basis)) {
			assert(e.basis[i] > 0);
			int p = 63-__builtin_clzll((unsigned long long)e.basis[i]);
			rep(j,0,sz(e.basis))
				assert(((e.basis[j]>>p)&1) == (i == j));
		}
		// Enumerating masks over the basis must yield sorted XORs.
		vector<ll> values{0};
		for (ll b : e.basis) {
			int n = sz(values);
			rep(i,0,n) values.push_back(values[i]^b);
		}
		assert(values == vector<ll>(all(span)));
	}
	XorBasis reverse;
	for (auto it = a.rbegin(); it != a.rend(); ++it)
		reverse.add(*it);
	assert(e.basis == reverse.basis);
}

int main() {
	test({});
	rep(mask,0,1<<16) {
		vector<ll> a;
		rep(i,0,4) a.push_back((mask>>(4*i))&15);
		test(a);
	}
	mt19937_64 rng(123);
	rep(it,0,2000) {
		vector<ll> a;
		rep(i,0,10) a.push_back(ll(rng()&((1ULL<<63)-1)));
		test(a);
	}
	test({0, LLONG_MAX, 1LL<<62, 1LL<<61, LLONG_MAX, 1});
	XorBasis full;
	for (int i = 62; i >= 0; --i)
		assert(full.add(LLONG_MAX>>(62-i)));
	assert(sz(full.basis) == 63);
	rep(i,0,63) assert(full.basis[i] == (1LL<<i));
	assert(!full.add(0) && !full.add(LLONG_MAX));
	cout << "Tests passed!" << endl;
}
