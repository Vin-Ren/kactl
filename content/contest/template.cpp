#include <bits/stdc++.h>
using namespace std;

#define rep(i, a, b) for(int i = a; i < (b); ++i)
#define all(x) begin(x), end(x)
#define sz(x) (int)(x).size()
#define pb push_back
#define fs first
#define sc second
typedef long long ll;
typedef long double ld;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
typedef vector<int> vi;

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

void DBG() { cerr << "]\n"; }
template<class T, class... U>
void DBG(const T& t, const U&... u) { cerr << t; if (sizeof...(u)) cerr << ", "; DBG(u...); }
#define dbg(...) (cerr << "L" << __LINE__ << " [" << #__VA_ARGS__ << "]: [", DBG(__VA_ARGS__))

int main() {
	auto start = chrono::steady_clock::now();
	cin.tie(0)->sync_with_stdio(0);
	cin.exceptions(cin.failbit);

	// Solution goes here.

	cerr << "Time: " << chrono::duration<double, milli>(
		chrono::steady_clock::now() - start).count() << " ms\n";
}
