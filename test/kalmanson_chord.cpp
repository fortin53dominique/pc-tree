/** \file
 * \brief Experiment: the chord rule of the bottleneck Kalmanson property.
 *
 * Random symmetric matrices (values 1..4, n = 4..7) whose bottleneck Kalmanson
 * cyclic orders are neither none nor all. For every chord (p, q): the decided
 * chord relations and their closure (union-find with parity) against the
 * brute-force orders, the precedences along the arcs, and the chord S-node
 * (orders respecting the closed relations and the precedences): does it
 * contain every Kalmanson order, exactly them? Also counts the instances whose
 * Kalmanson orders are not the frontier of a PC-tree (arc families).
 */
#include <algorithm>
#include <functional>
#include <iostream>
#include <numeric>
#include <random>
#include <set>
#include <vector>
#include <pctree/PSTree.h>
using namespace pc_tree::ps;
using Order = std::vector<int>;
bool robinson(const Order& o, const Matrix& D) {
	size_t n = o.size();
	for (size_t a = 0; a < n; ++a) for (size_t b = a + 1; b < n; ++b) for (size_t c = b + 1; c < n; ++c)
		if (D[o[a]][o[c]] < std::max(D[o[a]][o[b]], D[o[b]][o[c]])) return false;
	return true;
}
// cyclic orders: element 0 first, reversal canonical (compare o[1] with o[n-1])
std::vector<Order> cyclicOrders(int n) {
	std::vector<Order> out; Order o(n); std::iota(o.begin(), o.end(), 0);
	do { if (o[1] < o[n - 1]) out.push_back(o); } while (std::next_permutation(o.begin() + 1, o.end()));
	return out;
}
// side of the chord (p,q): whether x lies on the arc from p to q (forward)
bool onArc(const std::vector<int>& pos, int n, int p, int q, int x) {
	int a = (pos[x] - pos[p] + n) % n, b = (pos[q] - pos[p] + n) % n;
	return a < b;
}
// position of x along its arc from p to q (distance from p along that arc)
int along(const std::vector<int>& pos, int n, int p, int q, int x) {
	return onArc(pos, n, p, q, x) ? (pos[x] - pos[p] + n) % n : (pos[p] - pos[x] + n) % n;
}
bool isArcFamilyFrontier(const std::set<Order>& K, int n, const std::vector<Order>& all) {
	auto isArc = [&](const Order& o, int m) { // m consecutive on the cycle
		int c = __builtin_popcount(m); if (c == 0 || c == n) return true;
		for (int s = 0; s < n; ++s) { int mask = 0; for (int t = 0; t < c; ++t) mask |= 1 << o[(s + t) % n]; if (mask == m) return true; }
		return false; };
	std::vector<int> common;
	for (int m = 1; m < (1 << n) - 1; ++m) { if (__builtin_popcount(m) < 2 || __builtin_popcount(m) > n - 2) continue;
		bool ok = true; for (auto& o : K) ok &= isArc(o, m); if (ok) common.push_back(m); }
	std::set<Order> G; for (auto& o : all) { bool ok = true; for (int m : common) ok &= isArc(o, m); if (ok) G.insert(o); }
	return G == K;
}
int main() {
	std::mt19937 rng(47);
	for (int n = 4; n <= 7; ++n) {
		auto all = cyclicOrders(n);
		int inst = 0, rob = 0, notPC = 0; long chords = 0, contra = 0, sound = 0, exact = 0, exactNotPC = 0, chordsNotPC = 0;
		long pairs = 0, sameT = 0, oppT = 0, decS = 0, decO = 0, wrong = 0, closed = 0, closedWrong = 0, prec = 0, precWrong = 0;
		for (int t = 0; t < 400000 && inst < (n <= 6 ? 300 : 100); ++t) {
			Matrix D(n, std::vector<long>(n, 0));
			for (int i = 0; i < n; ++i) for (int j = i + 1; j < n; ++j) D[i][j] = D[j][i] = std::uniform_int_distribution<int>(1, 4)(rng);
			std::set<Order> K; for (auto& o : all) if (bottleneckKalmanson(D, o)) K.insert(o);
			if (K.empty() || K.size() == all.size()) continue; // non trivial Kalmanson instances
			++inst;
			{ bool r = false; Order o(n); std::iota(o.begin(), o.end(), 0); do { r |= robinson(o, D); } while (!r && std::next_permutation(o.begin(), o.end())); rob += r; }
			bool pc = isArcFamilyFrontier(K, n, all); notPC += !pc;
			for (int p = 0; p < n; ++p) for (int q = p + 1; q < n; ++q) {
				++chords; chordsNotPC += !pc;
				// chord side relation by quadruples, closed by a union-find with parity
				std::vector<int> par(n), pty(n, 0); std::iota(par.begin(), par.end(), 0);
				std::function<std::pair<int,int>(int)> fd = [&](int x) -> std::pair<int,int> { if (par[x] == x) return {x, 0}; auto [r, s] = fd(par[x]); pty[x] ^= s; par[x] = r; return {r, pty[x]}; };
				bool bad = false;
				auto unite = [&](int x, int y, int rel) { auto [rx, sx] = fd(x); auto [ry, sy] = fd(y); if (rx == ry) { if ((sx ^ sy) != rel) bad = true; return; } par[ry] = rx; pty[ry] = sx ^ sy ^ rel; };
				std::vector<std::vector<int>> rel(n, std::vector<int>(n, -1)), before(n, std::vector<int>(n, -1));
				for (int x = 0; x < n; ++x) for (int y = x + 1; y < n; ++y) {
					if (x == p || x == q || y == p || y == q) continue;
					Side s = chordRelation(D, p, q, x, y);
					if (s == Side::Same) { rel[x][y] = 0; unite(x, y, 0); } else if (s == Side::Opposite) { rel[x][y] = 1; unite(x, y, 1); }
					Precedence r = chordPrecedence(D, p, q, x, y); // x before y if the crossing is {py, xq}
					if (r == Precedence::Before) before[x][y] = 1; else if (r == Precedence::After) before[x][y] = 0;
				}
				contra += bad;
				// ground truth over Kalmanson cyclic orders, and the chord S-node frontier
				for (int x = 0; x < n; ++x) for (int y = x + 1; y < n; ++y) {
					if (x == p || x == q || y == p || y == q) continue;
					++pairs; bool same = true, opp = true;
					for (auto& o : K) { std::vector<int> pos(n); for (int i = 0; i < n; ++i) pos[o[i]] = i;
						bool s = onArc(pos, n, p, q, x) == onArc(pos, n, p, q, y); same &= s; opp &= !s;
						if (s && before[x][y] >= 0) { ++prec; precWrong += (along(pos, n, p, q, x) < along(pos, n, p, q, y)) != (before[x][y] == 1); } }
					sameT += same; oppT += opp;
					if (rel[x][y] == 0) { ++decS; wrong += !same; }
					if (rel[x][y] == 1) { ++decO; wrong += !opp; }
					auto [rx, sx] = fd(x); auto [ry, sy] = fd(y);
					if (rx == ry) { ++closed; closedWrong += (sx == sy) ? !same : !opp; }
				}
				std::set<Order> F;
				for (auto& o : all) {
					std::vector<int> pos(n); for (int i = 0; i < n; ++i) pos[o[i]] = i; bool ok = true;
					for (int x = 0; x < n && ok; ++x) for (int y = x + 1; y < n && ok; ++y) {
						if (x == p || x == q || y == p || y == q) continue;
						bool s = onArc(pos, n, p, q, x) == onArc(pos, n, p, q, y);
						auto [rx, sx] = fd(x); auto [ry, sy] = fd(y);
						if (rx == ry && ((sx == sy) != s)) ok = false;
						if (s && before[x][y] >= 0 && ((along(pos, n, p, q, x) < along(pos, n, p, q, y)) != (before[x][y] == 1))) ok = false;
					}
					if (ok) F.insert(o);
				}
				bool snd = std::includes(F.begin(), F.end(), K.begin(), K.end());
				sound += snd; exact += F == K; exactNotPC += (!pc && F == K);
			}
		}
		std::cout << "n=" << n << ": " << inst << " Kalmanson instances (" << rob << " also Robinson), " << notPC << " not a PC-tree frontier\n"
				  << "   chord rule on (chord, pair): " << pairs << " pairs, always same " << sameT << ", always opposite " << oppT
				  << "; decided same " << decS << ", opposite " << decO << ", wrong " << wrong << "; closure decides " << closed << " (wrong " << closedWrong << ")"
				  << "; precedences checked " << prec << " wrong " << precWrong << "\n"
				  << "   chord S-node: " << chords << " chords, contradictions " << contra << ", contains all Kalmanson orders " << sound
				  << ", exactly them " << exact << "; on instances that are not a PC-tree frontier: exact " << exactNotPC << " / " << chordsNotPC << "\n";
	}
}
