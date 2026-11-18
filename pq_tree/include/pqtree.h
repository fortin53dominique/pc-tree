#include <pctree/PCTree.h>
#include <map>
#include <memory>     // make_unique
#include <vector>       // std::vector
#include <iostream>    // cout
#include <fstream>

//#include <dlfcn.h> // shared-library-dynamic-loading-eps-2-28f0a109250a

#include "jlcxx/jlcxx.hpp" // CxxWrap interface requires std namespace for classes 
namespace std {
  /**
   * Debug output of the wrapper, off by default (setVerbose in Julia):
   * thousands of trees are built in experiments.
   */
  inline bool& pqtreeVerbose() { static bool verbose = false; return verbose; }
  inline ostream& pqlog() { static ostream silent(nullptr); return pqtreeVerbose() ? cout : silent; }

  struct D // fake deleter
  {
    D() {};
    D(const D&) { std::pqlog() << "D copy ctor\n"; }
    D(D&) { std::pqlog() << "D non-const copy ctor\n"; }
    D(D&&) { std::pqlog() << "D move ctor \n"; }
    void operator()(pc_tree::PCNode* node) const {
      std::pqlog() << "D is a fake deleter\n";
    };
  };
  /**
   * shared_ptr<pc_tree::PCNode> leafptr=make_shared<pc_tree::PCNode>(*it,D());
   * is not allowed even with a fake deleter for PCNode* since ~PCNode is private to PCNode
   * raw pointer PCNode* is used instead.
  */
  static void printIndex(ostream& os, pc_tree::PCNode* node, int pos) {
    int val=node->index();
    cerr << pos << "->" << val << ">" << endl;
    pc_tree::uid_utils::nodeToID(os,node,val);
  }

  class PQTree : public pc_tree::PCTree {
    int dummy;
    vector<int> perm;
    map<size_t,pc_tree::PCNode*> index2leaf;
  public:
    /**
     * print txt followed by index2leaf map
     * @param print_leaves if true, PCLeaf is printed too.
     */
    string indexLeaf(string txt,bool print_leaves=false) const;

    explicit PQTree() : pc_tree::PCTree(nullptr) {}

    /**
       Trivial PQTree => single PNode with n leaves
       Dummy leaf rotated at end for associated permutation 
     */
    explicit PQTree(int n);
    explicit PQTree(string txt,int mark=-1,bool keep_ids = true,pc_tree::PCTreeNodeArray<string>* nodeLabels = nullptr) ;

    /**
     * @param other The PCTree to copy.
     * @param nodeMapping Will be assigned a mapping from the nodes of \p other to the newly created nodes in this tree.
     * @param keep_ids Set to \c true to use the same node IDs as in \p other, otherwise consecutive IDs will be generated.
     */
    explicit PQTree(const pc_tree::PCTree& other,pc_tree::PCTreeNodeArray<pc_tree::PCNode*>& nodeMapping,int markinother=-1,bool keep_ids = true);

    explicit PQTree(const PQTree& other,pc_tree::PCTreeNodeArray<pc_tree::PCNode*>& nodeMapping,bool keep_ids = true);

    /**
     * Deep copy (the implicit copy of PCTree is shallow: the copy would share the
     * nodes of other and destroy them). Used by CxxWrap when a PQTree is returned
     * by value (copy) or built from another one in Julia (PQTree(other)).
     */
    PQTree(const PQTree& other)
      : PQTree(other, *std::make_unique<pc_tree::PCTreeNodeArray<pc_tree::PCNode*>>(other, nullptr), true) {}
    // shallow assignment would corrupt both trees: use the copy constructor instead
    PQTree& operator=(const PQTree&) = delete;

    // Destructor is virtual if base class destructor is virtual (~PCTree is virtual)
    /*
      Destructor of PQTree is called by garbage collector of Julia 
      which calls Cxx destructors safely    (no need to call for destructors of private members)
    */
    virtual ~PQTree() throw() {
      index2leaf.clear();
      pqlog() << " base destructor " << index2leaf.size() << endl;
    }
    
    /**
     * for copy constructors & reference of pc_tree::PCTreeNodeArray<pc_tree::PCNode*> should exist.
     */
    pc_tree::PCTreeNodeArray<pc_tree::PCNode*> nodeMapping(); 
 
    /**
     * C++ exception while wrapping module pq_tree: No appropriate factory for type N7pc_tree15RegisteredArrayINS_14PCTreeRegistryEPNS_6PCNodeELb1ES1_EE
     */
    [[nodiscard("for CxxWrap")]] PQTree copy(bool keep_ids = true); 
    /**
     * @returns index of PCTree leaf
     */
    int PCindex(int leaf) {
      auto it=index2leaf.find(leaf);
      return (it==index2leaf.end()) ? -1 : it->second->index();
    }
    int mark() {
      return dummy;
    }
    /**
     * @returns all indices of PCTree leaves
    */
    [[nodiscard("for CxxWrap")]] vector<int> PCindices() const {
      vector<int> leaves;
      for (auto it=index2leaf.begin();it!=index2leaf.end();it++) 
	  leaves.push_back(it->first);
      return leaves;
    }
    [[nodiscard("for Julia CxxWrap debug")]]bool checkValid() const;

    vector<int>* permutation() {
      return &perm;
    }
    [[nodiscard("for CxxWrap")]] vector<int> currentLeafOrder(bool isrotate=true); //perm is updated

    [[nodiscard("for CxxWrap")]] string indexRooted();
    /**
     * @returns #circular permutations in PCTree, equivalently #permutations in PQTree (dummy leaf rotated at end).
     */
    int64_t orders() const {
      return possibleOrders<int64_t>();
    }
    bool listConsecutive(initializer_list<int>);
    bool vectorConsecutive(vector<int>); 
    vector<string> getRestrictions(int fixedLeaf = -1) const;

    bool isTrivial() const { return ((pc_tree::PCTree *)this)->isTrivial();} // is single Pnode.
    bool isCircularOrder(vector<int> order) const; // is permutation of all indices valid
    /**
     * intersect this with other PQTree providing a mapping of other leaves'indices to this leaves'indices.
     * a map<int,int> from other leaves'indices to this indices would be better.
     */
    [[nodiscard("for CxxWrap")]] bool inter(const PQTree& other,const vector<int> &otherindices={}, const vector<int> &indices={}); // no CxxWrap map<int,int>
    bool intersect(const PQTree& other,const map<int,int> &otherindicesTothisindices);

    /**
     * Deterministic representation independent of the root and of the inner node
     * indices (only leaf indices are printed): two PQTrees on the same leaf indices
     * represent the same orders iff their canonicalID are equal.
     */
    [[nodiscard("for CxxWrap")]] string canonicalID() { return ((pc_tree::PCTree*) this)->uniqueID(pc_tree::uid_utils::leafToID); }
    /**
     * Number of children of each P-node, minus one at the root, as in possibleOrders:
     * #orders = 2^CNodeCount * prod of the factorials, computed exactly in Julia.
     */
    [[nodiscard("for CxxWrap")]] vector<int> pnodeChildCounts() const;
    /**
     * @param linear permutation of the n leaves 1..n (dummy leaf excluded)
     * @returns whether it is one of the linear orders of this PQTree
     */
    [[nodiscard("for CxxWrap")]] bool admits(vector<int> linear) const;

  };
}
  
