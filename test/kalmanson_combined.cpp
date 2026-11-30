/** \file
 * \brief Experiment: combining the chords of the bottleneck Kalmanson property.
 *
 * The chord rule and the precedences of a chord (p, q) only restrict, for every
 * quadruple {p, q, x, y}, the crossing matching to the matchings of largest
 * bottleneck. So the intersection of all chord S-nodes is exactly the set K of
 * bottleneck Kalmanson cyclic orders; the question is a polynomial structure.
 *
 * Every quadruple gets the domain of its possible crossing matchings (initially
 * those of largest bottleneck). Local consistency on k points (k = 5: the parity
 * closure of a chord is a chain of 5-point steps p, q, x, y, z; k = 6) keeps in
 * each domain the crossings induced by some cyclic order of the k points
 * consistent with all its quadruples. An arc A (2 <= |A| <= n-2) is certified
 * when no matching {aa', bb'} (a, a' in A, b, b' outside) remains possible. The
 * PC-tree of the certified arcs is compared with K: arcs enumerated, or only the
 * sides of the chords whose closed relations tie all other elements together.
 * Instances without a Kalmanson order: does the propagation empty a domain?
 * Two families: uniform values 1..4 (n = 5..8), and planted ones (n = 8..10):
 * a random cyclic order, d = a random non decreasing function (values 1..4) of
 * the circular distance, each entry redrawn with probability 0.15.
 */
#include <algorithm>
#include <array>
#include <functional>
#include <iostream>
#include <numeric>
#include <random>
#include <set>
#include <vector>
#include <pctree/PSTree.h>
using namespace pc_tree::ps;
using Order = std::vector<int>;

static int N;
static std::vector<int> qidx; // index of the sorted quadruple a<b<c<d
static std::vector<std::array<int, 4>> quads;
int qi(int a, int b, int c, int d) { return qidx[((a * N + b) * N + c) * N + d]; }

