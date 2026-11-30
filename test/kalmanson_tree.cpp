/** \file
 * \brief Experiment: kalmansonTree (non-crossing nodes) against the brute-force
 * bottleneck Kalmanson cyclic orders.
 *
 * Usage: kalmanson_tree [nmax] [planted] [nmin]. Random matrices (values 1..4) or
 * planted ones (d(x,y) the largest weight of the circular splits separating x and
 * y), keeping the instances having some, but not all, Kalmanson cyclic orders:
 * number of exact trees, of trees with N-nodes, and ratio of the number of orders
 * of the tree to the number of Kalmanson orders.
 */
#include <pctree/PSTree.h>
#include <algorithm>
#include <iostream>
#include <numeric>
#include <random>
using namespace pc_tree::ps;
using Order = std::vector<int>;
int main(int argc, char** argv) {
	std::mt19937 rng(5);
	for (int n = argc > 3 ? atoi(argv[3]) : 5; n <= (argc > 1 ? atoi(argv[1]) : 9); ++n) {
		std::vector<Order> all; Order o(n); std::iota(o.begin(), o.end(), 0);
		do { if (o[1] < o[n - 1]) all.push_back(o); } while (std::next_permutation(o.begin() + 1, o.end()));
		int inst = 0, exact = 0, withN = 0; long extra = 0, kTot = 0;
		for (int t = 0; t < 3000000 && inst < (n < 9 ? 200 : 50); ++t) {
			Matrix D(n, std::vector<Dist>(n, 0));
			if (argc > 2) { std::vector<std::pair<int, Dist>> S; for (int i = 0; i < n; ++i) S.push_back({1 << i, 1});
				for (int s = 0; s < n / 2 + 1; ++s) { int a = std::uniform_int_distribution<int>(0, n - 1)(rng), len = std::uniform_int_distribution<int>(2, n - 2)(rng), m = 0; for (int k = 0; k < len; ++k) m |= 1 << ((a + k) % n); S.push_back({m, std::uniform_int_distribution<int>(2, 5)(rng)}); }
				Order perm(n); std::iota(perm.begin(), perm.end(), 0); std::shuffle(perm.begin(), perm.end(), rng);
				for (int x = 0; x < n; ++x) for (int y = x + 1; y < n; ++y) { Dist w = 0; for (auto [m, v] : S) if (((m >> x) & 1) != ((m >> y) & 1)) w = std::max(w, v); D[perm[x]][perm[y]] = D[perm[y]][perm[x]] = w; } }
			else for (int i = 0; i < n; ++i) for (int j = i + 1; j < n; ++j) D[i][j] = D[j][i] = std::uniform_int_distribution<int>(1, 4)(rng);
			long k = 0; for (auto& c : all) k += bottleneckKalmanson(D, c);
			if (k == 0 || k == (long)all.size()) continue;
			++inst; PSNode T = kalmansonTree(D); withN += T.count(PSNode::Kind::N) > 0;
			long f = 0; for (auto& c : all) f += admitsCyclic(T, c);
			exact += f == k; extra += f - k; kTot += k;
		}
		std::cout << "n=" << n << (argc > 2 ? " planted: " : " random: ") << inst << " instances, exact " << exact << ", with N-nodes " << withN << ", tree orders / Kalmanson orders " << (double)(extra + kTot) / kTot << std::endl;
	}
}
