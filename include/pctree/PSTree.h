/** \file
 * \brief PSTree: a PC-tree extended with S-nodes (sector nodes) for Robinson
 * dissimilarities with missing entries.
 *
 * Around a pivot p (row p complete), every other element x lies on one side
 * of p in a compatible order. The side relation of two elements is decided by
 * their distances to p (Carmona et al., Lemma 6.8): same side, opposite sides
 * or undecided. Elements tied by decided relations form a sector (union-find
 * with parity), flipped as a whole; an undecided element is a one-element
 * sector. Rows are inserted one by one, as pivots of the tripartition.
 *
 * The normalized tree has leaves, P-nodes, C-nodes and S-nodes. Layers are the
 * ranks of d(p,x) among the distinct values of row p; sectors whose layer
 * spans overlap form a cluster, the clusters being nested around p. Rules:
 *  - N1: a cluster of a single sector is a C-node of its (side, layer) groups,
 *    a group with several elements being a P-node;
 *  - N2: a cluster of one-element sectors in a single layer is a P-node;
 *  - N3: any other cluster is an S-node (inner block; its sectors), whose
 *    orders put each element on the side given by its sector's orientation
 *    and merge each side by layer, elements of equal layer being free;
 *  - N4 (templates A and B, inferLocal): parity constraints from each ball of
 *    a complete row, B = {x : d(q,x) <= r}: if p is not in B, its elements are
 *    on the same side and an element outside B in a layer strictly between
 *    those of B is on the other side; if p is in B, x in B and y outside B
 *    with a lower layer are on opposite sides;
 *  - N5: a one-element sector {y} such that I + {y} (I: leaves of the inner
 *    block) is consecutive in every order of the PC-tree of the balls
 *    restricted to the leaves of the S-node joins the inner block (P-node);
 *  - N6: likewise with all leaves of the S-node but y: y goes outside (P-node);
 *  - N7 (tried before N5): a cluster in a single layer whose sectors of several
 *    elements are each on one side and consecutive (as in N5) is a P-node of
 *    the inner block, the one-element sectors and, per such sector, the
 *    subtree of the PC-tree of the balls restricted to it (ultrametrics).
 * The tree is an over-approximation: its orders contain every order
 * compatible with the known entries.
 *
 * Asymmetric dissimilarities: an order is compatible iff the out-balls (rows) and
 * the in-balls (columns) are intervals. The side relation is the directed one,
 * the layers rank the pairs (d(p,x), d(x,p)) lexicographically (both do not
 * decrease away from p on each side: incomparable pairs are on opposite sides),
 * and the templates, N5-N7, the exclusion certificate and restrictInsert use the
 * rows of D and of its transpose. Without missing entries it is a PC-tree
 * in all the experiments of the prototype (robinson/experiments/pstree*.jl).
 */
#pragma once

#include <iosfwd>
#include <cstddef>
#include <map>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace pc_tree::ps {

//! Distances are non negative; a missing entry is MISSING.
using Dist = long;
constexpr Dist MISSING = -1;
using Matrix = std::vector<std::vector<Dist>>;

enum class Side { Same, Opposite, Undecided };

/**
 * Side relation of x and y with respect to p (directed form for asymmetric
 * matrices): for the path x -> p -> y with m = max(d(x,p), d(p,y)),
 * d(x,y) < m gives the same side and d(x,y) > m opposite sides; likewise for
 * y -> p -> x. Undecided on equality, on a missing entry or if both tests
 * contradict each other.
 */
Side sideRelation(const Matrix& D, int p, int x, int y);

/**
 * Bottleneck Kalmanson property (symmetric matrices, cyclic orders): for four
 * elements in cyclic order i, j, k, l, the crossing matching {ik, jl} has the
 * largest bottleneck, max(d(i,k), d(j,l)) >= max(d(i,j), d(k,l)) and
 * >= max(d(i,l), d(j,k)). With missing entries, an inequality is required
 * when its four entries are known.
 */
bool bottleneckKalmanson(const Matrix& D, const std::vector<int>& cyclicOrder);

/**
 * Chord relation of x and y with respect to the chord (p, q), for the
 * bottleneck Kalmanson property; m(ab, ce) = max(d(a,b), d(c,e)). If x and y
 * are separated by the chord, {pq, xy} is the crossing matching: so
 * m(pq, xy) < m(px, qy) or m(pq, xy) < m(py, qx) gives the same side, and
 * m(pq, xy) larger than both gives opposite sides (matchings with a missing
 * entry are ignored). For q = p it is sideRelation: the side lemma of
 * Robinson dissimilarities is the chord rule of a chord reduced to a point.
 */