std::vector<Order> cyclicOrders(const std::vector<int>& elems) {
	std::vector<Order> out; Order o = elems; size_t n = o.size();
	do { if (n < 3 || o[1] < o[n - 1]) out.push_back(o); } while (std::next_permutation(o.begin() + 1, o.end()));
	return out;
}
// matching of the sorted quadruple a<b<c<d containing the pair (u, v): 0 {ab,cd}, 1 {ac,bd}, 2 {ad,bc}
int matchingOf(const std::array<int, 4>& q, int u, int v) {
	int iu = std::find(q.begin(), q.end(), u) - q.begin(), iv = std::find(q.begin(), q.end(), v) - q.begin();
	static const int M[4][4] = {{-1, 0, 1, 2}, {0, -1, 2, 1}, {1, 2, -1, 0}, {2, 1, 0, -1}};
	return M[iu][iv];
}
// crossing matching of the quadruple in the cyclic order given by positions
int crossing(const std::vector<int>& pos, const std::array<int, 4>& q) {
	std::array<int, 4> s = q;
	std::sort(s.begin(), s.end(), [&](int x, int y) { return pos[x] < pos[y]; });
	return matchingOf(q, s[0], s[2]);
}
int initialDomain(const Matrix& D, const std::array<int, 4>& q) {
	auto [a, b, c, d] = q;
	long m[3] = {std::max(D[a][b], D[c][d]), std::max(D[a][c], D[b][d]), std::max(D[a][d], D[b][c])};
	long M = std::max({m[0], m[1], m[2]}); int dom = 0;
	for (int i = 0; i < 3; ++i) if (m[i] == M) dom |= 1 << i;
	return dom;
}
// k-point local consistency; returns false if a domain becomes empty
bool propagate(std::vector<int>& dom, int n, int k) {
	k = std::min(k, n);
	std::vector<std::vector<int>> subsets; std::vector<int> sel(n, 0); std::fill(sel.end() - k, sel.end(), 1);
	do { std::vector<int> s; for (int i = 0; i < n; ++i) if (sel[i]) s.push_back(i); subsets.push_back(s); } while (std::next_permutation(sel.begin(), sel.end()));
	std::vector<std::vector<Order>> orders; for (auto& s : subsets) orders.push_back(cyclicOrders(s));
	bool changed = true;
	while (changed) {
		changed = false;
		for (size_t si = 0; si < subsets.size(); ++si) {
			auto& s = subsets[si]; std::vector<int> qs;
			for (int a = 0; a < k; ++a) for (int b = a + 1; b < k; ++b) for (int c = b + 1; c < k; ++c) for (int d = c + 1; d < k; ++d)
				qs.push_back(qi(s[a], s[b], s[c], s[d]));
			std::vector<int> support(qs.size(), 0); std::vector<int> pos(n);
			for (auto& o : orders[si]) {
				for (int i = 0; i < k; ++i) pos[o[i]] = i;
				bool ok = true; std::vector<int> cr(qs.size());
				for (size_t j = 0; j < qs.size() && ok; ++j) { cr[j] = crossing(pos, quads[qs[j]]); ok = dom[qs[j]] >> cr[j] & 1; }
				if (ok) for (size_t j = 0; j < qs.size(); ++j) support[j] |= 1 << cr[j];
			}
			for (size_t j = 0; j < qs.size(); ++j) if (support[j] != dom[qs[j]]) {
				dom[qs[j]] = support[j]; changed = true; if (!support[j]) return false; }
		}
	}
	return true;
}
bool certifiedArc(const std::vector<int>& dom, int n, int mask) {
	std::vector<int> in, out; for (int i = 0; i < n; ++i) (mask >> i & 1 ? in : out).push_back(i);
	for (size_t i = 0; i < in.size(); ++i) for (size_t j = i + 1; j < in.size(); ++j)
		for (size_t u = 0; u < out.size(); ++u) for (size_t v = u + 1; v < out.size(); ++v) {
			std::array<int, 4> q = {in[i], in[j], out[u], out[v]}; std::sort(q.begin(), q.end());
			if (dom[qi(q[0], q[1], q[2], q[3])] >> matchingOf(q, in[i], in[j]) & 1) return false;
		}
	return true;
}
bool isArc(const Order& o, int n, int m) {
	int c = __builtin_popcount(m);
	for (int s = 0; s < n; ++s) { int mask = 0; for (int t = 0; t < c; ++t) mask |= 1 << o[(s + t) % n]; if (mask == m) return true; }
	return false;
}
std::set<Order> frontier(const std::vector<int>& arcs, const std::vector<Order>& all, int n) {
	std::set<Order> G; for (auto& o : all) { bool ok = true; for (int m : arcs) if (!(ok = isArc(o, n, m))) break; if (ok) G.insert(o); }
	return G;
}
// arcs from the chords whose closed relations tie all other elements together
std::vector<int> chordSideArcs(const std::vector<int>& dom, int n) {
	std::set<int> out;
	for (int p = 0; p < n; ++p) for (int q = p + 1; q < n; ++q) {
		std::vector<int> par(n), pty(n, 0); std::iota(par.begin(), par.end(), 0);
		std::function<std::pair<int, int>(int)> fd = [&](int x) -> std::pair<int, int> { if (par[x] == x) return {x, 0}; auto [r, s] = fd(par[x]); pty[x] ^= s; par[x] = r; return {r, pty[x]}; };
		for (int x = 0; x < n; ++x) for (int y = x + 1; y < n; ++y) {
			if (x == p || x == q || y == p || y == q) continue;
			std::array<int, 4> qq = {p, q, x, y}; std::sort(qq.begin(), qq.end());
			int dm = dom[qi(qq[0], qq[1], qq[2], qq[3])], mpq = 1 << matchingOf(qq, p, q), rel = -1;
			if (!(dm & mpq)) rel = 0; else if (dm == mpq) rel = 1;
			if (rel < 0) continue;
			auto [rx, sx] = fd(x); auto [ry, sy] = fd(y); if (rx != ry) { par[ry] = rx; pty[ry] = sx ^ sy ^ rel; }
		}
		int root = -1, side[2] = {0, 0}; bool one = true;
		for (int x = 0; x < n && one; ++x) { if (x == p || x == q) continue; auto [r, s] = fd(x); if (root < 0) root = r; one = r == root; side[s] |= 1 << x; }
		if (!one) continue;
		for (int s = 0; s < 2; ++s) for (int e = 0; e < 4; ++e) {
			int m = side[s] | (e & 1 ? 1 << p : 0) | (e & 2 ? 1 << q : 0), c = __builtin_popcount(m);
			if (c >= 2 && c <= n - 2) out.insert(m);
		}
	}
	return {out.begin(), out.end()};
}
int main() {
	std::mt19937 rng(47);
	for (int fam = 0; fam < 2; ++fam) for (int n = fam ? 8 : 5; n <= (fam ? 10 : 8); ++n) {
		N = n; qidx.assign(n * n * n * n, -1); quads.clear();
		for (int a = 0; a < n; ++a) for (int b = a + 1; b < n; ++b) for (int c = b + 1; c < n; ++c) for (int d = c + 1; d < n; ++d) {
			qidx[((a * n + b) * n + c) * n + d] = quads.size(); quads.push_back({a, b, c, d}); }
		Order e(n); std::iota(e.begin(), e.end(), 0); auto all = cyclicOrders(e);
		int target = fam ? (n == 10 ? 30 : 100) : (n <= 7 ? 300 : 100), inst = 0, notPC = 0, empty = 0, emptyTarget = fam ? 0 : 100;
		long fixedTruth = 0; int sanity = 0;
		struct Lvl { long fixed = 0, unsound = 0, equal = 0; int arcsExact = 0, chordExact = 0, chordExactPC = 0, arcsExactNotPC = 0, emptyDetected = 0; } L[3];
		for (int t = 0; t < (fam ? 5000 : 200000) && (inst < target || empty < emptyTarget); ++t) {
			Matrix D(n, std::vector<long>(n, 0));
			if (!fam) { for (int i = 0; i < n; ++i) for (int j = i + 1; j < n; ++j) D[i][j] = D[j][i] = std::uniform_int_distribution<int>(1, 4)(rng); }
			else {
				Order pi(n); std::iota(pi.begin(), pi.end(), 0); std::shuffle(pi.begin(), pi.end(), rng);
				std::vector<int> f(n / 2 + 1, 1); for (int k = 1; k <= n / 2; ++k) f[k] = std::min(4, f[k - 1] + (int)std::uniform_int_distribution<int>(0, 1)(rng));
				for (int i = 0; i < n; ++i) for (int j = i + 1; j < n; ++j) { int k = std::min(j - i, n - j + i);
					long v = std::bernoulli_distribution(0.15)(rng) ? std::uniform_int_distribution<int>(1, 4)(rng) : f[k]; D[pi[i]][pi[j]] = D[pi[j]][pi[i]] = v; }
			}
			std::vector<int> dom0(quads.size()); for (size_t i = 0; i < quads.size(); ++i) dom0[i] = initialDomain(D, quads[i]);
			std::set<Order> K; std::vector<int> truth(quads.size(), 0), pos(n);
			for (auto& o : all) if (bottleneckKalmanson(D, o)) {
				K.insert(o); for (int i = 0; i < n; ++i) pos[o[i]] = i;
				for (size_t i = 0; i < quads.size(); ++i) truth[i] |= 1 << crossing(pos, quads[i]); }
			if (K.size() == all.size()) continue;
			if (K.empty()) {
				if (empty >= emptyTarget) continue; ++empty;
				for (int l = 0; l < 3; ++l) { auto dom = dom0; if (!(l == 0 ? true : propagate(dom, n, 4 + l))) ++L[l].emptyDetected;
					else if (l == 0) { bool z = false; for (int x : dom) z |= !x; L[0].emptyDetected += z; } }
				continue;
			}
			if (inst >= target) continue; ++inst;
			// sanity: K is the set of orders consistent with the initial domains
			{ int cnt = 0; for (auto& o : all) { for (int i = 0; i < n; ++i) pos[o[i]] = i; bool ok = true;
				for (size_t i = 0; i < quads.size() && ok; ++i) ok = dom0[i] >> crossing(pos, quads[i]) & 1; cnt += ok; } sanity += cnt == (int)K.size(); }
			std::vector<int> common; for (int m = 1; m < (1 << n) - 1; ++m) { int c = __builtin_popcount(m); if (c < 2 || c > n - 2) continue;
				bool ok = true; for (auto& o : K) if (!(ok = isArc(o, n, m))) break; if (ok) common.push_back(m); }
			bool pc = frontier(common, all, n) == K; notPC += !pc;
			for (size_t i = 0; i < quads.size(); ++i) fixedTruth += __builtin_popcount(truth[i]) == 1;
			for (int l = 0; l < 3; ++l) {
				auto dom = dom0; if (l > 0) propagate(dom, n, 4 + l);
				for (size_t i = 0; i < quads.size(); ++i) { L[l].fixed += __builtin_popcount(dom[i]) == 1; L[l].unsound += (truth[i] & ~dom[i]) != 0; L[l].equal += truth[i] == dom[i]; }
				std::vector<int> arcs; for (int m : common) if (certifiedArc(dom, n, m)) arcs.push_back(m); // certified arcs are common arcs (checked below)
				std::vector<int> allCert; for (int m = 1; m < (1 << n) - 1; ++m) { int c = __builtin_popcount(m); if (c >= 2 && c <= n - 2 && certifiedArc(dom, n, m)) allCert.push_back(m); }
				L[l].unsound += allCert.size() != arcs.size();
				bool ex = frontier(arcs, all, n) == K; L[l].arcsExact += ex; L[l].arcsExactNotPC += ex && !pc;
				bool cex = frontier(chordSideArcs(dom, n), all, n) == K; L[l].chordExact += cex; L[l].chordExactPC += cex && pc;
			}
		}
		long nq = (long)inst * quads.size();
		std::cout << (fam ? "planted " : "uniform ") << "n=" << n << ": " << inst << " instances (" << notPC << " not a PC-tree frontier), sanity " << sanity << "/" << inst
				  << "; quadruples " << nq << ", fixed in K " << fixedTruth << "; " << empty << " instances without a Kalmanson order\n";
		const char* name[3] = {"no propagation", "5-point", "6-point"};
		for (int l = 0; l < 3; ++l)
			std::cout << "   " << name[l] << ": fixed " << L[l].fixed << ", domains equal to K " << L[l].equal << "/" << nq << ", unsound " << L[l].unsound
					  << "; PC-tree of certified arcs exact " << L[l].arcsExact << "/" << inst << " (not PC " << L[l].arcsExactNotPC << ")"
					  << ", of chord sides exact " << L[l].chordExact << " (on PC frontiers " << L[l].chordExactPC << "/" << inst - notPC << ")"
					  << "; empty detected " << L[l].emptyDetected << "/" << empty << "\n";
	}
}
