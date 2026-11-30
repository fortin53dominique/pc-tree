/** \file
 * \brief Experiment: the linear four-point bottleneck condition.
 *
 * For i < j < k < l in a linear order, m(ij,kl) <= m(ik,jl) <= m(il,jk), with
 * m(ab,ce) = max(d(a,b), d(c,e)): two sides of the quadrilateral, then its
 * diagonals, then the two remaining sides. With j = k it is the three-point
 * Robinson condition; with i < j < k < l only, it is strictly weaker.
 *
 * Random symmetric matrices (values 1..4, n = 5..8) whose set L of orders
 * (up to reversal) satisfying the condition is neither empty nor everything:
 *  - is L the frontier of a PQ-tree (its common intervals)?
 *  - 5-point local consistency on the domains of the quadruples (their 12
 *    orders up to reversal): are the domains those of L, is emptiness found,
 *    is the PQ-tree of the certified intervals exact?
 *  - is every order of L an order of the normalized PSTree (restrictInsert)
 *    around each pivot, built from the three-point side relations?
 */
#include <algorithm>
#include <array>
#include <iostream>
#include <numeric>
#include <random>
#include <set>
#include <vector>
#include <pctree/PSTree.h>
using namespace pc_tree::ps;
using Order = std::vector<int>;

static int N;
static std::vector<std::array<int, 4>> quads;
static std::vector<int> qidx;
int qi(std::array<int, 4> q) { std::sort(q.begin(), q.end()); return qidx[((q[0] * N + q[1]) * N + q[2]) * N + q[3]]; }
static std::vector<std::array<int, 4>> states; // orders of positions 0..3 up to reversal (first < last)