Side chordRelation(const Matrix& D, int p, int q, int x, int y);

enum class Precedence { Before, After, Undecided };

/**
 * Order of x and y on the same arc of the chord (p, q), going from p to q:
 * Before (x first) if m(py, xq) > m(px, yq), After if it is smaller, since the
 * crossing matching of p, x, y, q is {py, xq}. Undecided on equality, on a
 * missing entry, and always for q = p (both matchings coincide): the layers of
 * a Robinson pivot do not come from the Kalmanson property.
 */
Precedence chordPrecedence(const Matrix& D, int p, int q, int x, int y);

//! Node of a normalized PSTree.
struct PSNode {
	/**
	 * N: non-crossing node (bottleneck Kalmanson, cyclic orders, see kalmansonTree):
	 * the restriction of the cyclic order to the leaves of each child is an order
	 * of that child, and two children with two leaves or more do not cross (no
	 * x, u, y, v in this cyclic order with x, y in one and u, v in the other); a
	 * leaf child is free (shuffle). Written ~X<...>.
	 */
	enum class Kind { Leaf, P, C, S, N };
	struct Elem {
		int x; //!< element
		int sector; //!< sector index within the S-node
		int side; //!< side relative to the sector: 0 or 1
		int layer = 0; //!< layer of d(pivot, x) for the pivot of this S-node
	};

	Kind kind = Kind::Leaf;
	int leaf = -1;
	std::vector<PSNode> children; //!< P, C: children; S: {inner block}
	std::vector<Elem> elems; //!< S: elements of the sectors

	static PSNode makeLeaf(int x);
	static PSNode make(Kind kind, std::vector<PSNode> children);

	//! Leaves of the subtree (inner block first for an S-node).
	std::vector<int> leaves() const;
	//! Number of nodes of the given kind in the subtree.
	int count(Kind k) const;
	/**
	 * Canonical word, shared with the Julia prototype (labels 1-based): a leaf by
	 * its label, a P-node in parentheses with its children sorted (a node with two
	 * children is written as a P-node), a C-node C[...] read in its smaller
	 * direction, an S-node S{inner;{x+,y-,...},...}, its sectors (in plain braces)
	 * with their smallest element of parity + and sorted, an N-node ~X<...> with
	 * its children sorted.
	 */
	std::string canonical() const { return word(false); }
	/**
	 * Canonical word; with \p withLayers, every element of an S-node also carries
	 * its layer, x+_l (l the rank of its layer, from 0), so that the word can be
	 * read back without the matrix.
	 */
	std::string word(bool withLayers) const;
};

/**
 * Reads a word of the grammar
 *   tree   ::= label | [P] ( tree , ... , tree ) | [C] [ tree , ... , tree ]
 *            | [S] { tree ; sector , ... , sector } | [~X | !X] < tree , ... , tree >
 *   sector ::= { label sign [ _ layer ] , ... }      sign ::= + | -
 * (labels 1-based, spaces allowed; the prefixes P, C, S and ~X (or !X, "not
 * cross") are optional when reading, and written as C[, S{ and ~X< but not P( ).
 * A P-, C- or N-node with a single child is that child. Every label must occur once.
 * Elements written without a layer get layer 0. Throws std::invalid_argument on a
 * malformed word, with the position.
 */
PSNode parsePSTree(const std::string& word);

/**
 * Reads a word as above and gives every element of an S-node written without a
 * layer the layer of d(p,.) (with d(.,p), as PSTree does) for the pivot \p p of
 * the matrix \p D: all S-nodes are then taken around p, as those of normalize.
 */
PSNode parsePSTree(const std::string& word, const Matrix& D, int p);

class PSTree {
public:
	//! Empty PSTree of pivot \p p (0-based); row p of \p D must be complete.
	PSTree(const Matrix& D, int p);

