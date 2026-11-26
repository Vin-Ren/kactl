#include "../utilities/template.h"
#include "../utilities/random.h"

#include "../../content/data-structures/LazySegmentTree.h"

int main() {
	int N = 10;
	vi v(N);
	iota(all(v), 0);
	shuffle_vec(v);
	Node* tr = new Node(v,0,N-1);
	rep(i,0,N) rep(j,0,N) if (i <= j) {
		int ma = -inf;
		rep(k,i,j+1) ma = max(ma, v[k]);
		assert(ma == tr->query(i,j));
	}
	rep(it,0,1000000) {
		int i = rand() % N, j = rand() % N;
		if (i > j) swap(i, j);
		int x = (rand() % 10) - 5;

		int r = rand() % 100;
		if (r < 30) {
			int res = tr->query(i, j);
			int ma = -inf;
			rep(k,i,j+1) ma = max(ma, v[k]);
			assert(ma == res);
		}
		else if (r < 70) {
			tr->add(i, j, x);
			rep(k,i,j+1) v[k] += x;
		}
		else {
			tr->set(i, j, x);
			rep(k,i,j+1) v[k] = x;
		}
	}
	assert(tr->query(1, 0) == -inf);
	tr->set(1, 0, 42); tr->add(1, 0, 42);
	assert(tr->query(0, N-1) == *max_element(all(v)));
	vi one{7};
	Node* single = new Node(one, 0, 0);
	single->set(0, 0, -4); single->add(0, 0, 9);
	assert(single->query(0, 0) == 5);
	Node* implicit = new Node(0, N-1);
	implicit->set(0, N-1, 0);
	implicit->add(N-1, N-1, 8);
	assert(implicit->query(0, N-2) == 0);
	assert(implicit->query(N-1, N-1) == 8);
	cout<<"Tests passed!"<<endl;
}