std::vector<Order> linearOrders(const std::vector<int>& e) {
	std::vector<Order> out; Order o = e; std::sort(o.begin(), o.end());
	do { if (o.front() < o.back()) out.push_back(o); } while (std::next_permutation(o.begin(), o.end()));
	return out;
}
// state of quadruple q (sorted) in the order given by positions
int stateOf(const std::vector<int>& pos, const std::array<int, 4>& q) {
	std::array<int, 4> idx = {0, 1, 2, 3};
	std::sort(idx.begin(), idx.end(), [&](int a, int b) { return pos[q[a]] < pos[q[b]]; });
	if (idx[0] > idx[3]) std::reverse(idx.begin(), idx.end());
	for (size_t s = 0; s < states.size(); ++s) if (states[s] == idx) return s;
	return -1;
}
long m(const Matrix& D, int a, int b, int c, int e) { return std::max(D[a][b], D[c][e]); }
bool fourPoint(const Matrix& D, int i, int j, int k, int l) {
	return m(D, i, j, k, l) <= m(D, i, k, j, l) && m(D, i, k, j, l) <= m(D, i, l, j, k);
}
bool linearFourPoint(const Matrix& D, const Order& o) {
	int n = o.size();
	for (int a = 0; a < n; ++a) for (int b = a + 1; b < n; ++b) for (int c = b + 1; c < n; ++c) for (int d = c + 1; d < n; ++d)
		if (!fourPoint(D, o[a], o[b], o[c], o[d])) return false;
	return true;
}
bool robinson(const Matrix& D, const Order& o) {
	int n = o.size();
	for (int a = 0; a < n; ++a) for (int b = a + 1; b < n; ++b) for (int c = b + 1; c < n; ++c)
		if (D[o[a]][o[c]] < std::max(D[o[a]][o[b]], D[o[b]][o[c]])) return false;
	return true;
}
bool propagate(std::vector<int>& dom, int n) {
	std::vector<std::vector<int>> subs; std::vector<int> sel(n, 0); std::fill(sel.end() - 5, sel.end(), 1);
	do { std::vector<int> s; for (int i = 0; i < n; ++i) if (sel[i]) s.push_back(i); subs.push_back(s); } while (std::next_permutation(sel.begin(), sel.end()));
	bool changed = true; std::vector<int> pos(n);
	while (changed) {
		changed = false;
		for (auto& s : subs) {
			std::vector<std::array<int, 4>> qs;
			for (int a = 0; a < 5; ++a) for (int b = a + 1; b < 5; ++b) for (int c = b + 1; c < 5; ++c) for (int d = c + 1; d < 5; ++d)
				qs.push_back({s[a], s[b], s[c], s[d]});
			std::vector<int> sup(qs.size(), 0);
			for (auto& o : linearOrders(s)) {
				for (int i = 0; i < 5; ++i) pos[o[i]] = i;
				std::vector<int> st(qs.size()); bool ok = true;
				for (size_t j = 0; j < qs.size() && ok; ++j) { st[j] = stateOf(pos, qs[j]); ok = dom[qi(qs[j])] >> st[j] & 1; }
				if (ok) for (size_t j = 0; j < qs.size(); ++j) sup[j] |= 1 << st[j];
			}
			for (size_t j = 0; j < qs.size(); ++j) { int& d = dom[qi(qs[j])]; if (sup[j] != d) { d = sup[j]; changed = true; if (!d) return false; } }
		}
	}
	return true;
}
bool isInterval(const std::vector<int>& pos, int mask, int n) {
	int lo = n, hi = -1, c = 0;
	for (int x = 0; x < n; ++x) if (mask >> x & 1) { lo = std::min(lo, pos[x]); hi = std::max(hi, pos[x]); ++c; }
	return hi - lo + 1 == c;
}
// x never between a and b in the states allowed for some quadruple {a, x, b, y}
bool neverBetween(const std::vector<int>& dom, int n, int a, int x, int b) {
	for (int y = 0; y < n; ++y) {
		if (y == a || y == x || y == b) continue;
		std::array<int, 4> q = {a, x, b, y}; std::sort(q.begin(), q.end());
		int ia = std::find(q.begin(), q.end(), a) - q.begin(), ix = std::find(q.begin(), q.end(), x) - q.begin(),
			ib = std::find(q.begin(), q.end(), b) - q.begin(), d = dom[qi(q)];
		bool can = false;
		for (size_t s = 0; s < states.size(); ++s) if (d >> s & 1) {
			int p[4]; for (int t = 0; t < 4; ++t) p[states[s][t]] = t;
			if ((p[ia] < p[ix] && p[ix] < p[ib]) || (p[ib] < p[ix] && p[ix] < p[ia])) can = true;
		}
		if (!can) return true;
	}
	return false;
}
int main() {
	{ std::array<int, 4> p = {0, 1, 2, 3}; do { if (p[0] < p[3]) states.push_back(p); } while (std::next_permutation(p.begin(), p.end())); }
	std::mt19937 rng(11);
	for (int n = 5; n <= 8; ++n) {
		N = n; quads.clear(); qidx.assign(n * n * n * n, -1);
		for (int a = 0; a < n; ++a) for (int b = a + 1; b < n; ++b) for (int c = b + 1; c < n; ++c) for (int d = c + 1; d < n; ++d) {
			qidx[((a * n + b) * n + c) * n + d] = quads.size(); quads.push_back({a, b, c, d}); }
		Order e(n); std::iota(e.begin(), e.end(), 0); auto all = linearOrders(e);
		int target = n <= 6 ? 300 : (n == 7 ? 150 : 60), inst = 0, empty = 0, emptyFound = 0, withRob = 0, pq = 0, domEq = 0, certExact = 0;
		long ordersL = 0, ordersR = 0, admittedL = 0, admittedR = 0, checks = 0, checksR = 0;
		for (int t = 0; t < 300000 && (inst < target || empty < 100); ++t) {
			Matrix D(n, std::vector<long>(n, 0));
			for (int i = 0; i < n; ++i) for (int j = i + 1; j < n; ++j) D[i][j] = D[j][i] = std::uniform_int_distribution<int>(1, 4)(rng);
			std::vector<Order> L, R; std::vector<int> pos(n), truth(quads.size(), 0);
			for (auto& o : all) if (linearFourPoint(D, o)) {
				L.push_back(o); if (robinson(D, o)) R.push_back(o);
				for (int i = 0; i < n; ++i) pos[o[i]] = i;
				for (size_t q = 0; q < quads.size(); ++q) truth[q] |= 1 << stateOf(pos, quads[q]);
			}
			if (L.size() == all.size()) continue;
			std::vector<int> dom(quads.size(), 0);
			for (size_t q = 0; q < quads.size(); ++q) for (size_t s = 0; s < states.size(); ++s) {
				auto& Q = quads[q]; auto& S = states[s];
				if (fourPoint(D, Q[S[0]], Q[S[1]], Q[S[2]], Q[S[3]])) dom[q] |= 1 << s; }
			bool ok = propagate(dom, n);
			if (L.empty()) { if (empty < 100) { ++empty; emptyFound += !ok; } continue; }
			if (inst >= target) continue; ++inst;
			// PQ frontier and certified intervals
			std::vector<int> common, cert;
			for (int mask = 1; mask < (1 << n) - 1; ++mask) { int c = __builtin_popcount(mask); if (c < 2) continue;
				bool all1 = true; for (auto& o : L) { for (int i = 0; i < n; ++i) pos[o[i]] = i; if (!(all1 = isInterval(pos, mask, n))) break; }
				if (all1) common.push_back(mask);
				bool cc = ok; for (int a = 0; a < n && cc; ++a) for (int b = a + 1; b < n && cc; ++b) if ((mask >> a & 1) && (mask >> b & 1))
					for (int x = 0; x < n && cc; ++x) if (!(mask >> x & 1)) cc = neverBetween(dom, n, a, x, b);
				if (cc) cert.push_back(mask); }
			auto frontier = [&](const std::vector<int>& sets) { std::set<Order> F;
				for (auto& o : all) { for (int i = 0; i < n; ++i) pos[o[i]] = i; bool g = true; for (int s : sets) if (!(g = isInterval(pos, s, n))) break; if (g) F.insert(o); }
				return F; };
			std::set<Order> Ls(L.begin(), L.end());
			pq += frontier(common) == Ls; certExact += frontier(cert) == Ls;
			domEq += ok && dom == truth;
			// PSTree around every pivot
			withRob += !R.empty(); ordersL += L.size(); ordersR += R.size();
			for (int p = 0; p < n; ++p) {
				PSNode v = restrictInsert(D, p); PSTree T(D, p);
				for (auto& o : L) { bool a = T.admits(v, o); ++checks; admittedL += a; }
				for (auto& o : R) { ++checksR; admittedR += T.admits(v, o); }
			}
		}
		std::cout << "n=" << n << ": " << inst << " instances (" << withRob << " with a Robinson order), "
				  << ordersL << " four-point orders (" << ordersR << " Robinson); PQ-tree frontier " << pq << "/" << inst
				  << "; 5-point domains exact " << domEq << ", PQ-tree of certified intervals exact " << certExact
				  << "; empty detected " << emptyFound << "/" << empty
				  << "; PSTree admits four-point orders " << admittedL << "/" << checks << ", Robinson orders " << admittedR << "/" << checksR << "\n";
	}
}