	//! Inserts the side relations of q with every other element. False on a contradiction.
	bool insertRow(int q);
	//! Inserts every row but p.
	bool insertAllRows();
	/**
	 * N4: parity constraints of the balls of the complete rows (templates A and
	 * B). With \p incomplete, also of the balls of the incomplete rows
	 * restricted to their known entries, B = {z : d(q,z) known, d(q,z) <= r}:
	 * the known entries of a row do not decrease away from it on each side
	 * (its maxima lie in the corners farthest from the diagonal), so B is an
	 * interval of the order restricted to the known entries of row q, which
	 * contain p; the templates hold with y of known d(q,y) only.
	 * Each ball costs O(n): template B ties the elements to the extreme layers
	 * (same sectors as the pairwise constraints), so O(n^3) in all.
	 * Returns the number of sector merges.
	 */
	int inferLocal(bool incomplete = false);
	//! Whether an odd cycle of side relations was found (D is not Robinson).
	bool contradiction() const { return m_contradiction; }
	//! Sectors: (element, side relative to the sector), by increasing smallest element.
	std::vector<std::vector<std::pair<int, int>>> sectors();
	/**
	 * Normalized tree: N1-N3, and N5-N7 when \p templates. N5-N7 use the balls
	 * of the complete rows, or, with \p blockRows, of every row whose entries
	 * are known on the leaves of the S-node (or of the sector of N7): these
	 * leaves form an interval of the order, so by the corner lemma the balls of
	 * such a row restricted to them are intervals of the restricted order.
	 * With \p exclusion, a set is also accepted as consecutive when
	 * forcedConsecutive certifies it, and the PQ-subtree of a sector in N7 also
	 * uses the balls of every row restricted to its known entries in the sector
	 * that the certificate makes consecutive within the sector.
	 */
	PSNode normalize(bool templates = true, bool blockRows = false, bool exclusion = false);

	/**
	 * Refines the subtrees of \p v without S-node: each one (an interval of every
	 * compatible order) becomes the PC-tree of its own consecutive sets (leaves of
	 * its nodes, two neighbouring children of a C-node) and of the balls restricted
	 * to its leaves (rows complete, or known on the leaves after normalize with
	 * blockRows; rows and columns). Sound; without missing entries the result is the
	 * PQ-tree of the compatible orders, the balls characterizing them.
	 */
	PSNode refine(const PSNode& v) const;

	/**
	 * Exclusion certificate: whether X (contained in the block \p L, an interval
	 * of every compatible order) is consecutive in every compatible order. By the
	 * corner lemma, y cannot lie between a and b if d(a,b) is known and d(a,y) or
	 * d(b,y) is known and larger. If, for every y of L outside X, the pairs of X
	 * that exclude y connect X, y cannot split X. Uses known entries only.
	 */
	bool forcedConsecutive(const std::vector<int>& X, const std::vector<int>& L) const;

	/**
	 * Whether the linear order \p order (of all elements) is an order of the
	 * normalized tree \p v, in either direction: the leaves of every node are
	 * consecutive, the children of a C-node in its order or the reverse, and
	 * around an S-node every sector on the sides given by one orientation, each
	 * side by non decreasing layer away from the inner block.
	 */
	bool admits(const PSNode& v, const std::vector<int>& order) const;

	int pivot() const { return m_p; }
	//! Layer of x for the pivot (rank of (d(p,x), d(x,p)), or of d(p,x)).
	int layer(int x) const { return m_layer[x]; }

private:
	using Sector = std::vector<std::pair<int, int>>;

	std::pair<int, int> find(int x);
	bool unite(int x, int y, int rel);
	std::vector<int> completeRows() const;
	std::vector<std::vector<int>> balls() const;
	//! Balls of the rows used on the leaves S (complete rows, or rows known on S), restricted to S.
	std::vector<std::vector<int>> ballsOn(const std::vector<int>& S) const;
	PSNode buildClusters(PSNode inner, std::vector<Sector> secs, bool templates);
	PSNode buildCluster(PSNode inner, std::vector<Sector> cl, bool templates);
	PSNode blockSubtree(const std::vector<int>& X) const;
	bool implied(const std::vector<int>& leaves, const std::vector<std::vector<int>>& sets,
			const std::vector<int>& X) const;

	const Matrix& m_D;
	Matrix m_Dt; //!< transpose: its rows are the columns of D (in-balls)
	bool m_columnP = true; //!< column p complete: layers by (d(p,x), d(x,p))
	int m_p;
	int m_n;
	std::vector<int> m_parent;
	std::vector<int> m_parity;
	std::vector<int> m_layer;
	bool m_contradiction = false;
	bool m_blockRows = false;
	bool m_exclusion = false;
};

//! Pivot of a recursive PSTree within the block of an S-node.
enum class RecursivePivot {
	Complete, //!< the first element other than p whose row is known on the block
	Corner, //!< among them, one whose row reaches the largest value on the block
	End //!< among them, one certified at an end of the block (the other leaves forced consecutive), else Corner
};

/**
 * Replaces the S-nodes of \p v (normalized tree of pivot \p p) by recursive
 * PSTrees: the leaves of an S-node form an interval of every compatible order,
 * whose restriction is compatible with the submatrix of the block, so the PSTree
 * of the submatrix around a pivot p' != p whose row is known on the block
 * (incomplete rows used, rows known on blocks) is a sound replacement. It is
 * kept when it has fewer elements in S-nodes; the recursion goes on in its
 * S-nodes, up to \p depth levels. A corner pivot (largest value of the
 * block, an end candidate by the corner lemma) puts most elements on one side;
 * an end pivot, certified by forcedConsecutive on the other leaves, puts them
 * all on one side. With \p exclusion, the recursive trees are normalized with
 * the exclusion certificates.
 */
