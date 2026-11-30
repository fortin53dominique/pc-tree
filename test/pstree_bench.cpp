/** \file
 * \brief Scaling of the PSTree on random integer Robinson dissimilarities
 * with missing entries outside row p: time to insert the rows, infer the
 * orientations (templates A and B) and normalize (N1-N6), and the size of the
 * result (sectors, S-nodes, P-nodes, C-nodes).
 *
 * Generators (ported from robinson/experiments/pqtree/pqtrees.jl): random
 * (increments 1..2 between neighbours), plateau (an entry exceeds the larger
 * of its inner neighbours by 0 with probability 0.6, so many ties of d(p,.))
 * and ultrametric (hierarchy of nested intervals: one P-node per cluster).
 * Every instance is compatible with 0 < 1 < ... < n-1: this natural order
 * must be admitted by the tree (PSTree::admits).
 *
 * Usage: pstree_bench [instances per size, default 5] [random|plateau|ultrametric|all, default all]
 *                     [complete|incomplete, default complete: rows used by inferLocal and,
 *                      for incomplete, the rows known on each S-node by normalize]
 *                     [none|complete|corner|end, default none: pivot of the recursive PSTrees]
 *                     [rowp: entries of row p removed too, restrict then insert (restrictInsert)
 *                      around p; rowbest: likewise around the most complete row]
 *                     [exclusion: N5-N7 also accept the sets certified by forcedConsecutive]
 */
#include <pctree/PSTree.h>

#include <chrono>
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <random>
#include <algorithm>
#include <functional>
#include <numeric>
#include <string>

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

//! Plateaus: each entry exceeds the larger of its two inner neighbours by 0 with probability p0.
Matrix randomPlateau(int n, std::mt19937& rng, double p0 = 0.6, int maxinc = 2) {
	Matrix D(n, std::vector<Dist>(n, 0));
	std::bernoulli_distribution flat(p0);
	std::uniform_int_distribution<int> inc(1, maxinc);
	for (int k = 1; k < n; ++k) {
		for (int i = 0; i + k < n; ++i) {
			int j = i + k;
			Dist base = k > 1 ? std::max(D[i][j - 1], D[i + 1][j]) : 1;
			D[i][j] = D[j][i] = base + (flat(rng) ? 0 : inc(rng));
		}
	}
	return D;
}

//! Ultrametric of a random hierarchy of nested intervals (height = distance).
Matrix randomUltrametric(int n, std::mt19937& rng, int maxchildren = 4) {
	Matrix D(n, std::vector<Dist>(n, 0));
	std::function<void(int, int, Dist)> split = [&](int lo, int hi, Dist h) {
		if (hi <= lo) {
			return;
		}
		int k = std::uniform_int_distribution<int>(2, std::min(maxchildren, hi - lo + 1))(rng);
		std::vector<int> cut(hi - lo);
		std::iota(cut.begin(), cut.end(), lo);
		std::shuffle(cut.begin(), cut.end(), rng);
		cut.resize(k - 1);
		std::sort(cut.begin(), cut.end());
		std::vector<int> first {lo}, last;
		for (int c : cut) {
			last.push_back(c);
			first.push_back(c + 1);
		}
		last.push_back(hi);
		for (int a = 0; a < k; ++a) {
			for (int b = 0; b < k; ++b) {
				if (a == b) {
					continue;
				}
				for (int x = first[a]; x <= last[a]; ++x) {
					for (int y = first[b]; y <= last[b]; ++y) {
						D[x][y] = h;
					}
				}
			}
		}
		for (int a = 0; a < k; ++a) {
			split(first[a], last[a], h - std::uniform_int_distribution<int>(1, 2)(rng));
		}
	};
	split(0, n - 1, 2 * n);
	return D;
}

