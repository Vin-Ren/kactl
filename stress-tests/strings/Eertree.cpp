#include "../utilities/template.h"
#include "../../content/strings/Eertree.h"

vi occurrences(Eertree e) {
	propagate(e);
	vi res;
	for (auto& v : e.t) res.push_back(v.occ);
	return res;
}

void test(const string& s) {
	Eertree e;
	vector<string> pal(2);
	map<string, int> id, counts;
	assert(e.last == 1 && sz(e.t) == 2);
	rep(i,0,sz(s)) {
		int old = sz(e.t), last = e.add(s[i]);
		string longest;
		rep(j,0,i+1) {
			string p = s.substr(j, i-j+1), r = p;
			reverse(all(r));
			if (p != r) continue;
			counts[p]++;
			if (sz(p) > sz(longest)) longest = p;
		}
		bool fresh = !id.count(longest);
		assert(sz(e.t) == old + fresh);
		if (fresh) {
			assert(last == old);
			id[longest] = last;
			pal.push_back(longest);
		}
		assert(e.s == s.substr(0, i+1));
		assert(last == e.last && id.at(longest) == last);
		assert(sz(e.t) == sz(counts)+2);
		vi occ = occurrences(e);
		rep(v,2,sz(e.t)) {
			assert(e.t[v].len == sz(pal[v]));
			assert(occ[v] == counts.at(pal[v]));
			int link = 1;
			rep(j,1,sz(pal[v])) {
				string p = pal[v].substr(j), r = p;
				reverse(all(r));
				if (p == r) { link = id.at(p); break; }
			}
			assert(e.t[v].link == link && link < v);
		}
		rep(v,0,sz(e.t)) rep(c,0,26) {
			int to = e.t[v].nxt[c];
			if (!to) continue;
			string ch(1, char('a'+c));
			assert(to > v && to < sz(e.t));
			assert(pal[to] == (v ? ch+pal[v]+ch : ch));
		}
	}
}

int main() {
	// Exhaust every binary string through length 11, every prefix.
	rep(n,0,12) rep(mask,0,1<<n) {
		string s(n, 'a');
		rep(i,0,n) s[i] += (mask>>i)&1;
		test(s);
	}
	mt19937 rng(123);
	rep(it,0,2000) {
		int n = int(rng()%60), alpha = 1+int(rng()%26);
		string s(n, 'a');
		for (char& c : s) c += char(rng()%alpha);
		test(s);
	}
	// Long suffix-link chains, odd/even palindromes, and many nodes.
	for (string pat : {"a", "ab", "abacaba", "abcdefghijklmnopqrstuvwxyz"}) {
		Eertree e;
		const int n = 200000;
		rep(i,0,n) e.add(pat[i%sz(pat)]);
		assert(sz(e.t) <= n+2);
		vi occ = occurrences(e);
		if (pat == "a" || pat == "ab") {
			assert(sz(e.t) == n+2);
			rep(v,2,sz(e.t)) {
				int k = n-e.t[v].len+1;
				assert(occ[v] == (pat == "a" ? k : (k+1)/2));
			}
		}
		e.add('z'); // Force a long suffix-link walk.
	}
	cout << "Tests passed!" << endl;
}
