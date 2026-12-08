/**
 * Author: OpenAI
 * Date: 2026-12-08
 * License: CC0
 * Source: https://arxiv.org/abs/1506.04862
 * Description: Palindromic tree for lowercase letters.
 *  add(c) returns the longest palindromic suffix's node.
 * Usage: Eertree et;
 *  int a = et.add('a'); et.add('b'); int aba = et.add('a');
 *  int distinct = sz(et.t)-2; // 3: "a", "b", "aba"
 *  int longest = et.t[aba].len; // 3 (longest suffix)
 *  propagate(et); // once, after all add calls
 *  int countA = et.t[a].occ; // "a" occurs twice
 *  int countABA = et.t[aba].occ; // "aba" occurs once
 * Time: $O(26N)$ time and space.
 * Status: stress-tested
 */
#pragma once

struct Eertree {
	struct Node { int len, link, occ = 0, nxt[26]{}; };
	vector<Node> t{{-1, 0}, {0, 0}};
	string s;
	int last = 1;
	int get(int v, int i) {
		while (i-t[v].len-1 < 0 ||
		       s[i-t[v].len-1] != s[i]) v = t[v].link;
		return v;
	}
	int add(char c) {
		s += c;
		int i = sz(s)-1, x = c-'a', p = get(last,i);
		if (!t[p].nxt[x]) {
			t[p].nxt[x] = sz(t);
			t.push_back({t[p].len+2, p == 0 ? 1 :
				t[get(t[p].link,i)].nxt[x]});
		}
		last = t[p].nxt[x]; t[last].occ++; return last;
	}
};
// Propagate occurrences once after all additions.
void propagate(Eertree& et) {
	for (int v = sz(et.t); --v > 1;)
		et.t[et.t[v].link].occ += et.t[v].occ;
}
