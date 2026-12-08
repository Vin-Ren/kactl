/**
 * Author: OpenAI
 * Date: 2026-12-08
 * License: CC0
 * Source: User-provided code
 * Description: Sorted RREF XOR basis.
 *  add(x) returns whether the rank increases. To list distinct
 *  XORs in sorted order, use k = 0, 1, ... as binary masks
 *  selecting basis entries. E.g. k=5 (101 in binary) gives
 *  basis[0] XOR basis[2]; k=0 gives 0.
 * Time: $O(B)$ per add, where $B \le 63$ is the rank.
 * Status: stress-tested
 */
#pragma once

struct XorBasis {
	vector<ll> basis;
	bool add(ll x) {
		for (ll b : basis) x = min(x, x^b);
		if (!x) return false;
		for (ll& b : basis) b = min(b, b^x);
		basis.insert(lower_bound(all(basis), x), x);
		return true;
	}
};
