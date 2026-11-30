<img src="examples/figure.svg" align="right" width="200px" title="A PC-tree T on the set X={a,...p}. Small black disks are P-nodes, larger white disks are C-nodes with their up-to-reversal fixed rotation indicated. The red arrow indicates the currently shown cyclic order, which follows the alphabet."/>

# PC-Trees

This is a C++ implementation of the PC-tree datastructure for representing cyclic permutations subject to some *consecutivity* constraints, that is, requiring certain sets of elements to appear uninterrupted by elements from their complement sets.
See the image to the right and its title text for an example of a PC-tree.
The PC-Tree was first introduced by Hsu, Shih, and McConnell \[1, 2, 3\] and this union-find based implementation was found to be the by-far fastest correct one \[4\].
While the [same code](https://github.com/ogdf/ogdf/tree/master/src/ogdf/basic/pctree) is also [available](https://ogdf.netlify.app/classogdf_1_1pc__tree_1_1_p_c_tree.html) through the [OGDF library](https://github.com/ogdf/ogdf), 
this stand-alone version has no dependencies and only uses [bandit](https://github.com/banditcpp/bandit) and [Dodecahedron::Bigint](https://github.com/kasparsklavins/bigint) for testing.

If you are looking for the older evaluation code from \[4\], you can find it in the [UFPCPaper](https://github.com/N-Coder/pc-tree/tree/UFPCPaper) branch.
Similarly, the older non-union-find-based HsuPC implementation can be found in the [HsuPCSubmodule](https://github.com/N-Coder/pc-tree/tree/HsuPCSubmodule) branch.
If you want more backgrounds on the PC-tree datastructure, see this [Wikipedia article](https://en.wikipedia.org/wiki/PQ_tree) and the thesis \[5\].


## Examples

```c++
std::vector<PCNode*> leaves;
PCTree tree(7, &leaves);

// the tree allows any order of its leaves
assert(tree.isTrivial());
assert(tree.possibleOrders<int>() == factorial<int>(6));
assert(tree.uniqueID(uid_utils::nodeToPosition) == "7:(6, 5, 4, 3, 2, 1, 0)");

// now we can force some leaves to be consecutive in all represented orders
bool res = tree.makeConsecutive({leaves.at(3), leaves.at(4), leaves.at(5)});
assert(res == true);
assert(tree.getPNodeCount() == 2);
assert(tree.possibleOrders<int>() == factorial<int>(3) * factorial<int>(4));
```
See the [examples folder](./examples) for more code and also an example CMake configuration for using this library.
Documentation can be found within the [OGDF docs](https://ogdf.netlify.app/classogdf_1_1pc__tree_1_1_p_c_tree.html).
The library+example can be built as follows:
```bash
git clone --recursive https://github.com/fortin53dominique/pc-tree.git
cd pc-tree
# build the (shared) library in debug mode
mkdir build-debug && cd build-debug/
cmake .. -DCMAKE_BUILD_TYPE=Debug -DBUILD_SHARED_LIBS=ON
make -j 8
# run the tests (test_suite, test-auto, tst)
ctest --output-on-failure

# no build and run the example
cd ../examples/
mkdir build-debug && cd build-debug/
cmake .. -DCMAKE_BUILD_TYPE=Debug -DPCTree_DIR=../build-debug
make -j 8
./example # will print "1 2 3 8 7"
```

After compiling the shared library as above, the PCTree can also be used from Python thanks to the awesome [cppyy](https://github.com/wlav/cppyy) library.
Alternatively, [ogdf-python](https://github.com/ogdf/ogdf-python) together with [ogdf-wheel](https://github.com/ogdf/ogdf-wheel)
also provide a prebuilt Python package including the PCTree.

```python
import cppyy
cppyy.add_include_path("./include")
cppyy.add_library_path("./build-debug")
cppyy.include("pctree/PCTree.h")
cppyy.load_library("PCTree")

leaves = cppyy.gbl.std.vector["pc_tree::PCNode*"]()
tree = cppyy.gbl.pc_tree.PCTree(7, leaves)
tree.isTrivial()
tree.possibleOrders["int"]()
tree.uniqueID()

tree.makeConsecutive([leaves.at(3), leaves.at(4), leaves.at(5)])
```

## PSTree: S-nodes for Robinson dissimilarities with missing entries

`include/pctree/PSTree.h` extends the PC-tree with S-nodes (sector nodes). Around a pivot `p`
whose row is complete, the side relation of two elements (same side of `p`, opposite sides, or
undecided) groups them into sectors, kept by a union-find with parity; an undecided element is a
one-element sector. Rows are inserted one at a time (`insertRow`), the balls of the complete rows
add parity constraints (`inferLocal`), and `normalize` builds a tree of leaves, P-, C- and S-nodes:
a cluster of a single sector is a C-node, undecided elements of one layer of `d(p,.)` a P-node,
other clusters stay S-nodes unless an undecided element is forced next to the inner block or to an
end, or the cluster lies in a single layer with consecutive one-sided sectors (a P-node of their
PQ-subtrees, as in ultrametrics); consecutivity is checked with a PC-tree of the balls. The orders
of the tree contain every order compatible with the known entries (`admits` tests an order); without
missing entries it is a PC-tree in all the instances tested, up to 200 elements.

```c++
#include <pctree/PSTree.h>
using namespace pc_tree::ps;

Matrix D {{0, 1, 2, 1}, {1, 0, MISSING, 1}, {2, MISSING, 0, 1}, {1, 1, 1, 0}};
PSTree T(D, 0);                          // pivot p = first element (0-based)
T.insertAllRows();
T.inferLocal();
std::cout << T.normalize().canonical();  // S{1;{2+},{3+,4+}}: one S-node, two sectors
```

Trees are written as words: a leaf by its label (from 1), a P-node in parentheses `(...)`, a C-node
`C[...]`, an S-node `S{inner;{x+,y-,...},...}`, the signs being the parities within each sector (the
prefixes `C`, `S`, and a `P` before parentheses, are optional when reading). `canonical()` writes the canonical word, `word(true)` adds the layers (`x+_l`) so that
the word stands alone, and `parsePSTree(word)` or `parsePSTree(word, D, p)` (layers from the matrix
and the pivot) reads it back, throwing `std::invalid_argument` on a malformed word:

```c++
PSNode v = parsePSTree("S{1;{2+},{3+,4+}}", D, 0);  // the S-node above
std::string w = v.word(true);                      // "S{1;{2+_0},{3+_1,4+_0}}"
```

`test/pstree.cpp` checks the trees against the Julia prototype (`experiments/pstree*.jl` of the
robinson repository) on 2400 exported instances (random Robinson and ultrametric) (`test/data/pstree_cases.txt`) and, up to 7
elements, that every compatible order is an order of the tree; `pstree_bench [instances]
[random|plateau|ultrametric]` measures the time and the size of the trees up to 200 elements. Only
the balls of the complete rows are used by default: on large instances with missing entries few
rows are complete, and S-nodes remain (ultrametrics: 2 to 4 S-nodes holding most of the elements).
Since the known entries of a row do not decrease away from it on each side (its maxima lie in the
corners farthest from the diagonal), `inferLocal(true)` also uses the balls of the incomplete rows
restricted to their known entries, and `normalize(true, true)` the rows known on the leaves of each
S-node; with 10 % missing entries, this roughly halves the S-nodes of ultrametrics up to 100
elements, but a large S-node is rarely covered by a single row. `normalize(true, true, true)` also
accepts the sets certified by `forcedConsecutive`: y cannot lie between a and b when d(a,b) is known
and d(a,y) or d(b,y) is known and larger (the larger values stay in the corners), so X is
consecutive when, for every y outside X, these pairs connect X. On ultrametrics of 200 elements, the
elements left in S-nodes drop from 91 to 0 with 5 % missing entries, from 170 to 36 with 10 %, from
143 to 35 with 30 %. With this option, the PQ-subtree of a sector in N7 also uses the balls of
every row restricted to its known entries in the sector that the certificate makes consecutive: on
ultrametrics of 200 elements with 10 % missing entries, the orders of the P- and C-nodes drop from
10^167 to 10^90 (at most 0.13 s per instance). Recursive PSTrees on the blocks of the S-nodes (`recurse`, pivot chosen
arbitrarily, as a corner, or at an end certified by `forcedConsecutive`, trees normalized with the
certificates) are sound but gain almost nothing: around another pivot, the rest of a one-layer
ultrametric cluster is again a single layer, and the S-nodes left with many missing entries have no
row known on their whole block to serve as a pivot.

Asymmetric dissimilarities are handled with the out-balls (rows) and the in-balls (columns): an order
is compatible iff both are intervals. The side relation is the directed one, the layers rank the pairs
`(d(p,x), d(x,p))` (both do not decrease away from p on each side, so elements with incomparable pairs
lie on opposite sides), the templates, N5-N7, the exclusion certificate (`d(a,b) >= d(a,y), d(y,b)`
and `d(b,a) >= d(b,y), d(y,a)` for y between a and b) and `restrictInsert` use both directions. On
random two-way Robinson dissimilarities of 200 elements, the tree is a PC-tree in about 0.1 s, with
or without missing entries; with 10 % missing entries it keeps about 10^2.6 orders, where the PQ-tree
of the balls of the complete rows and columns keeps 10^49. Two independent ultrametrics (many ties)
needed N5 and N6 for blocks: a sector of several elements, one- or two-sided, around which the inner
block (or the rest of the S-node) is consecutive becomes the C-node of N1 around it (a one-sided,
one-layer sector keeps its PQ-subtree); no S-node is then left without missing entries (88000
instances of 4 to 7 elements). `refine(v)` rebuilds each subtree without S-node as the PC-tree of its
own consecutive sets and of the balls restricted to its leaves: without missing entries it gives
exactly the compatible orders (two ultrametrics of 200 elements: 10^216 orders before, 10^4.8 after,
as the PQ-tree of the balls, in 83 ms against 41 ms).

`restrictInsert(D, p)` accepts a pivot whose row is incomplete ("restrict then insert"): the PSTree
of the submatrix on the elements of known `d(p,x)` gives consecutive sets (leaves of nodes,
neighbouring children of C-nodes), kept when the exclusion certificate keeps every element of
missing `d(p,x)` out of them, or with all such elements that are not excluded added at once when the
certificate keeps every other element out; the result is the PC-tree of these sets on all elements.
`restrictInsert(D)` takes as pivot the element whose row is the most complete. It is sound, without
S-nodes, and precise when few entries are missing; with many missing entries the elements that cannot
be placed collapse the tree into large P-nodes. On 200 elements with 10 % missing entries
everywhere, the orders drop from about 10^232 (one element at a time, random pivot) to 10^180
(several at once) and 10^121 (most complete row) for ultrametrics, from 10^95 to 10^81 and 10^47 for
random Robinson dissimilarities; with 30 %, the tree still keeps little (10^292 to 10^367).

**Chord rule (bottleneck Kalmanson).** For cyclic orders, the bottleneck Kalmanson property asks
that, for any four elements in cyclic order i, j, k, l, the crossing matching {ik, jl} have the
largest bottleneck `max`. `chordRelation(D, p, q, x, y)` says whether x and y are on the same side of
the chord (p, q) or on opposite sides (same if `max(d(p,q), d(x,y))` is smaller than
`max(d(p,x), d(q,y))` or `max(d(p,y), d(q,x))`, opposite if it is larger than both), and
`chordPrecedence(D, p, q, x, y)` orders two elements of the same arc from p. For `q = p` the chord
relation is `sideRelation`: the side lemma of Robinson dissimilarities is the chord rule of a chord
reduced to a point, whereas the precedence is then undecided (the layers of a pivot are proper to
the Robinson property). `test/kalmanson_chord.cpp` checks both rules by brute force (no error on
n = 4 to 7) and the chord S-node (sides closed by parity, precedences along the arcs): it contains
every Kalmanson order for every chord, and is exact for all chords at n = 4, 970 of 3000 at n = 5,
390 of 4500 at n = 6, 29 of 2100 at n = 7.

**Non-crossing nodes (bottleneck Kalmanson).** An N-node, written `~X<T1,...,Tk>` ("not cross"; `!X<`
or a bare `<` are also read), has the cyclic orders whose restriction to the leaves of each child is
an order of that child, two children with two leaves or more never crossing; a leaf child is free
(shuffle). `kalmansonTree(D)` (complete symmetric matrices) applies the decomposition theorem: if the
pairs of value smaller than the largest one split the elements into several connected components,
the Kalmanson orders are exactly those of the N-node of the trees of the components; otherwise the
node is the cyclic PC-tree (`cyclicPCTreeOf`) of the arcs given by the chord rule. `admitsCyclic(v,
order)` tests a cyclic order. The tree is sound, and exact when every level splits: on planted
instances (largest weight of the circular splits separating two elements) it gave exactly the
Kalmanson orders in all 850 instances of 5 to 9 elements (most of them not the frontier of a
PC-tree), and on random matrices it is exact for 200, 182 and 184 instances of 200 at n = 5, 6, 7
(`test/kalmanson_tree.cpp`).

**Combining the chords.** The chord rule and the precedences of a chord (p, q) only restrict, for
each quadruple {p, q, x, y}, its crossing matching to the matchings of largest bottleneck; so the
intersection of all chord S-nodes is exactly the set K of Kalmanson cyclic orders, and the question
is a polynomial structure. `test/kalmanson_combined.cpp` gives each quadruple the domain of its
possible crossings and propagates k-point local consistency (k = 5 contains the parity closure of
a chord); an arc is certified when no matching across it remains possible. On uniform instances
(values 1 to 4, n = 5 to 8, 1252 instances, 400 without a Kalmanson order) and planted ones (a
noisy circular order, n = 8 to 10, 203 instances), 5-point consistency leaves every domain equal to
the crossings realized in K (none wrong, none missing), empties a domain on every instance without
a Kalmanson order, and the PC-tree of the certified arcs is exact on every instance whose K is a
PC-tree frontier; 6 points add nothing. Only the sides of chords whose closed relations tie all
other elements (O(n^2) candidate arcs) give an exact PC-tree on 70 to 100 % of these instances.
On a connected level of `kalmansonTree`, these certified arcs could replace those of the chord rule.

**Linear four-point condition R4.** For i < j < k < l in a linear order, m(ij,kl) <= m(ik,jl) <=
m(il,jk) (two sides, the diagonals, the two other sides); with j = k it is the Robinson condition
R3, with distinct points it is strictly weaker. `test/linear_four_point.cpp`: the PSTree built from
the three-point side relations contains only 31 to 36 % of the R4 orders (n = 5 to 8), all the
Robinson ones; 5-point local consistency on the 12 orders of each quadruple gives exact domains on
all 764 instances, detects the 400 without an R4 order, and the PQ-tree of the certified intervals
is exact on the 723 instances whose R4 orders form the frontier of a PQ-tree.

## Julia interface (`pq_tree`)

The folder [`pq_tree`](./pq_tree) wraps the PC-tree in a Julia module through [CxxWrap.jl](https://github.com/JuliaInterop/CxxWrap.jl):
a `PQTree` with `n` leaves is a PC-tree with `n+1` leaves whose extra (dummy) leaf cuts the cyclic orders into linear ones.
It also contains Julia code on Robinson dissimilarities (`dissimilarity.jl`, `robinson.jl`).

Build the CxxWrap library `libPQTree` (the PC-tree library from the root folder is compiled and linked in) and run the Julia tests:
```bash
# CxxWrap and the test dependencies
julia --project=pq_tree/test -e 'using Pkg; Pkg.instantiate()'
# libPQTree in pq_tree/build, against the libcxxwrap-julia shipped with CxxWrap
cmake -S pq_tree -B pq_tree/build -DCMAKE_BUILD_TYPE=Release \
      -DCMAKE_PREFIX_PATH="$(julia --project=pq_tree/test -e 'using CxxWrap; print(CxxWrap.prefix_path())')"
cmake --build pq_tree/build --target PQTree
julia --project=pq_tree/test pq_tree/test/runtests.jl
```

If the build fails at the link step, configure again in a fresh build folder
(`rm -rf pq_tree/build`): a cache configured with `-DBUILD_SHARED_LIBS=ON` or from another
copy of the repository is reused by CMake. The PC-tree library is always linked statically
into `libPQTree` (it is compiled as position-independent code).

The Julia module loads `pq_tree/build/libPQTree` when it exists, otherwise the `libPQTree` found in the folder given by
the environment variable `PQTree` (so that a stale `PQTree` cannot load an older build); the path is looked up at
precompilation and at each loading of the module:
```julia
include("pq_tree/src/pq_tree.jl"); using .pq_tree, CxxWrap
t = PQTree(4)                       # 4! linear orders
makeConsecutive(t, vec32([1, 2]))   # leaves 1 and 2 adjacent
pq_tree.orders(t)                   # 12
for perm in t println(perm) end     # enumerate the orders
```

### Using `pq_tree` from another project

`pq_tree` is a Julia package whose only dependencies are CxxWrap, Combinatorics,
Libdl and LinearAlgebra. Once `libPQTree` is built, another project can depend on it
without any `include` path, for instance with this repository as a git submodule in `deps/pc-tree`:
```bash
julia --project=. -e 'using Pkg; Pkg.develop(path="deps/pc-tree/pq_tree")'
```
```julia
using pq_tree
t = PQTree(4)
makeConsecutive(t, vec32([1, 2]))
pq_tree.orders(t)                   # 12
```
The scripts `pq_tree/test/missingrob.jl` and `pq_tree/test/pqt.jl` use the
package when it is installed and the source folder otherwise. The older folder `pqtree/`
(environment variables `PCTree` and `PQTree`, shared `libPCTree`) is kept for reference only.

## References

1. >Wei-Kuan Shih, Wen-Lian Hsu:
    A New Planarity Test.
    Theor. Comput. Sci. 223(1-2): 179-191 (1999)
    https://doi.org/10.1016/S0304-3975(98)00120-0

2. >Wen-Lian Hsu:
    PC-Trees vs. PQ-Trees.
    COCOON 2001: 207-217
    https://doi.org/10.1007/3-540-44679-6_23

3. >Wen-Lian Hsu, Ross M. McConnell:
    PC trees and circular-ones arrangements.
    Theor. Comput. Sci. 296(1): 99-116 (2003)
    https://doi.org/10.1016/S0304-3975(02)00435-8

4. >Simon D. Fink, Matthias Pfretzschner, Ignaz Rutter:
    Experimental Comparison of PC-Trees and PQ-Trees.
    ACM J. Exp. Algorithmics 28: 1.10:1-1.10:24 (2023)
    https://doi.org/10.1145/3611653

5. >Simon Dominik Fink:
    Constrained Planarity Algorithms in Theory and Practice.
    University of Passau, Germany, 2024
    https://doi.org/10.15475/cpatp.2024
