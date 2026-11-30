/** \file
 * \brief Tests of the PSTree (S-nodes): reference examples, agreement with the
 * Julia prototype (robinson/experiments/pstree.jl) on exported instances, and
 * soundness (every compatible order is an order of the normalized tree), and
 * PSTree::admits against the enumerated orders of the tree.
 */
#include <pctree/PSTree.h>

#include <algorithm>
#include <fstream>
#include <functional>
#include <numeric>
#include <random>
#include <set>

#include <bandit/bandit.h>

using namespace pc_tree::ps;
using namespace snowhouse;
using namespace bandit;

namespace {

std::string normalized(const Matrix& D, int p, bool templates = true) {
	PSTree T(D, p);
	T.insertAllRows();
	T.inferLocal();
	return T.normalize(templates).canonical();
}

Matrix withMissing(Matrix D, std::vector<std::pair<int, int>> missing) {
	for (auto [i, j] : missing) {
		D[i][j] = D[j][i] = MISSING;
	}
	return D;
}

//! Whether \p order is compatible with the known entries (both entries of each inequality known).
bool compatible(const std::vector<int>& o, const Matrix& D) {
	auto violates = [](Dist far, Dist a, Dist b) {
		return far != MISSING && ((a != MISSING && far < a) || (b != MISSING && far < b));
	};
	size_t n = o.size();
	for (size_t a = 0; a < n; ++a) {
		for (size_t b = a + 1; b < n; ++b) {
			for (size_t c = b + 1; c < n; ++c) {
				int x = o[a], y = o[b], z = o[c];
				if (violates(D[x][z], D[x][y], D[y][z]) || violates(D[z][x], D[z][y], D[y][x])) {
					return false;
				}
			}
		}
	}
	return true;
}

using Order = std::vector<int>;

//! All orders of a node, both directions (layers from row p for the S-nodes).
std::vector<Order> orders(const PSNode& v, const std::vector<int>& layer) {
	using K = PSNode::Kind;
	if (v.kind == K::Leaf) {
		return {{v.leaf}};
	}
	auto concat = [](const std::vector<Order>& A, const std::vector<Order>& B) {
		std::vector<Order> out;
		for (const Order& a : A) {
			for (const Order& b : B) {
				Order o = a;
				o.insert(o.end(), b.begin(), b.end());
				out.push_back(o);
			}
		}
		return out;
	};
	if (v.kind == K::P || v.kind == K::C) {
		std::vector<std::vector<Order>> ch;
		for (const PSNode& c : v.children) {
			ch.push_back(orders(c, layer));
		}
		std::vector<std::vector<size_t>> arrangements;
		std::vector<size_t> idx(ch.size());
		std::iota(idx.begin(), idx.end(), 0);
		if (v.kind == K::P) {
			do {
				arrangements.push_back(idx);
			} while (std::next_permutation(idx.begin(), idx.end()));
		} else {
			arrangements.push_back(idx);
			std::reverse(idx.begin(), idx.end());
			arrangements.push_back(idx);
		}
		std::vector<Order> out;
		for (const auto& arr : arrangements) {
			std::vector<Order> acc {{}};
			for (size_t i : arr) {
				acc = concat(acc, ch[i]);
			}
			out.insert(out.end(), acc.begin(), acc.end());
		}
		return out;
	}
	// S-node: orientation of each sector, merge each side by layer, ties free
	std::set<int> ids;
	for (const auto& e : v.elems) {
		ids.insert(e.sector);
	}
	std::vector<int> sec(ids.begin(), ids.end());
	auto sideOrders = [&](std::vector<int> side) {
		std::sort(side.begin(), side.end(), [&](int a, int b) { return layer[a] < layer[b]; });
		std::vector<Order> acc {{}};
		for (size_t i = 0; i < side.size();) {
			size_t j = i;
			while (j < side.size() && layer[side[j]] == layer[side[i]]) {
				++j;
			}
			Order g(side.begin() + i, side.begin() + j);
			std::sort(g.begin(), g.end());
			std::vector<Order> gs;
			do {
				gs.push_back(g);
			} while (std::next_permutation(g.begin(), g.end()));
			acc = concat(acc, gs);
			i = j;
		}
		return acc;
	};
	std::vector<Order> out;
	for (const Order& inner : orders(v.children.front(), layer)) {
		for (int bits = 0; bits < (1 << sec.size()); ++bits) {
			std::vector<int> L, R;
			for (const auto& e : v.elems) {
				int k = static_cast<int>(std::find(sec.begin(), sec.end(), e.sector) - sec.begin());
				((e.side ^ ((bits >> k) & 1)) == 0 ? R : L).push_back(e.x);
			}
			for (Order l : sideOrders(L)) {
				std::reverse(l.begin(), l.end());
				for (const Order& r : sideOrders(R)) {
					Order o = l;
					o.insert(o.end(), inner.begin(), inner.end());
					o.insert(o.end(), r.begin(), r.end());
					out.push_back(o);
				}
			}
		}
	}
	return out;
}

std::vector<int> layers(const Matrix& D, int p) {
	std::vector<Dist> vals;
	for (size_t x = 0; x < D.size(); ++x) {
		if (static_cast<int>(x) != p) {
			vals.push_back(D[p][x]);
		}
	}
	std::sort(vals.begin(), vals.end());
	vals.erase(std::unique(vals.begin(), vals.end()), vals.end());
	std::vector<int> layer(D.size(), 0);
	for (size_t x = 0; x < D.size(); ++x) {
		if (static_cast<int>(x) != p) {
			layer[x] = static_cast<int>(std::lower_bound(vals.begin(), vals.end(), D[p][x]) - vals.begin());
		}
	}
	return layer;
}

//! Random asymmetric Robinson dissimilarity for 0 < 1 < ... < n-1: upper and lower parts are two
//! independent Robinson dissimilarities (as random_robinson_directed in the robinson repository),
//! or, with \p ultra, two independent ultrametrics of hierarchies of intervals (many ties).
Matrix randomDirected(int n, std::mt19937& rng, bool ultra = false) {
	auto robinson = [&]() {
		Matrix R(n, std::vector<Dist>(n, 0));
		for (int k = 1; k < n; ++k) {
			for (int i = 0; i + k < n; ++i) {
				int j = i + k;
				Dist base = k > 1 ? std::max(R[i][j - 1], R[i + 1][j]) : 0;
				R[i][j] = R[j][i] = base + std::uniform_int_distribution<int>(k > 1 ? 0 : 1, 2)(rng);
			}
		}
		return R;
	};
	auto ultrametric = [&]() { // hierarchy of nested intervals, distance = height
		Matrix U(n, std::vector<Dist>(n, 0));
		std::function<void(int, int, Dist)> split = [&](int lo, int hi, Dist h) {
			if (hi <= lo) {
				return;
			}
			int k = std::uniform_int_distribution<int>(2, std::min(4, hi - lo + 1))(rng);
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
					for (int x = first[a]; a != b && x <= last[a]; ++x) {
						for (int y = first[b]; y <= last[b]; ++y) {
							U[x][y] = h;
						}
					}
				}
			}
			for (int a = 0; a < k; ++a) {
				split(first[a], last[a], h - std::uniform_int_distribution<int>(1, 2)(rng));
			}
		};
		split(0, n - 1, 2 * n);
		return U;
	};
	Matrix F = ultra ? ultrametric() : robinson(), B = ultra ? ultrametric() : robinson();
	Matrix D(n, std::vector<Dist>(n, 0));
	for (int i = 0; i < n; ++i) {
		for (int j = i + 1; j < n; ++j) {
			D[i][j] = F[i][j];
			D[j][i] = B[i][j];
		}
	}
	return D;
}

}