PSNode recurse(const Matrix& D, int p, const PSNode& v, RecursivePivot pivot, int depth = 5,
		bool exclusion = false);

/**
 * Whether y cannot lie inside X in any compatible order (exclusion certificate
 * of PSTree::forcedConsecutive for one element): the pairs a, b of X with
 * d(a,b) known and d(a,y) or d(b,y) known and larger connect X.
 */
bool excluded(const Matrix& D, const std::vector<int>& X, int y);

/**
 * PC-tree of the elements \p elems (0-based labels of D) whose orders are the
 * linear orders in which every set of \p sets is consecutive (a dummy leaf
 * turns cyclic orders into linear ones); sets that cannot be added are skipped.
 */
PSNode pcTreeOf(const std::vector<int>& elems, const std::vector<std::vector<int>>& sets);

/**
 * Pivot p with an incomplete row, "restrict then insert": the PSTree of the
 * submatrix on K + {p}, K = {x : d(p,x) known} (row p complete there; incomplete
 * rows, rows known on blocks and exclusion certificates used), restricted to the
 * compatible orders of K + {p}; then the elements M of missing d(p,x) are
 * inserted: a consecutive set X of that tree (leaves of a node, two neighbouring
 * children of a C-node) stays consecutive when every m of M is excluded from X
 * by the certificate; otherwise X + S, S the elements of M not excluded from X
 * (inserted all at once), is kept if every other element is excluded from it
 * (tried for |X| <= \p maxInsertBlock). The result is the PC-tree of these sets on all elements,
 * sound (every compatible order is one of its orders); the inner structure of the
 * S-nodes of the restricted tree is lost. With a complete row p, it is the
 * PSTree normalized with all options.
 */
PSNode restrictInsert(const Matrix& D, int p, size_t maxInsertBlock = 64);

//! Element whose row has the fewest missing entries (smallest on ties).
int mostCompleteRow(const Matrix& D);

//! restrictInsert around the element whose row is the most complete.
PSNode restrictInsert(const Matrix& D, size_t maxInsertBlock = 64);

/**
 * Tree of the bottleneck Kalmanson cyclic orders of a complete symmetric matrix
 * (throws std::invalid_argument on a missing entry), by the decomposition
 * theorem: on the elements S of a node, let r be the largest value of D on S
 * and H the graph of the pairs of S of value smaller than r. If H has several
 * connected components C1, ..., Ck, the Kalmanson orders of D restricted to S
 * are exactly those of the N-node ~X<T1, ..., Tk>, Ti the tree of Ci: two
 * short pairs of different components must not cross, which for connected
 * components means that the components do not cross, and every other
 * quadruple meeting two components has its three matchings equal to r. Sets
 * of at most three elements are P-nodes (every cyclic order). If H is
 * connected, the node is the cyclic PC-tree (cyclicPCTreeOf) of the arcs given
 * by the chord rule: a chord whose sides are all decided (closure by parity)
 * gives its two sides, with p, with q or with both, and the prefixes from p
 * ordered by chordPrecedence. Sound: every Kalmanson order is an order of the
 * tree (admitsCyclic); exact when every level splits (planted instances, the
 * largest weight of the circular splits separating two elements).
 */
PSNode kalmansonTree(const Matrix& D);

/**
 * Cyclic PC-tree of \p elems in which every set of \p arcs is an arc of the
 * cyclic order (sets that cannot be added are skipped), written as a word
 * read cyclically: its root holds the smallest element.
 */
PSNode cyclicPCTreeOf(std::vector<int> elems, const std::vector<std::vector<int>>& arcs);

/**
 * Whether the cyclic order \p cyclicOrder (of the leaves of \p v, or more: it is
 * restricted to them) is an order of \p v: for an N-node, every child admits
 * the restriction and two children with two leaves or more do not cross; for a
 * tree of P- and C-nodes, some rotation of the restriction is a linear order of
 * it (the leaves of every node consecutive, a C-node in order or reversed; an
 * N-node inside it has consecutive leaves and admits their order). S-nodes are
 * not cyclic and are rejected (std::invalid_argument).
 */
bool admitsCyclic(const PSNode& v, const std::vector<int>& cyclicOrder);

//! Number of elements in the S-nodes of a tree.
int sElements(const PSNode& v);

//! Reads a matrix written with "*" for missing entries; returns false at end of input.
bool readMatrix(std::istream& is, Matrix& D, int& p);

}
