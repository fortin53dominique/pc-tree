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
 * compatible with the known entries. Without missing entries it is a PC-tree
 * in all the experiments of the prototype (robinson/experiments/pstree*.jl).
 */
#pragma once

#include <iosfwd>
#include <map>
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

//! Node of a normalized PSTree.
struct PSNode {
	enum class Kind { Leaf, P, C, S };
	struct Elem {
		int x; //!< element
		int sector; //!< sector index within the S-node
		int side; //!< side relative to the sector: 0 or 1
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
	 * Canonical form, shared with the Julia prototype (labels 1-based): leaves
	 * by label, P-node children sorted (a node with two children is written as a
	 * P-node), C-node read in its smaller direction,
	 * S-node sectors with their smallest element on side + and sorted.
	 */
	std::string canonical() const;
};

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
	 */
	PSNode normalize(bool templates = true, bool blockRows = false);

	/**
	 * Whether the linear order \p order (of all elements) is an order of the
	 * normalized tree \p v, in either direction: the leaves of every node are
	 * consecutive, the children of a C-node in its order or the reverse, and
	 * around an S-node every sector on the sides given by one orientation, each
	 * side by non decreasing layer away from the inner block.
	 */
	bool admits(const PSNode& v, const std::vector<int>& order) const;

	int pivot() const { return m_p; }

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
	int m_p;
	int m_n;
	std::vector<int> m_parent;
	std::vector<int> m_parity;
	std::vector<int> m_layer;
	bool m_contradiction = false;
	bool m_blockRows = false;
};

//! Reads a matrix written with "*" for missing entries; returns false at end of input.
bool readMatrix(std::istream& is, Matrix& D, int& p);

}