go_bandit([]() {
	describe("PSTree", []() {
		it("represents the one-missing-entry counterexample by a single S-node", []() {
			Matrix D = withMissing({{0, 1, 2, 1}, {1, 0, 0, 1}, {2, 0, 0, 1}, {1, 1, 1, 0}}, {{1, 2}});
			AssertThat(normalized(D, 0), Equals("S{1;{2+},{3+,4+}}"));
		});
		it("gives a C-node for a path metric", []() {
			Matrix D {{0, 1, 2, 3}, {1, 0, 1, 2}, {2, 1, 0, 1}, {3, 2, 1, 0}};
			AssertThat(normalized(D, 1), Equals("C[1,2,3,4]"));
		});
		it("gives a P-node when all distances are equal", []() {
			Matrix D {{0, 1, 1, 1}, {1, 0, 1, 1}, {1, 1, 0, 1}, {1, 1, 1, 0}};
			AssertThat(normalized(D, 0), Equals("(1,2,3,4)"));
		});
		it("absorbs an undecided element next to the inner block (N5)", []() {
			Matrix D {{0, 1, 2, 2}, {1, 0, 1, 1}, {2, 1, 0, 1}, {2, 1, 1, 0}};
			AssertThat(normalized(D, 3, false), Equals("S{4;{1+,2+},{3+}}"));
			AssertThat(normalized(D, 3), Equals("C[(3,4),2,1]"));
		});
		it("puts an undecided element at an end outside (N6)", []() {
			Matrix D {{0, 2, 2, 2}, {2, 0, 1, 2}, {2, 1, 0, 1}, {2, 2, 1, 0}};
			AssertThat(normalized(D, 3, false), Equals("S{4;{1+},{2+,3+}}"));
			AssertThat(normalized(D, 3), Equals("(1,C[2,3,4])"));
		});
		it("gives the PQ-tree of an ultrametric (N7)", []() {
			Matrix D {{0, 8, 8, 8}, {8, 0, 8, 8}, {8, 8, 0, 7}, {8, 8, 7, 0}};
			AssertThat(normalized(D, 0, false), Equals("S{1;{2+},{3+,4+}}"));
			AssertThat(normalized(D, 0), Equals("((3,4),1,2)"));
			Matrix E {{0, 15, 17, 17, 17, 17, 17, 18, 18}, {15, 0, 17, 17, 17, 17, 17, 18, 18},
					{17, 17, 0, 17, 17, 17, 17, 18, 18}, {17, 17, 17, 0, 16, 17, 17, 18, 18},
					{17, 17, 17, 16, 0, 17, 17, 18, 18}, {17, 17, 17, 17, 17, 0, 15, 18, 18},
					{17, 17, 17, 17, 17, 15, 0, 18, 18}, {18, 18, 18, 18, 18, 18, 18, 0, 16},
					{18, 18, 18, 18, 18, 18, 18, 16, 0}};
			AssertThat(normalized(E, 0), Equals("(((1,2),(4,5),(6,7),3),(8,9))"));
		});
		it("restricts then inserts with an incomplete row p", []() {
			// path metric 1-2-3-4-5 with d(1,3) missing, pivot 1
			Matrix D {{0, 1, MISSING, 3, 4}, {1, 0, 1, 2, 3}, {MISSING, 1, 0, 1, 2}, {3, 2, 1, 0, 1},
					{4, 3, 2, 1, 0}};
			PSNode v = restrictInsert(D, 0);
			AssertThat(v.count(PSNode::Kind::S), Equals(0));
			PSTree T(D, 0);
			AssertThat(T.admits(v, {0, 1, 2, 3, 4}), IsTrue());
			// 3 is placed between 2 and 4 ({1,2,3} and {2,3,4} certified); the order of 2 and 3
			// stays free: 1 3 2 4 5 is only excluded by the triple (3, 2, 4), not by a pair
			AssertThat(v.canonical(), Equals("C[1,(2,3),4,5]"));
		});
		it("extends to asymmetric dissimilarities with out- and in-balls", []() {
			std::mt19937 rng(42);
			int checked = 0, complete = 0, pc = 0;
			for (bool ultra : {false, true})
			for (double rate : {0.0, 0.1, 0.3}) {
				for (int t = 0; t < 150; ++t) {
					int n = std::uniform_int_distribution<int>(4, 7)(rng);
					int p = std::uniform_int_distribution<int>(0, n - 1)(rng);
					Matrix D = randomDirected(n, rng, ultra);
					std::bernoulli_distribution miss(rate);
					for (int i = 0; i < n; ++i) {
						for (int j = 0; j < n; ++j) {
							if (i != j && i != p && j != p && miss(rng)) {
								D[i][j] = MISSING;
							}
						}
					}
					PSTree T(D, p);
					AssertThat(T.insertAllRows(), IsTrue()); // the natural order is compatible
					T.inferLocal(true);
					AssertThat(T.contradiction(), IsFalse());
					PSNode v = T.normalize(true, true, true);
					PSNode vr = T.refine(v);
					std::set<Order> R;
					for (const Order& o : orders(vr, std::vector<int>(n, 0))) {
						R.insert(o);
					}
					Matrix Dm = D; // incomplete row and column p for restrictInsert
					int x = (p + 1) % n;
					Dm[p][x] = Dm[x][p] = MISSING;
					PSNode w = restrictInsert(Dm), u = restrictInsert(Dm, p);
					PSTree Tm(Dm, p);
					Order o(n);
					std::iota(o.begin(), o.end(), 0);
					do {
						if (compatible(o, D)) {
							AssertThat(T.admits(v, o), IsTrue());
							AssertThat(R.count(o), Equals(1u)); // refined tree, sound
						} else if (rate == 0.0 && vr.count(PSNode::Kind::S) == 0) {
							AssertThat(R.count(o), Equals(0u)); // and exact without missing entries
						}
						if (compatible(o, Dm)) {
							AssertThat(Tm.admits(w, o), IsTrue());
							AssertThat(Tm.admits(u, o), IsTrue());
						}
					} while (std::next_permutation(o.begin(), o.end()));
					++checked;
					if (rate == 0.0) {
						++complete;
						pc += v.count(PSNode::Kind::S) == 0;
					}
				}
			}
			AssertThat(checked, Equals(900));
			AssertThat(pc, Equals(complete)); // a PC-tree without missing entries
		});
		it("reads and writes the curly-brace notation", []() {
			Matrix D = withMissing({{0, 1, 2, 1}, {1, 0, 0, 1}, {2, 0, 0, 1}, {1, 1, 1, 0}}, {{1, 2}});
			PSNode v = parsePSTree("{ 1 ; {2+}, {4+, 3+} }", D, 0);
			AssertThat(v.canonical(), Equals("S{1;{2+},{3+,4+}}"));
			AssertThat(v.word(true), Equals("S{1;{2+_0},{3+_1,4+_0}}"));
			PSTree T(D, 0);
			int admitted = 0;
			std::vector<int> o {0, 1, 2, 3};
			do {
				if (o.front() < o.back()) {
					admitted += T.admits(v, o);
				}
			} while (std::next_permutation(o.begin(), o.end()));
			AssertThat(admitted, Equals(3)); // 1243, 1423, 2143
			AssertThat(parsePSTree("{1;{2-},{3-,4-}}", D, 0).canonical(), Equals("S{1;{2+},{3+,4+}}"));
			AssertThat(parsePSTree("S{1;{2+},{3+,4+}}", D, 0).canonical(), Equals("S{1;{2+},{3+,4+}}"));
			AssertThat(parsePSTree("[5,4,(3,2),1]").canonical(), Equals("C[1,(2,3),4,5]"));
			AssertThat(parsePSTree("((1))").canonical(), Equals("1"));
			// prefixes are optional when reading: plain and prefixed words give the same tree
			AssertThat(parsePSTree("{1;{2+},{3+,4+}}", D, 0).canonical(), Equals("S{1;{2+},{3+,4+}}"));
			AssertThat(parsePSTree("C[5,4,P(3,2),1]").canonical(), Equals("C[1,(2,3),4,5]"));
			AssertThat(parsePSTree("P(C[1,2,3],4)").canonical(), Equals("(4,C[1,2,3])"));
			for (std::string bad : {"(1,2", "{1;{2}}", "{1;}", "(1,1)", "[0,1]", "(1,2))", "x", "C(1,2)", "S[1,2]"}) {
				AssertThrows(std::invalid_argument, parsePSTree(bad));
			}
		});
		it("detects an odd cycle of side relations", []() {
			// x=1, y=2, z=3 around p=0: 1,2 same side, 2,3 same side, 1,3 opposite
			Matrix D {{0, 5, 5, 5}, {5, 0, 1, 9}, {5, 1, 0, 1}, {5, 9, 1, 0}};
			PSTree T(D, 0);
			AssertThat(T.insertAllRows(), IsFalse());
			AssertThat(T.contradiction(), IsTrue());
		});
		it("agrees with the Julia prototype and contains every compatible order", []() {
			// random Robinson and ultrametric instances, 0 to 50 % missing entries
			std::ifstream in(PSTREE_TEST_DATA);
			AssertThat(in.good(), IsTrue());
			Matrix D;
			int p, cases = 0, snodes = 0, checked = 0;
			while (readMatrix(in, D, p)) {
				std::string expected;
				in >> expected;
				PSTree T(D, p);
				T.insertAllRows();
				T.inferLocal();
				PSNode v = T.normalize();
				AssertThat(v.canonical(), Equals(expected));
				// notation: the word read back gives the same word and the same orders
				PSNode back = parsePSTree(expected, D, p);
				AssertThat(back.canonical(), Equals(expected));
				std::string layered = v.word(true);
				PSNode backLayered = parsePSTree(layered);
				AssertThat(backLayered.word(true), Equals(layered));
				PSTree T2(D, p);
				T2.insertAllRows();
				T2.inferLocal(true);
				PSNode v2 = T2.normalize(true, true);
				PSNode v3 = recurse(D, p, v2, RecursivePivot::Complete);
				PSNode v4 = recurse(D, p, v2, RecursivePivot::Corner);
				AssertThat(sElements(v3), IsLessThanOrEqualTo(sElements(v2)));
				PSNode v5 = T2.normalize(true, true, true);
				PSNode v6 = recurse(D, p, v5, RecursivePivot::End, 5, true);
				// incomplete row p: d(p,x) removed for the first one or two elements x != p
				Matrix Dm = D;
				int removed = 0;
				for (int x = 0; x < static_cast<int>(D.size()) && removed < 1 + (cases % 2); ++x) {
					if (x != p) {
						Dm[p][x] = Dm[x][p] = MISSING;
						++removed;
					}
				}
				PSNode v7 = restrictInsert(Dm, p);
				PSTree T7(Dm, p);
				PSNode v8 = restrictInsert(Dm); // around the most complete row
				AssertThat(T2.contradiction(), IsFalse());
				snodes += v.count(PSNode::Kind::S) > 0;
				++cases;
				if (D.size() <= 7) {
					auto layer = layers(D, p);
					std::set<Order> F;
					for (const Order& o : orders(v, layer)) {
						F.insert(o);
					}
					Order o(D.size());
					std::iota(o.begin(), o.end(), 0);
					do {
						if (compatible(o, D)) {
							AssertThat(F.count(o), Equals(1u));
						}
						AssertThat(T.admits(v, o), Equals(F.count(o) == 1));
						AssertThat(T.admits(back, o), Equals(F.count(o) == 1));
						AssertThat(T.admits(backLayered, o), Equals(F.count(o) == 1));
						if (compatible(o, D)) { // corner lemma: incomplete rows, rows known on the blocks
							AssertThat(T2.admits(v2, o), IsTrue());
							AssertThat(T2.admits(v3, o), IsTrue()); // recursive PSTrees
							AssertThat(T2.admits(v4, o), IsTrue());
							AssertThat(T2.admits(v5, o), IsTrue()); // exclusion certificates
							AssertThat(T2.admits(v6, o), IsTrue()); // recursion with certificates
						}
						if (compatible(o, Dm)) { // restrict then insert, incomplete row p
							AssertThat(T7.admits(v7, o), IsTrue());
							AssertThat(T7.admits(v8, o), IsTrue());
						}
					} while (std::next_permutation(o.begin(), o.end()));
					++checked;
				}
			}
			AssertThat(cases, Equals(2400));
			AssertThat(snodes, IsGreaterThan(0));
			AssertThat(checked, IsGreaterThan(500));
		});
		it("reduces the chord rule of a point chord to the side relation", []() {
			std::mt19937 rng(11);
			for (int t = 0; t < 200; ++t) {
				int n = 6;
				Matrix D(n, std::vector<Dist>(n, 0));
				for (int i = 0; i < n; ++i) {
					for (int j = i + 1; j < n; ++j) {
						D[i][j] = D[j][i] = std::uniform_int_distribution<int>(0, 5)(rng) == 0
								? MISSING : std::uniform_int_distribution<int>(1, 4)(rng);
					}
				}
				for (int p = 0; p < n; ++p) {
					for (int x = 0; x < n; ++x) {
						for (int y = 0; y < n; ++y) {
							if (x != p && y != p && x != y) {
								AssertThat(chordRelation(D, p, p, x, y) == sideRelation(D, p, x, y), IsTrue());
								AssertThat(chordPrecedence(D, p, p, x, y) == Precedence::Undecided, IsTrue());
							}
						}
					}
				}
			}
		});
		it("decides chord sides and precedences that hold in every bottleneck Kalmanson order", []() {
			std::mt19937 rng(47);
			long decided = 0, precedences = 0;
			for (int n = 5; n <= 7; ++n) {
				int instances = 0;
				for (int t = 0; t < 100000 && instances < (n < 7 ? 150 : 40); ++t) {
					Matrix D(n, std::vector<Dist>(n, 0));
					for (int i = 0; i < n; ++i) {
						for (int j = i + 1; j < n; ++j) {
							D[i][j] = D[j][i] = std::uniform_int_distribution<int>(0, 7)(rng) == 0
									? MISSING : std::uniform_int_distribution<int>(1, 4)(rng);
						}
					}
					std::vector<Order> K; // cyclic orders, 0 first
					Order o(n);
					std::iota(o.begin(), o.end(), 0);
					do {
						if (bottleneckKalmanson(D, o)) {
							K.push_back(o);
						}
					} while (std::next_permutation(o.begin() + 1, o.end()));
					if (K.empty()) {
						continue;
					}
					++instances;
					for (const Order& c : K) {
						std::vector<int> pos(n);
						for (int i = 0; i < n; ++i) {
							pos[c[i]] = i;
						}
						auto from = [&](int p, int x) { return (pos[x] - pos[p] + n) % n; };
						for (int p = 0; p < n; ++p) {
							for (int q = 0; q < n; ++q) {
								if (q == p) {
									continue;
								}
								for (int x = 0; x < n; ++x) {
									for (int y = 0; y < n; ++y) {
										if (x == y || x == p || x == q || y == p || y == q) {
											continue;
										}
										bool sx = from(p, x) < from(p, q), sy = from(p, y) < from(p, q);
										Side s = chordRelation(D, p, q, x, y);
										if (s != Side::Undecided) {
											++decided;
											AssertThat(s == Side::Same, Equals(sx == sy));
										}
										Precedence r = chordPrecedence(D, p, q, x, y);
										if (sx == sy && r != Precedence::Undecided) {
											++precedences; // along the arc from p: forward on p -> q, backward on q -> p
											bool xFirst = sx ? from(p, x) < from(p, y) : from(p, x) > from(p, y);
											AssertThat(r == Precedence::Before, Equals(xFirst));
										}
									}
								}
							}
						}
					}
				}
			}
			AssertThat(decided, IsGreaterThan(10000));
			AssertThat(precedences, IsGreaterThan(10000));
		});
		it("reads and writes non-crossing nodes ~X<...>", []() {
			AssertThat(parsePSTree("~X<(2,3),4,(1,5,6),7>").canonical(), Equals("~X<(1,5,6),(2,3),4,7>"));
			AssertThat(parsePSTree("!X< 7, 4 ,P(3,2), (6,5,1)>").canonical(), Equals("~X<(1,5,6),(2,3),4,7>"));
			AssertThat(parsePSTree("<1,<2,3>,C[4,5,6,7]>").canonical(), Equals("~X<1,C[4,5,6,7],~X<2,3>>"));
			AssertThat(parsePSTree("~X<5>").canonical(), Equals("5"));
			AssertThat(parsePSTree("~X<(1,2),S{3;{4+}}>").count(PSNode::Kind::N), Equals(1));
			for (std::string bad : {"~Y<1,2>", "~X(1,2)", "<1,2]", "~X<1,1>", "!<1,2>"}) {
				AssertThrows(std::invalid_argument, parsePSTree(bad));
			}
		});
		it("gives the exact bottleneck Kalmanson orders of planted instances by non-crossing nodes", []() {
			std::mt19937 rng(23);
			auto cyclic = [](int n) {
				std::vector<Order> out;
				Order o(n);
				std::iota(o.begin(), o.end(), 0);
				do {
					if (o[1] < o[n - 1]) {
						out.push_back(o);
					}
				} while (std::next_permutation(o.begin() + 1, o.end()));
				return out;
			};
			int nonPC = 0, sound = 0;
			for (int n = 5; n <= 8; ++n) {
				auto all = cyclic(n);
				for (int t = 0; t < 40; ++t) {
					// planted: d(x,y) = largest weight of the circular splits separating x and y
					std::vector<std::pair<int, Dist>> S;
					for (int i = 0; i < n; ++i) {
						S.push_back({1 << i, 1});
					}
					for (int s = 0; s < n / 2 + 1; ++s) {
						int a = std::uniform_int_distribution<int>(0, n - 1)(rng);
						int len = std::uniform_int_distribution<int>(2, n - 2)(rng), m = 0;
						for (int k = 0; k < len; ++k) {
							m |= 1 << ((a + k) % n);
						}
						S.push_back({m, std::uniform_int_distribution<int>(2, 5)(rng)});
					}
					Order perm(n);
					std::iota(perm.begin(), perm.end(), 0);
					std::shuffle(perm.begin(), perm.end(), rng);
					Matrix D(n, std::vector<Dist>(n, 0));
					for (int x = 0; x < n; ++x) {
						for (int y = x + 1; y < n; ++y) {
							Dist w = 0;
							for (auto [m, v] : S) {
								if (((m >> x) & 1) != ((m >> y) & 1)) {
									w = std::max(w, v);
								}
							}
							D[perm[x]][perm[y]] = D[perm[y]][perm[x]] = w;
						}
					}
					PSNode T = kalmansonTree(D);
					AssertThat(parsePSTree(T.canonical()).canonical(), Equals(T.canonical()));
					int k = 0;
					for (const Order& o : all) {
						bool K = bottleneckKalmanson(D, o);
						k += K;
						AssertThat(admitsCyclic(T, o), Equals(K));
					}
					nonPC += T.count(PSNode::Kind::N) > 0 && k < static_cast<int>(all.size());
				}
				// random matrices: sound (the connected levels are cyclic PC-trees of the chord arcs)
				for (int t = 0; t < 40; ++t) {
					Matrix D(n, std::vector<Dist>(n, 0));
					for (int i = 0; i < n; ++i) {
						for (int j = i + 1; j < n; ++j) {
							D[i][j] = D[j][i] = std::uniform_int_distribution<int>(1, 4)(rng);
						}
					}
					PSNode T = kalmansonTree(D);
					for (const Order& o : all) {
						if (bottleneckKalmanson(D, o)) {
							++sound;
							AssertThat(admitsCyclic(T, o), IsTrue());
						}
					}
				}
			}
			AssertThat(nonPC, IsGreaterThan(50));
			AssertThat(sound, IsGreaterThan(20));
			Matrix M {{0, 1, 2, 1}, {1, 0, MISSING, 1}, {2, MISSING, 0, 1}, {1, 1, 1, 0}};
			AssertThrows(std::invalid_argument, kalmansonTree(M));
		});
	});
});
