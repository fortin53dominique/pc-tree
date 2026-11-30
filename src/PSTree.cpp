/** \file
 * \brief Implementation of the PSTree (see PSTree.h).
 */
#include <pctree/PCTree.h>
#include <pctree/PSTree.h>

#include <algorithm>
#include <cctype>
#include <tuple>
#include <functional>
#include <istream>
#include <numeric>
#include <set>
#include <sstream>

namespace pc_tree::ps {

namespace {
Side sideTest(Dist c, Dist a, Dist b) {
	if (a == MISSING || b == MISSING || c == MISSING) {
		return Side::Undecided;
	}
	Dist m = std::max(a, b);
	return c < m ? Side::Same : (c > m ? Side::Opposite : Side::Undecided);
}

std::string join(const std::vector<std::string>& v) {
	std::string s;
	for (size_t i = 0; i < v.size(); ++i) {
		s += (i ? "," : "") + v[i];
	}
	return s;
}
}

Side sideRelation(const Matrix& D, int p, int x, int y) {
	Side t1 = sideTest(D[x][y], D[x][p], D[p][y]);
	Side t2 = sideTest(D[y][x], D[y][p], D[p][x]);
	if (t1 == t2) {
		return t1;
	}
	if (t1 == Side::Undecided) {
		return t2;
	}
	if (t2 == Side::Undecided) {
		return t1;
	}
	return Side::Undecided;
}

namespace {
//! Bottleneck of the matching {ab, ce}, MISSING if an entry is missing.
Dist bottleneck(const Matrix& D, int a, int b, int c, int e) {
	return D[a][b] == MISSING || D[c][e] == MISSING ? MISSING : std::max(D[a][b], D[c][e]);
}
}

bool bottleneckKalmanson(const Matrix& D, const std::vector<int>& o) {
	size_t n = o.size();
	for (size_t a = 0; a < n; ++a) {
		for (size_t b = a + 1; b < n; ++b) {
			for (size_t c = b + 1; c < n; ++c) {
				for (size_t e = c + 1; e < n; ++e) {
					int i = o[a], j = o[b], k = o[c], l = o[e];
					Dist cross = bottleneck(D, i, k, j, l);
					if (cross == MISSING) {
						continue;
					}
					for (Dist other : {bottleneck(D, i, j, k, l), bottleneck(D, i, l, j, k)}) {
						if (other != MISSING && other > cross) {
							return false;
						}
					}
				}
			}
		}
	}
	return true;
}

Side chordRelation(const Matrix& D, int p, int q, int x, int y) {
	Dist a = bottleneck(D, p, q, x, y);
	if (a == MISSING) {
		return Side::Undecided;
	}
	Dist b1 = bottleneck(D, p, x, q, y), b2 = bottleneck(D, p, y, q, x);
	if ((b1 != MISSING && a < b1) || (b2 != MISSING && a < b2)) {
		return Side::Same;
	}
	if (b1 != MISSING && b2 != MISSING && a > b1 && a > b2) {
		return Side::Opposite;
	}
	return Side::Undecided;
}

Precedence chordPrecedence(const Matrix& D, int p, int q, int x, int y) {
	Dist u = bottleneck(D, p, y, x, q), v = bottleneck(D, p, x, y, q);
	if (u == MISSING || v == MISSING || u == v) {
		return Precedence::Undecided;
	}
	return u > v ? Precedence::Before : Precedence::After;
}

// --- PSNode ------------------------------------------------------------------

PSNode PSNode::makeLeaf(int x) {
	PSNode v;
	v.kind = Kind::Leaf;
	v.leaf = x;
	return v;
}

PSNode PSNode::make(Kind kind, std::vector<PSNode> children) {
	PSNode v;
	v.kind = kind;
	v.children = std::move(children);
	return v;
}

std::vector<int> PSNode::leaves() const {
	if (kind == Kind::Leaf) {
		return {leaf};
	}
	std::vector<int> out;
	for (const PSNode& c : children) {
		auto l = c.leaves();
		out.insert(out.end(), l.begin(), l.end());
	}
	for (const Elem& e : elems) {
		out.push_back(e.x);
	}
	return out;
}

int PSNode::count(Kind k) const {
	int c = kind == k;
	for (const PSNode& ch : children) {
		c += ch.count(k);
	}
	return c;
}

std::string PSNode::word(bool withLayers) const {
	switch (kind) {
	case Kind::Leaf:
		return std::to_string(leaf + 1);
	case Kind::C:
		if (children.size() != 2) {
			std::vector<std::string> a;
			for (const PSNode& c : children) {
				a.push_back(c.word(withLayers));
			}
			std::string f = join(a);
			std::reverse(a.begin(), a.end());
			return "C[" + std::min(f, join(a)) + "]";
		}
		[[fallthrough]]; // a C-node with two children has the orders of a P-node
	case Kind::P: {
		std::vector<std::string> a;
		for (const PSNode& c : children) {
			a.push_back(c.word(withLayers));
		}
		std::sort(a.begin(), a.end());
		return "(" + join(a) + ")";
	}
	case Kind::N: {
		std::vector<std::string> a;
		for (const PSNode& c : children) {
			a.push_back(c.word(withLayers));
		}
		std::sort(a.begin(), a.end());
		return "~X<" + join(a) + ">";
	}
	default: {
		std::map<int, std::vector<std::tuple<int, int, int>>> secs;
		for (const Elem& e : elems) {
			secs[e.sector].emplace_back(e.x, e.side, e.layer);
		}
		std::vector<std::string> strs;
		for (auto& [i, sec] : secs) {
			std::sort(sec.begin(), sec.end());
			int f = std::get<1>(sec.front());
			std::vector<std::string> es;
			for (auto [x, s, l] : sec) {
				es.push_back(std::to_string(x + 1) + ((s ^ f) == 0 ? "+" : "-")
						+ (withLayers ? "_" + std::to_string(l) : ""));
			}
			strs.push_back("{" + join(es) + "}");
		}
		std::sort(strs.begin(), strs.end());
		return "S{" + children.front().word(withLayers) + ";" + join(strs) + "}";
	}
	}
}

namespace {
//! Recursive descent reader of PSTree words.
class WordReader {
public:
	explicit WordReader(const std::string& w) : m_w(w) { }