int main(int argc, char* argv[]) {
	int reps = argc > 1 ? std::atoi(argv[1]) : 5;
	std::string which = argc > 2 ? argv[2] : "all";
	bool incomplete = argc > 3 && std::string(argv[3]) == "incomplete";
	std::string rec = argc > 4 ? argv[4] : "none";
	bool exclusion = argc > 5 && std::string(argv[5]) == "exclusion";
	bool rowbest = argc > 6 && std::string(argv[6]) == "rowbest";
	bool rowp = rowbest || (argc > 6 && std::string(argv[6]) == "rowp");
	std::mt19937 rng(34);
	std::cout << "generator      n  missing |   ms/inst  sectors  S-nodes  S-elems  P-nodes  C-nodes  log10(PC orders)  admitted\n";
	for (std::string kind : {"random", "plateau", "ultrametric"}) {
		if (which != "all" && which != kind) {
			continue;
		}
		for (int n : {20, 50, 100, 200}) {
			for (double rate : {0.0, 0.05, 0.1, 0.3, 0.5}) {
				double ms = 0, secs = 0, S = 0, SE = 0, P = 0, C = 0, lo = 0;
				int admitted = 0;
				for (int r = 0; r < reps; ++r) {
					Matrix D = kind == "random" ? randomRobinson(n, 2, rng)
							: kind == "plateau" ? randomPlateau(n, rng)
												: randomUltrametric(n, rng);
					int p = std::uniform_int_distribution<int>(0, n - 1)(rng);
					std::bernoulli_distribution miss(rate);
					for (int i = 0; i < n; ++i) {
						for (int j = i + 1; j < n; ++j) {
							if ((rowp || (i != p && j != p)) && miss(rng)) {
								D[i][j] = D[j][i] = MISSING;
							}
						}
					}
					auto t0 = std::chrono::steady_clock::now();
					PSTree T(D, p);
					T.insertAllRows();
					T.inferLocal(incomplete);
					PSNode v = rowbest ? restrictInsert(D)
							: rowp	   ? restrictInsert(D, p)
									   : T.normalize(true, incomplete, exclusion);
					if (rec != "none") {
						v = recurse(D, p, v,
								rec == "corner"	 ? RecursivePivot::Corner
										: rec == "end" ? RecursivePivot::End
													   : RecursivePivot::Complete,
								5, exclusion);
					}
					auto t1 = std::chrono::steady_clock::now();
					ms += std::chrono::duration<double, std::milli>(t1 - t0).count();
					secs += T.sectors().size();
					std::function<int(const PSNode&)> selems = [&](const PSNode& u) {
						int c = u.kind == PSNode::Kind::S ? static_cast<int>(u.elems.size()) : 0;
						for (const PSNode& ch : u.children) {
							c += selems(ch);
						}
						return c;
					};
					S += v.count(PSNode::Kind::S);
					SE += selems(v);
					P += v.count(PSNode::Kind::P);
					// freedom of the P- and C-nodes: log10 of their number of orders
					std::function<double(const PSNode&)> logOrders = [&](const PSNode& u) {
						double l = 0;
						if (u.kind == PSNode::Kind::P) {
							l = std::lgamma(u.children.size() + 1.0) / std::log(10.0);
						} else if (u.kind == PSNode::Kind::C) {
							l = std::log10(2.0);
						}
						for (const PSNode& ch : u.children) {
							l += logOrders(ch);
						}
						return l;
					};
					lo += logOrders(v);
					C += v.count(PSNode::Kind::C);
					std::vector<int> natural(n);
					std::iota(natural.begin(), natural.end(), 0);
					admitted += T.admits(v, natural);
				}
				std::cout << std::left << std::setw(12) << kind << std::right << std::setw(5) << n
						  << std::setw(8) << int(rate * 100) << "% |" << std::fixed
						  << std::setprecision(1) << std::setw(10) << ms / reps << std::setw(9)
						  << secs / reps << std::setw(9) << S / reps << std::setw(9) << SE / reps
						  << std::setw(9) << P / reps << std::setw(9) << C / reps << std::setw(18)
						  << lo / reps << std::setw(7)
						  << admitted << "/" << reps << "\n";
			}
		}
	}
	return 0;
}
