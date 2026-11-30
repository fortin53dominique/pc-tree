/** \file
 * \brief Scaling of the PSTree on random integer Robinson dissimilarities
 * with missing entries outside row p: time to insert the rows, infer the
 * orientations (templates A and B) and normalize (N1-N6), and the size of the
 * result (sectors, S-nodes, P-nodes, C-nodes).
 *
 * Usage: pstree_bench [instances per size, default 5] [maximal increment, default 2]
 * (a small increment gives many ties of d(p,.), hence undecided side relations)
 */
#include <pctree/PSTree.h>

#include <chrono>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <random>

using namespace pc_tree::ps;

//! Random Robinson dissimilarity compatible with 0 < 1 < ... < n-1 (as random_robinson in robinson/src).
Matrix randomRobinson(int n, int maxinc, std::mt19937& rng) {
	Matrix D(n, std::vector<Dist>(n, 0));
	for (int k = 1; k < n; ++k) {
		for (int i = 0; i + k < n; ++i) {
			int j = i + k;
			Dist base = k > 1 ? std::max(D[i][j - 1], D[i + 1][j]) : 0;
			std::uniform_int_distribution<int> inc(k > 1 ? 0 : 1, maxinc);
			D[i][j] = D[j][i] = base + inc(rng);
		}
	}
	return D;
}

int main(int argc, char* argv[]) {
	int reps = argc > 1 ? std::atoi(argv[1]) : 5;
	int maxinc = argc > 2 ? std::atoi(argv[2]) : 2;
	std::mt19937 rng(34);
	std::cout << "    n  missing |   ms/inst  sectors  S-nodes  P-nodes  C-nodes\n";
	for (int n : {20, 50, 100, 200}) {
		for (double rate : {0.0, 0.3, 0.5, 0.7, 0.9}) {
			double ms = 0, secs = 0, S = 0, P = 0, C = 0;
			for (int r = 0; r < reps; ++r) {
				Matrix D = randomRobinson(n, maxinc, rng);
				int p = std::uniform_int_distribution<int>(0, n - 1)(rng);
				std::bernoulli_distribution miss(rate);
				for (int i = 0; i < n; ++i) {
					for (int j = i + 1; j < n; ++j) {
						if (i != p && j != p && miss(rng)) {
							D[i][j] = D[j][i] = MISSING;
						}
					}
				}
				auto t0 = std::chrono::steady_clock::now();
				PSTree T(D, p);
				T.insertAllRows();
				T.inferLocal();
				PSNode v = T.normalize();
				auto t1 = std::chrono::steady_clock::now();
				ms += std::chrono::duration<double, std::milli>(t1 - t0).count();
				secs += T.sectors().size();
				S += v.count(PSNode::Kind::S);
				P += v.count(PSNode::Kind::P);
				C += v.count(PSNode::Kind::C);
			}
			std::cout << std::setw(5) << n << std::setw(8) << int(rate * 100) << "% |" << std::fixed
					  << std::setprecision(1) << std::setw(10) << ms / reps << std::setw(9)
					  << secs / reps << std::setw(9) << S / reps << std::setw(9) << P / reps
					  << std::setw(9) << C / reps << "\n";
		}
	}
	return 0;
}