	PSNode read() {
		PSNode v = tree();
		skip();
		if (m_i != m_w.size()) {
			fail("end of word expected");
		}
		return v;
	}

private:
	[[noreturn]] void fail(const std::string& what) const {
		throw std::invalid_argument("PSTree word, position " + std::to_string(m_i) + ": " + what);
	}
	void skip() {
		while (m_i < m_w.size() && std::isspace(static_cast<unsigned char>(m_w[m_i]))) {
			++m_i;
		}
	}
	char peek() {
		skip();
		return m_i < m_w.size() ? m_w[m_i] : '\0';
	}
	void expect(char c) {
		if (peek() != c) {
			fail(std::string("'") + c + "' expected");
		}
		++m_i;
	}
	int number() {
		skip();
		size_t j = m_i;
		while (m_i < m_w.size() && std::isdigit(static_cast<unsigned char>(m_w[m_i]))) {
			++m_i;
		}
		if (j == m_i) {
			fail("number expected");
		}
		return std::stoi(m_w.substr(j, m_i - j));
	}
	int label() {
		int x = number();
		if (x < 1) {
			fail("labels start at 1");
		}
		if (!m_seen.insert(x).second) {
			fail("label " + std::to_string(x) + " occurs twice");
		}
		return x - 1;
	}
	PSNode tree() {
		char c = peek();
		if (std::isdigit(static_cast<unsigned char>(c))) {
			return PSNode::makeLeaf(label());
		}
		if (c == '~' || c == '!') { // optional prefix ~X< (or !X<): not cross
			++m_i;
			if (peek() != 'X') {
				fail("'X' expected after " + std::string(1, c));
			}
			++m_i;
			if (peek() != '<') {
				fail("'<' expected after " + std::string(1, c) + "X");
			}
			c = '<';
		}
		if (c == '<') {
			++m_i;
			std::vector<PSNode> ch {tree()};
			while (peek() == ',') {
				++m_i;
				ch.push_back(tree());
			}
			expect('>');
			if (ch.size() == 1) {
				return ch.front();
			}
			return PSNode::make(PSNode::Kind::N, std::move(ch));
		}
		if (c == 'S' || c == 'C' || c == 'P') { // optional prefixes S{, C[, P(
			char open = c == 'S' ? '{' : (c == 'C' ? '[' : '(');
			++m_i;
			c = peek();
			if (c != open) {
				fail(std::string("'") + open + "' expected after " + (open == '{' ? "S" : open == '[' ? "C" : "P"));
			}
		}
		if (c == '(' || c == '[') {
			++m_i;
			std::vector<PSNode> ch {tree()};
			while (peek() == ',') {
				++m_i;
				ch.push_back(tree());
			}
			expect(c == '(' ? ')' : ']');
			if (ch.size() == 1) {
				return ch.front();
			}
			return PSNode::make(c == '(' ? PSNode::Kind::P : PSNode::Kind::C, std::move(ch));
		}
		if (c == '{') {
			++m_i;
			PSNode v;
			v.kind = PSNode::Kind::S;
			v.children.push_back(tree());
			expect(';');
			int sector = 0;
			do {
				if (sector > 0) {
					++m_i; // ','
				}
				expect('{');
				do {
					if (peek() == ',') {
						++m_i;
					}
					PSNode::Elem e {label(), sector, 0, 0};
					char sign = peek();
					if (sign != '+' && sign != '-') {
						fail("parity + or - expected");
					}
					++m_i;
					e.side = sign == '+' ? 0 : 1;
					bool layered = false;
					if (peek() == '_') {
						++m_i;
						e.layer = number();
						layered = true;
					}
					v.elems.push_back(e);
					m_layered.push_back(layered);
				} while (peek() == ',');
				expect('}');
				++sector;
			} while (peek() == ',');
			expect('}');
			return v;
		}
		fail("label, '(', '[', '{' or '<' expected");
	}

	const std::string& m_w;
	size_t m_i = 0;
	std::set<int> m_seen;

public:
	std::vector<bool> m_layered; //!< for each element read, in order, whether it had a layer
};

void assignLayers(PSNode& v, const PSTree& T, const std::vector<bool>& layered, size_t& k) {
	for (PSNode& c : v.children) {
		assignLayers(c, T, layered, k);
	}
	for (auto& e : v.elems) {
		if (!layered[k++]) {
			e.layer = T.layer(e.x);
		}
	}
}

}

PSNode parsePSTree(const std::string& word) {
	WordReader r(word);
	return r.read();
}

PSNode parsePSTree(const std::string& word, const Matrix& D, int p) {
	WordReader r(word);
	PSNode v = r.read();
	PSTree T(D, p);
	size_t k = 0;
	assignLayers(v, T, r.m_layered, k);
	return v;
}

// --- PSTree ------------------------------------------------------------------

PSTree::PSTree(const Matrix& D, int p)
	: m_D(D), m_p(p), m_n(static_cast<int>(D.size())), m_parent(m_n), m_parity(m_n, 0),
	  m_layer(m_n, 0) {
	std::iota(m_parent.begin(), m_parent.end(), 0);
	m_Dt.assign(m_n, std::vector<Dist>(m_n));
	for (int i = 0; i < m_n; ++i) {
		for (int j = 0; j < m_n; ++j) {
			m_Dt[i][j] = D[j][i];
		}
	}
	// layers: ranks of (d(p,x), d(x,p)) in lexicographic order; both entries do not decrease
	// away from p on each side of a compatible order (only d(p,x) if column p is incomplete)
	m_columnP = true;
	for (int x = 0; x < m_n; ++x) {
		if (x != p && D[x][p] == MISSING) {
			m_columnP = false;
		}
	}
	auto key = [&](int x) { return std::make_pair(D[p][x], m_columnP ? D[x][p] : Dist(0)); };
	std::vector<std::pair<Dist, Dist>> vals;
	for (int x = 0; x < m_n; ++x) {
		if (x != p) {
			vals.push_back(key(x));
		}
	}
	std::sort(vals.begin(), vals.end());
	vals.erase(std::unique(vals.begin(), vals.end()), vals.end());
	for (int x = 0; x < m_n; ++x) {
		if (x != p) {
			m_layer[x] = static_cast<int>(std::lower_bound(vals.begin(), vals.end(), key(x)) - vals.begin());
		}
	}
}

std::pair<int, int> PSTree::find(int x) {
	if (m_parent[x] == x) {
		return {x, 0};
	}
	auto [r, s] = find(m_parent[x]);
	m_parity[x] ^= s;
	m_parent[x] = r;
	return {r, m_parity[x]};
}

bool PSTree::unite(int x, int y, int rel) {
	auto [rx, sx] = find(x);
	auto [ry, sy] = find(y);
	if (rx == ry) {
		return (sx ^ sy) == rel;
	}
	m_parent[ry] = rx;
	m_parity[ry] = sx ^ sy ^ rel;
	return true;
}

bool PSTree::insertRow(int q) {
	if (q == m_p) {
		return !m_contradiction;
	}
	for (int x = 0; x < m_n; ++x) {
		if (x == m_p || x == q) {
			continue;
		}
		Side t = sideRelation(m_D, m_p, q, x);
		if (t == Side::Undecided && m_columnP) {
			// on one side, d(p,.) and d(.,p) both do not decrease away from p
			Dist oq = m_D[m_p][q], ox = m_D[m_p][x], iq = m_D[q][m_p], ix = m_D[x][m_p];
			if ((oq < ox && iq > ix) || (oq > ox && iq < ix)) {
				t = Side::Opposite;
			}
		}
		if (t != Side::Undecided && !unite(q, x, t == Side::Same ? 0 : 1)) {
			m_contradiction = true;
		}
	}
	return !m_contradiction;
}

bool PSTree::insertAllRows() {
	for (int q = 0; q < m_n; ++q) {
		insertRow(q);
	}
	return !m_contradiction;
}

std::vector<int> PSTree::completeRows() const {
	std::vector<int> rows;
	for (int q = 0; q < m_n; ++q) {
		if (std::none_of(m_D[q].begin(), m_D[q].end(), [](Dist d) { return d == MISSING; })) {
			rows.push_back(q);
		}
	}
	return rows;
}

std::vector<std::vector<int>> PSTree::balls() const {
	// out-balls of the complete rows of D, in-balls (out-balls of the transpose) of its complete columns
	std::set<std::vector<int>> out;
	for (const Matrix* M : std::initializer_list<const Matrix*> {&m_D, &m_Dt}) {
		for (int q = 0; q < m_n; ++q) {
			if (std::count((*M)[q].begin(), (*M)[q].end(), MISSING)) {
				continue;
			}
			for (Dist r : (*M)[q]) {
				std::vector<int> B;
				for (int x = 0; x < m_n; ++x) {
					if ((*M)[q][x] <= r) {
						B.push_back(x);
					}
				}
				out.insert(B);
			}
		}
	}
	return {out.begin(), out.end()};
}

int PSTree::inferLocal(bool incomplete) {
	int merges = 0;
	auto tie = [&](int x, int y, int rel) {
		bool distinct = find(x).first != find(y).first;
		if (!unite(x, y, rel)) {
			m_contradiction = true;
		}
		merges += distinct;
	};
	// out-balls (rows of D) and in-balls (rows of its transpose)
	for (const Matrix* Mp : std::initializer_list<const Matrix*> {&m_D, &m_Dt}) {
	const Matrix& M = *Mp;
	for (int q = 0; q < m_n; ++q) {
		if (!incomplete && std::count(M[q].begin(), M[q].end(), MISSING)) {
			continue;
		}
		std::vector<int> K; // known entries of row q of M
		std::set<Dist> radii;
		for (int z = 0; z < m_n; ++z) {
			if (M[q][z] != MISSING) {
				K.push_back(z);
				radii.insert(M[q][z]);
			}
		}
		if (M[q][m_p] == MISSING) {
			continue; // the templates need p among the known entries
		}
		for (Dist r : radii) {
			std::vector<bool> in(m_n, false);
			std::vector<int> X;
			size_t size = 0;
			for (int z : K) {
				if (M[q][z] != MISSING && M[q][z] <= r) {
					in[z] = true;
					++size;
					if (z != m_p) {
						X.push_back(z);
					}
				}
			}
			if (X.empty() || size == K.size()) {
				continue;
			}
			if (!in[m_p]) { // template A
				int lo = m_layer[X.front()], hi = lo;
				for (int x : X) {
					lo = std::min(lo, m_layer[x]);
					hi = std::max(hi, m_layer[x]);
				}
				for (size_t i = 1; i < X.size(); ++i) {
					tie(X.front(), X[i], 0);
				}
				for (int y : K) {
					if (y != m_p && !in[y] && lo < m_layer[y] && m_layer[y] < hi) {
						tie(X.front(), y, 1);
					}
				}
			} else { // template B
				// x in B and y outside B with layer(y) < layer(x) are on opposite sides. These
				// constraints generate the same sectors as the following O(n) ones, with x* of
				// largest layer in B and y* of smallest layer outside B: since
				// layer(y*) <= layer(y) < layer(x) <= layer(x*), x is opposite y*, y* opposite
				// x* and y opposite x*, hence x opposite y.
				int xs = X.front(), ys = -1;
				for (int x : X) {
					if (m_layer[x] > m_layer[xs]) {
						xs = x;
					}
				}
				for (int y : K) {
					if (y != m_p && !in[y] && (ys < 0 || m_layer[y] < m_layer[ys])) {
						ys = y;
					}
				}
				if (ys >= 0) {
					for (int y : K) {
						if (y != m_p && !in[y] && m_layer[y] < m_layer[xs]) {
							tie(xs, y, 1);
						}
					}
					for (int x : X) {
						if (m_layer[x] > m_layer[ys]) {
							tie(ys, x, 1);
						}
					}
				}
			}
		}
	}
	}
	return merges;
}

std::vector<std::vector<std::pair<int, int>>> PSTree::sectors() {
	std::map<int, int> index;
	std::vector<Sector> secs;
	for (int x = 0; x < m_n; ++x) {
		if (x == m_p) {
			continue;
		}
		auto [r, s] = find(x);
		auto it = index.find(r);
		if (it == index.end()) {
			it = index.emplace(r, static_cast<int>(secs.size())).first;
			secs.emplace_back();
		}
		secs[it->second].emplace_back(x, s);
	}
	return secs;
}

PSNode PSTree::normalize(bool templates, bool blockRows, bool exclusion) {
	m_blockRows = blockRows;
	m_exclusion = exclusion;
	return buildClusters(PSNode::makeLeaf(m_p), sectors(), templates);
}

std::vector<std::vector<int>> PSTree::ballsOn(const std::vector<int>& S) const {
	// out-balls (D) and in-balls (transpose) of the rows complete, or known on S, restricted to S
	std::set<std::vector<int>> out;
	for (const Matrix* Mp : std::initializer_list<const Matrix*> {&m_D, &m_Dt}) {
		const Matrix& M = *Mp;
		for (int q = 0; q < m_n; ++q) {
			bool use = m_blockRows
					? std::none_of(S.begin(), S.end(), [&](int z) { return M[q][z] == MISSING; })
					: !std::count(M[q].begin(), M[q].end(), MISSING);
			if (!use) {
				continue;
			}
			for (int c : S) {
				std::vector<int> B;
				for (int z : S) {
					if (M[q][z] <= M[q][c]) {
						B.push_back(z);
					}
				}
				std::sort(B.begin(), B.end());
				out.insert(B);
			}
		}
	}
	return {out.begin(), out.end()};
}

PSNode PSTree::buildClusters(PSNode inner, std::vector<Sector> secs, bool templates) {
	auto span = [&](const Sector& sec) {
		int lo = m_layer[sec.front().first], hi = lo;
		for (auto [x, s] : sec) {
			lo = std::min(lo, m_layer[x]);
			hi = std::max(hi, m_layer[x]);
		}
		return std::make_pair(lo, hi);
	};
	std::stable_sort(secs.begin(), secs.end(),
			[&](const Sector& a, const Sector& b) { return span(a) < span(b); });
	std::vector<std::vector<Sector>> clusters;
	int hi = -1;
	for (const Sector& sec : secs) {
		auto [lo, h] = span(sec);
		if (clusters.empty() || lo > hi) {
			clusters.push_back({sec});
			hi = h;
		} else {
			clusters.back().push_back(sec);
			hi = std::max(hi, h);
		}
	}
	for (auto& cl : clusters) {
		inner = buildCluster(std::move(inner), std::move(cl), templates);
	}
	return inner;
}

PSNode PSTree::buildCluster(PSNode inner, std::vector<Sector> cl, bool templates) {
	using K = PSNode::Kind;
	if (cl.size() == 1) { // N1
		const Sector& sec = cl.front();
		std::set<int> ls;
		for (auto [x, s] : sec) {
			ls.insert(m_layer[x]);
		}
		auto group = [&](int side, int layer) {
			std::vector<PSNode> g;
			for (auto [x, s] : sec) {
				if (s == side && m_layer[x] == layer) {
					g.push_back(PSNode::makeLeaf(x));
				}
			}
			return g;
		};
		auto mk = [](std::vector<PSNode> g) {
			return g.size() == 1 ? g.front() : PSNode::make(K::P, std::move(g));
		};
		std::vector<PSNode> ch;
		for (auto it = ls.rbegin(); it != ls.rend(); ++it) {
			auto g = group(1, *it);
			if (!g.empty()) {
				ch.push_back(mk(std::move(g)));
			}
		}
		ch.push_back(std::move(inner));
		for (int l : ls) {
			auto g = group(0, l);
			if (!g.empty()) {
				ch.push_back(mk(std::move(g)));
			}
		}
		return PSNode::make(K::C, std::move(ch));
	}
	bool singletons = std::all_of(cl.begin(), cl.end(), [](const Sector& s) { return s.size() == 1; });
	if (singletons) {
		std::set<int> ls;
		for (const Sector& s : cl) {
			ls.insert(m_layer[s.front().first]);
		}
		if (ls.size() == 1) { // N2
			std::vector<PSNode> ch {std::move(inner)};
			for (const Sector& s : cl) {
				ch.push_back(PSNode::makeLeaf(s.front().first));
			}
			return PSNode::make(K::P, std::move(ch));
		}
	}
	PSNode v;
	v.kind = K::S;
	v.children.push_back(inner);
	for (size_t i = 0; i < cl.size(); ++i) {
		for (auto [x, s] : cl[i]) {
			v.elems.push_back({x, static_cast<int>(i), s, m_layer[x]});
		}
	}
	if (!templates) {
		return v; // N3
	}
	// consecutivity implied by the balls restricted to the leaves of the S-node
	std::vector<int> Lv = v.leaves(), I = inner.leaves();
	std::vector<bool> inLv(m_n, false);
	for (int x : Lv) {
		inLv[x] = true;
	}
	std::vector<std::vector<int>> sets = ballsOn(Lv);
	auto consecutive = [&](const std::vector<int>& X) {
		return (m_exclusion && forcedConsecutive(X, Lv)) || implied(Lv, sets, X);
	};
	// N7: a cluster in a single layer whose sectors of several elements are each
	// on one side and consecutive is a P-node of the inner block, the one-element
	// sectors and a PQ-subtree per such sector.
	{
		std::set<int> ls;
		bool ok = true;
		for (const Sector& sec : cl) {
			std::set<int> sides;
			std::vector<int> X;
			for (auto [x, s] : sec) {
				ls.insert(m_layer[x]);
				sides.insert(s);
				X.push_back(x);
			}
			if (sec.size() > 1 && (sides.size() > 1 || !consecutive(X))) {
				ok = false;
			}
		}
		if (ok && ls.size() == 1) {
			std::vector<PSNode> ch {inner};
			for (const Sector& sec : cl) {
				std::vector<int> X;
				for (auto [x, s] : sec) {
					X.push_back(x);
				}
				std::sort(X.begin(), X.end());
				ch.push_back(X.size() == 1 ? PSNode::makeLeaf(X.front()) : blockSubtree(X));
			}
			return PSNode::make(K::P, std::move(ch));
		}
	}
	std::vector<size_t> singles;
	for (size_t i = 0; i < cl.size(); ++i) {
		if (cl[i].size() == 1) {
			singles.push_back(i);
		}
	}
	std::sort(singles.begin(), singles.end(),
			[&](size_t a, size_t b) { return cl[a].front().first < cl[b].front().first; });
	auto rest = [&](size_t i) {
		std::vector<Sector> r;
		for (size_t j = 0; j < cl.size(); ++j) {
			if (j != i) {
				r.push_back(cl[j]);
			}
		}
		return r;
	};
	for (size_t i : singles) { // N5
		int y = cl[i].front().first;
		std::vector<int> X = I;
		X.push_back(y);
		if (consecutive(X)) {
			PSNode joined = PSNode::make(K::P, {inner, PSNode::makeLeaf(y)});
			return buildClusters(std::move(joined), rest(i), templates);
		}
	}
	for (size_t i : singles) { // N6
		int y = cl[i].front().first;
		std::vector<int> X;
		for (int x : Lv) {
			if (x != y) {
				X.push_back(x);
			}
		}
		if (consecutive(X)) {
			return PSNode::make(K::P, {buildClusters(inner, rest(i), templates), PSNode::makeLeaf(y)});
		}
	}
	// N5 and N6 for blocks: a sector X of several elements. If I + X is consecutive, nothing
	// else lies between I and X, whose elements are on their sides by layer away from I: the
	// C-node of N1 around I. If the leaves but X are consecutive, X surrounds the rest in the
	// same way: the C-node of N1 around the rest. A sector on one side in a single layer keeps
	// the PQ-subtree of its balls instead.
	std::vector<std::pair<int, size_t>> blocks;
	for (size_t i = 0; i < cl.size(); ++i) {
		if (cl[i].size() >= 2) {
			int m = cl[i].front().first;
			for (auto [x, s] : cl[i]) {
				m = std::min(m, x);
			}
			blocks.emplace_back(m, i);
		}
	}
	std::sort(blocks.begin(), blocks.end());
	auto members = [&](size_t i) {
		std::vector<int> X;
		for (auto [x, s] : cl[i]) {
			X.push_back(x);
		}
		std::sort(X.begin(), X.end());
		return X;
	};
	auto flat = [&](size_t i) { // one side and one layer
		std::set<int> sides, ls;
		for (auto [x, s] : cl[i]) {
			sides.insert(s);
			ls.insert(m_layer[x]);
		}
		return sides.size() == 1 && ls.size() == 1;
	};
	auto around = [&](PSNode center, size_t i) { // the block X placed around center
		if (flat(i)) {
			return PSNode::make(K::P, {std::move(center), blockSubtree(members(i))});
		}
		return buildCluster(std::move(center), {cl[i]}, false); // N1
	};
	for (auto [m, i] : blocks) { // N5 for a block
		std::vector<int> X = members(i), Y = I;
		Y.insert(Y.end(), X.begin(), X.end());
		if (consecutive(Y)) {
			return buildClusters(around(inner, i), rest(i), templates);
		}
	}
	for (auto [m, i] : blocks) { // N6 for a block
		std::vector<int> X = members(i), Y;
		for (int x : Lv) {
			if (!std::binary_search(X.begin(), X.end(), x)) {
				Y.push_back(x);
			}
		}
		if (consecutive(Y)) {
			return around(buildClusters(inner, rest(i), templates), i);
		}
	}
	return v; // N3
}

namespace {
//! Subtree of a PC-tree rooted at u (children in their order for a C-node).
PSNode convert(PCNode* u, const std::map<PCNode*, int>& elemOf) {
	if (u->isLeaf()) {
		return PSNode::makeLeaf(elemOf.at(u));
	}
	std::vector<PSNode> ch;
	for (PCNode* c : u->children()) {
		ch.push_back(convert(c, elemOf));
	}
	return PSNode::make(u->getNodeType() == PCNodeType::CNode ? PSNode::Kind::C : PSNode::Kind::P,
			std::move(ch));
}
}

PSNode PSTree::blockSubtree(const std::vector<int>& X) const {
	std::set<std::vector<int>> sets;
	for (const auto& B : ballsOn(X)) {
		sets.insert(B);
	}
	if (m_exclusion) {
		// balls of every row restricted to its known entries in X, kept when the
		// exclusion certificate makes them consecutive within X (X is consecutive)
		for (const Matrix* Mp : std::initializer_list<const Matrix*> {&m_D, &m_Dt}) {
			const Matrix& M = *Mp;
			for (int q = 0; q < m_n; ++q) {
				for (int c : X) {
					if (M[q][c] == MISSING) {
						continue;
					}
					std::vector<int> B;
					for (int z : X) {
						if (M[q][z] != MISSING && M[q][z] <= M[q][c]) {
							B.push_back(z);
						}
					}
					if (B.size() >= 2 && B.size() < X.size() && !sets.count(B) && forcedConsecutive(B, X)) {
						sets.insert(B);
					}
				}
			}
		}
	}
	return pcTreeOf(X, {sets.begin(), sets.end()});
}

bool PSTree::forcedConsecutive(const std::vector<int>& X, const std::vector<int>& L) const {
	std::vector<bool> inX(m_n, false);
	for (int x : X) {
		inX[x] = true;
	}
	return std::all_of(L.begin(), L.end(), [&](int y) { return inX[y] || excluded(m_D, X, y); });
}

PSNode PSTree::refine(const PSNode& v) const {
	if (v.kind == PSNode::Kind::Leaf) {
		return v;
	}
	if (v.count(PSNode::Kind::S) > 0) { // refine below: the inner block of an S-node, children
		PSNode w = v;
		for (PSNode& c : w.children) {
			c = refine(c);
		}
		return w;
	}
	std::vector<std::vector<int>> sets;
	std::function<void(const PSNode&)> collect = [&](const PSNode& u) {
		if (u.kind == PSNode::Kind::Leaf) {
			return;
		}
		sets.push_back(u.leaves());
		if (u.kind == PSNode::Kind::C) {
			for (size_t i = 0; i + 1 < u.children.size(); ++i) {
				std::vector<int> pair = u.children[i].leaves();
				auto b = u.children[i + 1].leaves();
				pair.insert(pair.end(), b.begin(), b.end());
				sets.push_back(pair);
			}
		}
		for (const PSNode& c : u.children) {
			collect(c);
		}
	};
	collect(v);
	std::vector<int> L = v.leaves();
	std::sort(L.begin(), L.end());
	for (auto& B : ballsOn(L)) {
		sets.push_back(B);
	}
	return pcTreeOf(L, sets);
}

bool PSTree::implied(const std::vector<int>& leaves, const std::vector<std::vector<int>>& sets,
		const std::vector<int>& X) const {
	// Linear orders of the leaves = cyclic orders of the leaves plus a dummy leaf.
	auto uid = [&](const std::vector<int>* extra, bool& ok) {
		std::vector<PCNode*> added;
		PCTree tree(static_cast<int>(leaves.size()) + 1, &added);
		std::map<int, PCNode*> leafOf;
		for (size_t i = 0; i < leaves.size(); ++i) {
			leafOf[leaves[i]] = added[i];
		}
		auto restrict = [&](const std::vector<int>& S) {
			std::vector<PCNode*> L;
			for (int x : S) {
				L.push_back(leafOf.at(x));
			}
			return L;
		};
		ok = true;
		for (const auto& S : sets) {
			if (S.size() >= 2 && S.size() < leaves.size() && !tree.makeConsecutive(restrict(S))) {
				ok = false;
			}
		}
		if (extra && !tree.makeConsecutive(restrict(*extra))) {
			ok = false;
		}
		return tree.uniqueID(uid_utils::leafToID);
	};
	bool ok1, ok2;
	std::string before = uid(nullptr, ok1);
	std::string after = uid(&X, ok2);
	return ok1 && ok2 && before == after;
}

bool PSTree::admits(const PSNode& root, const std::vector<int>& order) const {
	using K = PSNode::Kind;
	if (static_cast<int>(order.size()) != m_n) {
		return false;
	}
	std::vector<int> pos(m_n, -1);
	for (int i = 0; i < m_n; ++i) {
		if (order[i] < 0 || order[i] >= m_n || pos[order[i]] != -1) {
			return false;
		}
		pos[order[i]] = i;
	}
	// span of the leaves of a node, or (-1, -1) if they are not consecutive
	auto span = [&](const PSNode& v) {
		auto L = v.leaves();
		int lo = m_n, hi = -1;
		for (int x : L) {
			lo = std::min(lo, pos[x]);
			hi = std::max(hi, pos[x]);
		}
		return hi - lo + 1 == static_cast<int>(L.size()) ? std::make_pair(lo, hi)
														 : std::make_pair(-1, -1);
	};
	std::function<bool(const PSNode&)> check = [&](const PSNode& v) {
		if (v.kind == K::Leaf) {
			return true;
		}
		if (span(v).first < 0) {
			return false;
		}
		std::vector<int> starts;
		for (const PSNode& c : v.children) {
			auto sp = span(c);
			if (sp.first < 0 || !check(c)) {
				return false;
			}
			starts.push_back(sp.first);
		}
		if (v.kind == K::C) {
			bool inc = std::is_sorted(starts.begin(), starts.end());
			bool dec = std::is_sorted(starts.rbegin(), starts.rend());
			return inc || dec;
		}
		if (v.kind == K::S) {
			auto [lo, hi] = span(v.children.front());
			std::map<int, int> orient; // sector -> orientation
			std::vector<std::pair<int, int>> left, right; // (distance to the inner block, layer)
			for (const auto& e : v.elems) {
				int side = pos[e.x] > hi ? 0 : 1;
				auto [it, fresh] = orient.emplace(e.sector, side ^ e.side);
				if (!fresh && it->second != (side ^ e.side)) {
					return false;
				}
				(side == 0 ? right : left)
						.emplace_back(side == 0 ? pos[e.x] - hi : lo - pos[e.x], e.layer);
			}
			for (auto* sd : {&left, &right}) {
				std::sort(sd->begin(), sd->end());
				for (size_t i = 1; i < sd->size(); ++i) {
					if ((*sd)[i].second < (*sd)[i - 1].second) {
						return false;
					}
				}
			}
		}
		return true;
	};
	return check(root);
}

int sElements(const PSNode& v) {
	int c = v.kind == PSNode::Kind::S ? static_cast<int>(v.elems.size()) : 0;
	for (const PSNode& ch : v.children) {
		c += sElements(ch);
	}
	return c;
}

namespace {
PSNode relabel(const PSNode& v, const std::vector<int>& lab) {
	PSNode w = v;
	if (w.kind == PSNode::Kind::Leaf) {
		w.leaf = lab[w.leaf];
	}
	for (PSNode& c : w.children) {
		c = relabel(c, lab);
	}
	for (auto& e : w.elems) {
		e.x = lab[e.x];
	}
	return w;
}
}

PSNode recurse(const Matrix& D, int p, const PSNode& v, RecursivePivot pivot, int depth,
		bool exclusion) {
	PSNode w = v;
	for (PSNode& c : w.children) {
		c = recurse(D, p, c, pivot, depth, exclusion);
	}
	if (w.kind != PSNode::Kind::S || depth <= 0) {
		return w;
	}
	std::vector<int> L = w.leaves();
	std::sort(L.begin(), L.end());
	std::vector<int> cand;
	for (int q : L) {
		if (q != p && std::none_of(L.begin(), L.end(), [&](int z) { return D[q][z] == MISSING; })) {
			cand.push_back(q);
		}
	}
	if (cand.empty()) {
		return w;
	}
	int best = cand.front();
	if (pivot != RecursivePivot::Complete) {
		bool found = false;
		if (pivot == RecursivePivot::End) { // an end certified by the exclusion certificate
			PSTree outer(D, p);
			for (int q : cand) {
				std::vector<int> rest;
				for (int z : L) {
					if (z != q) {
						rest.push_back(z);
					}
				}
				if (outer.forcedConsecutive(rest, L)) {
					best = q;
					found = true;
					break;
				}
			}
		}
		if (!found) { // corner: largest value on the block
			Dist bestMax = -1;
			for (int q : cand) {
				Dist mx = 0;
				for (int z : L) {
					mx = std::max(mx, D[q][z]);
				}
				if (mx > bestMax) {
					best = q;
					bestMax = mx;
				}
			}
		}
	}
	size_t m = L.size();
	Matrix sub(m, std::vector<Dist>(m));
	int pl = 0;
	for (size_t i = 0; i < m; ++i) {
		if (L[i] == best) {
			pl = static_cast<int>(i);
		}
		for (size_t j = 0; j < m; ++j) {
			sub[i][j] = D[L[i]][L[j]];
		}
	}
	PSTree T(sub, pl);
	T.insertAllRows();
	T.inferLocal(true);
	PSNode u = recurse(sub, pl, T.normalize(true, true, exclusion), pivot, depth - 1, exclusion);
	return sElements(u) < sElements(w) ? relabel(u, L) : w;
}

bool excluded(const Matrix& D, const std::vector<int>& X, int y) {
	if (X.size() <= 1) {
		return true;
	}
	auto larger = [](Dist a, Dist ab) { return a != MISSING && a > ab; };
	std::vector<int> parent(X.size());
	std::iota(parent.begin(), parent.end(), 0);
	std::function<int(int)> root = [&](int i) { return parent[i] == i ? i : parent[i] = root(parent[i]); };
	size_t comps = X.size();
	for (size_t i = 0; i < X.size() && comps > 1; ++i) {
		for (size_t j = i + 1; j < X.size() && comps > 1; ++j) {
			// y between a and b: d(a,b) >= d(a,y), d(y,b) and d(b,a) >= d(b,y), d(y,a), whatever
			// the orientation of a and b
			int a = X[i], b = X[j];
			Dist ab = D[a][b], ba = D[b][a];
			bool excl = (ab != MISSING && (larger(D[a][y], ab) || larger(D[y][b], ab)))
					|| (ba != MISSING && (larger(D[b][y], ba) || larger(D[y][a], ba)));
			if (!excl) {
				continue;
			}
			int ri = root(static_cast<int>(i)), rj = root(static_cast<int>(j));
			if (ri != rj) {
				parent[ri] = rj;
				--comps;
			}
		}
	}
	return comps == 1;
}

PSNode pcTreeOf(const std::vector<int>& elems, const std::vector<std::vector<int>>& sets) {
	if (elems.size() == 1) {
		return PSNode::makeLeaf(elems.front());
	}
	std::vector<PCNode*> added;
	PCTree tree(static_cast<int>(elems.size()) + 1, &added);
	PCNode* dummy = added.back();
	std::map<int, PCNode*> leafOf;
	std::map<PCNode*, int> elemOf;
	for (size_t i = 0; i < elems.size(); ++i) {
		leafOf[elems[i]] = added[i];
		elemOf[added[i]] = elems[i];
	}
	for (const auto& B : sets) {
		std::vector<PCNode*> L;
		for (int x : B) {
			auto it = leafOf.find(x);
			if (it != leafOf.end()) {
				L.push_back(it->second);
			}
		}
		if (L.size() >= 2 && L.size() < elems.size()) {
			tree.makeConsecutive(L); // false (left unchanged) only if D is not Robinson
		}
	}
	// root at the neighbour of the dummy leaf; the linear order starts after the dummy
	PCNode* root = dummy->getParent();
	tree.changeRoot(root);
	std::vector<PCNode*> kids(root->children().begin(), root->children().end());
	std::rotate(kids.begin(), std::find(kids.begin(), kids.end(), dummy), kids.end());
	kids.erase(kids.begin());
	std::vector<PSNode> ch;
	for (PCNode* c : kids) {
		ch.push_back(convert(c, elemOf));
	}
	if (ch.size() == 1) {
		return ch.front();
	}
	return PSNode::make(root->getNodeType() == PCNodeType::CNode ? PSNode::Kind::C : PSNode::Kind::P,
			std::move(ch));
}

PSNode restrictInsert(const Matrix& D, int p, size_t maxInsertBlock) {
	int n = static_cast<int>(D.size());
	std::vector<int> K {p}, M;
	for (int x = 0; x < n; ++x) {
		if (x != p) {
			(D[p][x] == MISSING || D[x][p] == MISSING ? M : K).push_back(x);
		}
	}
	std::sort(K.begin(), K.end());
	size_t k = K.size();
	Matrix sub(k, std::vector<Dist>(k));
	int pl = 0;
	for (size_t i = 0; i < k; ++i) {
		if (K[i] == p) {
			pl = static_cast<int>(i);
		}
		for (size_t j = 0; j < k; ++j) {
			sub[i][j] = D[K[i]][K[j]];
		}
	}
	PSTree T(sub, pl);
	T.insertAllRows();
	T.inferLocal(true);
	PSNode v = T.normalize(true, true, true);
	if (M.empty()) {
		return relabel(v, K);
	}
	// consecutive sets of the restricted tree (labels of D)
	std::vector<std::vector<int>> cands;
	std::function<void(const PSNode&)> collect = [&](const PSNode& u) {
		if (u.kind == PSNode::Kind::Leaf) {
			return;
		}
		std::vector<int> L;
		for (int x : u.leaves()) {
			L.push_back(K[x]);
		}
		cands.push_back(L);
		if (u.kind == PSNode::Kind::C) {
			for (size_t i = 0; i + 1 < u.children.size(); ++i) {
				std::vector<int> pair;
				for (size_t j = i; j <= i + 1; ++j) {
					for (int x : u.children[j].leaves()) {
						pair.push_back(K[x]);
					}
				}
				cands.push_back(pair);
			}
		}
		for (const PSNode& c : u.children) {
			collect(c);
		}
	};
	collect(v);
	// X stays consecutive when every m of M is excluded from it; otherwise X + S,
	// S the elements of M not excluded from X (inserted all at once), is
	// consecutive when every other element is excluded from it (X is consecutive
	// among K, so an element of K could only separate S from X).
	std::vector<std::vector<int>> kept;
	std::set<std::vector<int>> seen;
	for (auto X : cands) {
		std::sort(X.begin(), X.end());
		if (!seen.insert(X).second) {
			continue;
		}
		std::vector<int> in;
		for (int m : M) {
			if (!excluded(D, X, m)) {
				in.push_back(m);
			}
		}
		if (in.empty()) {
			kept.push_back(X);
			continue;
		}
		if (X.size() > maxInsertBlock) {
			continue;
		}
		std::vector<int> Y = X; // X with every element of M that is not excluded from it
		Y.insert(Y.end(), in.begin(), in.end());
		std::vector<bool> inY(n, false);
		for (int y : Y) {
			inY[y] = true;
		}
		bool ok = true;
		for (int y = 0; y < n && ok; ++y) {
			ok = inY[y] || excluded(D, Y, y);
		}
		if (ok) {
			kept.push_back(Y);
		}
	}
	std::vector<int> all(n);
	std::iota(all.begin(), all.end(), 0);
	return pcTreeOf(all, kept);
}

int mostCompleteRow(const Matrix& D) {
	int best = 0;
	long fewest = -1;
	for (int q = 0; q < static_cast<int>(D.size()); ++q) {
		long missing = std::count(D[q].begin(), D[q].end(), MISSING);
		for (size_t x = 0; x < D.size(); ++x) {
			missing += D[x][q] == MISSING;
		}
		if (fewest < 0 || missing < fewest) {
			best = q;
			fewest = missing;
		}
	}
	return best;
}

PSNode restrictInsert(const Matrix& D, size_t maxInsertBlock) {
	return restrictInsert(D, mostCompleteRow(D), maxInsertBlock);
}

bool readMatrix(std::istream& is, Matrix& D, int& p) {
	int n;
	if (!(is >> n >> p)) {
		return false;
	}
	--p;
	D.assign(n, std::vector<Dist>(n, MISSING));
	for (int i = 0; i < n; ++i) {
		for (int j = 0; j < n; ++j) {
			std::string tok;
			is >> tok;
			D[i][j] = tok == "*" ? MISSING : std::stol(tok);
		}
	}
	return true;
}


// --- Bottleneck Kalmanson: non-crossing nodes ---------------------------------

PSNode cyclicPCTreeOf(std::vector<int> elems, const std::vector<std::vector<int>>& arcs) {
	std::sort(elems.begin(), elems.end());
	if (elems.size() <= 3) {
		if (elems.size() == 1) {
			return PSNode::makeLeaf(elems.front());
		}
		std::vector<PSNode> ch;
		for (int x : elems) {
			ch.push_back(PSNode::makeLeaf(x));
		}
		return PSNode::make(PSNode::Kind::P, std::move(ch));
	}
	// cyclic orders of elems = linear orders of the others after x: an arc containing x
	// is replaced by its complement, an arc not containing it
	int x = elems.front();
	std::vector<int> rest(elems.begin() + 1, elems.end());
	std::vector<std::vector<int>> sets;
	for (const auto& A : arcs) {
		std::set<int> in(A.begin(), A.end());
		std::vector<int> s;
		if (in.count(x)) {
			for (int y : rest) {
				if (!in.count(y)) {
					s.push_back(y);
				}
			}
		} else {
			s = A;
		}
		sets.push_back(s);
	}
	PSNode t = pcTreeOf(rest, sets);
	std::vector<PSNode> ch {PSNode::makeLeaf(x)};
	if (t.kind == PSNode::Kind::Leaf) {
		ch.push_back(t);
		return PSNode::make(PSNode::Kind::P, std::move(ch));
	}
	ch.insert(ch.end(), t.children.begin(), t.children.end());
	return PSNode::make(t.kind == PSNode::Kind::C && ch.size() > 3 ? PSNode::Kind::C : PSNode::Kind::P, std::move(ch));
}

namespace {
//! Arcs given by the chord rule on the elements S (complete matrix).
std::vector<std::vector<int>> chordArcs(const Matrix& D, const std::vector<int>& S) {
	int k = static_cast<int>(S.size());
	std::vector<std::vector<int>> arcs;
	for (int a = 0; a < k; ++a) {
		for (int b = a + 1; b < k; ++b) {
			int p = S[a], q = S[b];
			std::vector<int> par(k), pty(k, 0);
			std::iota(par.begin(), par.end(), 0);
			std::function<std::pair<int, int>(int)> find = [&](int i) -> std::pair<int, int> {
				if (par[i] == i) {
					return {i, 0};
				}
				auto [r, s] = find(par[i]);
				pty[i] ^= s;
				par[i] = r;
				return {r, pty[i]};
			};
			for (int i = 0; i < k; ++i) {
				for (int j = i + 1; j < k; ++j) {
					if (i == a || i == b || j == a || j == b) {
						continue;
					}
					Side s = chordRelation(D, p, q, S[i], S[j]);
					if (s == Side::Undecided) {
						continue;
					}
					auto [ri, si] = find(i);
					auto [rj, sj] = find(j);
					if (ri != rj) {
						par[rj] = ri;
						pty[rj] = si ^ sj ^ (s == Side::Opposite);
					}
				}
			}
			int root = -1;
			bool full = true;
			std::vector<int> side[2];
			for (int i = 0; i < k; ++i) {
				if (i == a || i == b) {
					continue;
				}
				auto [r, s] = find(i);
				if (root < 0) {
					root = r;
				}
				full &= r == root;
				side[s].push_back(S[i]);
			}
			if (!full) {
				continue;
			}
			for (const auto& A : side) {
				if (A.empty()) {
					continue;
				}
				for (int e = 0; e < 4; ++e) {
					std::vector<int> s = A;
					if (e & 1) {
						s.push_back(p);
					}
					if (e & 2) {
						s.push_back(q);
					}
					arcs.push_back(s);
				}
				// prefixes from p: the elements decided before an element y on the arc from p
				for (int y : A) {
					std::vector<int> pre, post;
					for (int z : A) {
						(z != y && chordPrecedence(D, p, q, z, y) == Precedence::Before ? pre : post).push_back(z);
					}
					bool ok = !pre.empty();
					for (int u : pre) {
						for (int w : post) {
							ok = ok && chordPrecedence(D, p, q, u, w) == Precedence::Before;
						}
					}
					if (ok) {
						pre.push_back(p);
						post.push_back(q);
						arcs.push_back(pre);
						arcs.push_back(post);
					}
				}
			}
		}
	}
	return arcs;
}

PSNode kalmansonNode(const Matrix& D, const std::vector<int>& S) {
	if (S.size() <= 3) {
		return cyclicPCTreeOf(S, {});
	}
	Dist r = 0;
	for (int x : S) {
		for (int y : S) {
			r = std::max(r, D[x][y]);
		}
	}
	std::map<int, int> par;
	for (int x : S) {
		par[x] = x;
	}
	std::function<int(int)> root = [&](int x) { return par[x] == x ? x : par[x] = root(par[x]); };
	for (int x : S) {
		for (int y : S) {
			if (x < y && D[x][y] < r) {
				par[root(x)] = root(y);
			}
		}
	}
	std::map<int, std::vector<int>> comp;
	for (int x : S) {
		comp[root(x)].push_back(x);
	}
	if (comp.size() == 1) {
		return cyclicPCTreeOf(S, chordArcs(D, S));
	}
	std::vector<PSNode> ch;
	for (auto& [k, C] : comp) {
		ch.push_back(kalmansonNode(D, C));
	}
	return PSNode::make(PSNode::Kind::N, std::move(ch));
}

//! Whether the sets X and Y (leaf masks as sets) cross in the cyclic order o.
bool crosses(const std::vector<int>& o, const std::set<int>& X, const std::set<int>& Y) {
	std::vector<int> r;
	for (int z : o) {
		if (X.count(z)) {
			r.push_back(0);
		} else if (Y.count(z)) {
			r.push_back(1);
		}
	}
	int t = 0;
	for (size_t i = 0; i < r.size(); ++i) {
		t += r[i] != r[(i + 1) % r.size()];
	}
	return t > 2;
}

bool admitsLinear(const PSNode& v, const std::vector<int>& o);

bool admitsCyclicRestricted(const PSNode& v, const std::vector<int>& o) { // o: exactly the leaves of v
	using K = PSNode::Kind;
	switch (v.kind) {
	case K::Leaf:
		return true;
	case K::S:
		throw std::invalid_argument("admitsCyclic: S-nodes are linear");
	case K::N: {
		std::vector<std::set<int>> L;
		for (const PSNode& c : v.children) {
			auto l = c.leaves();
			L.emplace_back(l.begin(), l.end());
			std::vector<int> r;
			for (int z : o) {
				if (L.back().count(z)) {
					r.push_back(z);
				}
			}
			if (!admitsCyclicRestricted(c, r)) {
				return false;
			}
		}
		for (size_t i = 0; i < L.size(); ++i) {
			for (size_t j = i + 1; j < L.size(); ++j) {
				if (L[i].size() >= 2 && L[j].size() >= 2 && crosses(o, L[i], L[j])) {
					return false;
				}
			}
		}
		return true;
	}
	default:
		for (size_t s = 0; s < o.size(); ++s) {
			std::vector<int> rot(o.begin() + s, o.end());
			rot.insert(rot.end(), o.begin(), o.begin() + s);
			if (admitsLinear(v, rot)) {
				return true;
			}
		}
		return false;
	}
}

bool admitsLinear(const PSNode& v, const std::vector<int>& o) { // o: exactly the leaves of v
	using K = PSNode::Kind;
	std::map<int, int> pos;
	for (size_t i = 0; i < o.size(); ++i) {
		pos[o[i]] = static_cast<int>(i);
	}
	std::function<bool(const PSNode&, int&)> check = [&](const PSNode& u, int& start) {
		auto L = u.leaves();
		int lo = static_cast<int>(o.size()), hi = -1;
		for (int x : L) {
			lo = std::min(lo, pos[x]);
			hi = std::max(hi, pos[x]);
		}
		start = lo;
		if (hi - lo + 1 != static_cast<int>(L.size())) {
			return false;
		}
		if (u.kind == K::Leaf) {
			return true;
		}
		if (u.kind == K::N || u.kind == K::S) {
			std::vector<int> r(o.begin() + lo, o.begin() + hi + 1);
			return admitsCyclicRestricted(u, r);
		}
		std::vector<int> starts;
		for (const PSNode& c : u.children) {
			int st;
			if (!check(c, st)) {
				return false;
			}
			starts.push_back(st);
		}
		return u.kind != K::C || std::is_sorted(starts.begin(), starts.end())
				|| std::is_sorted(starts.rbegin(), starts.rend());
	};
	int st;
	return check(v, st);
}
}

PSNode kalmansonTree(const Matrix& D) {
	int n = static_cast<int>(D.size());
	for (int i = 0; i < n; ++i) {
		for (int j = 0; j < n; ++j) {
			if (D[i][j] == MISSING) {
				throw std::invalid_argument("kalmansonTree: missing entry");
			}
		}
	}
	std::vector<int> S(n);
	std::iota(S.begin(), S.end(), 0);
	return kalmansonNode(D, S);
}

bool admitsCyclic(const PSNode& v, const std::vector<int>& cyclicOrder) {
	auto L = v.leaves();
	std::set<int> in(L.begin(), L.end());
	std::vector<int> r;
	for (int z : cyclicOrder) {
		if (in.count(z)) {
			r.push_back(z);
		}
	}
	if (r.size() != L.size()) {
		return false;
	}
	return admitsCyclicRestricted(v, r);
}

}
