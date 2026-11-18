#include "pqtree.h"
#include <pctree/PCTree.h>
#include <vector>       // std::vector
#include <algorithm>    // std::find...
#include <algorithm>    // std::find...
#include <iostream>    // cout
#include <variant>
#include <set>
 
using namespace std;

string PQTree::indexLeaf(string txt,bool print_leaves) const {
  stringstream sb;
  sb<< txt;
  if (print_leaves) for (auto it=index2leaf.begin();it!=index2leaf.end();it++)
		      sb << it->first << "=>" << *(it->second) << endl;
  sb << ", dummy " << dummy << endl;
  return sb.str();
}

/**
   Trivial PQTree => single PNode (index 0) with n leaves with Ids from 1 to n-1
   * @param mark is index of dummy leaf; if <=0 defaults to maximum index of leaves.
   * @param added if any all PCNode leaves
*/

PQTree::PQTree(int n) : pc_tree::PCTree(n+1,nullptr) {
  perm.resize(n+1); // for linear ordering enumerate
  dummy=n+1;
  // const pc_tree::IntrusiveList<pc_tree::PCNode>& L=((pc_tree::PCTree*) this)->getLeaves();
  auto L=((pc_tree::PCTree*) this)->getLeaves();
  for (auto it=L.begin();it!=L.end();it++) {
    pc_tree::PCNode* leaf=*it;
    //pc_tree::PCNode* leafptr=make_shared<pc_tree::PCNode>(*it,fake_delete);
    size_t leafindx=leaf->index();
    index2leaf[leafindx]=leaf;
  }
  pqlog() << indexLeaf("trivial PQTree",false);
}
/**
   PCtree from string (see PCTree for parsing the string)
   ORIGINAL leaves reordered by ascending ordering of Ids in string 
   * @param mark is index of dummy leaf; if <0 defaults to maximum index of leaves.
   * @param keep_ids defaults to true to keep IDs from string txt.
   */
PQTree::PQTree(string txt, int mark,bool keep_ids,pc_tree::PCTreeNodeArray<string>* nodeLabels) 
  : pc_tree::PCTree(txt,nodeLabels,keep_ids) {
  int n=getLeafCount();
  perm.resize(n); // for permutation enumerate starting with 1
  dummy=-1;
  auto L=((pc_tree::PCTree*) this)->getLeaves();
  for (auto it=L.begin();it!=L.end();it++) {
    pc_tree::PCNode* leafptr=*it;
    //pc_tree::PCNode* leafptr=make_shared<pc_tree::PCNode>(*it,fake_delete);
    size_t leafindx=leafptr->index();
    if (leafindx==mark)
      dummy=leafindx;
    index2leaf[leafindx]=leafptr;
  }
  pqlog() << indexLeaf("PQTree from string",false);
}

pc_tree::PCTreeNodeArray<pc_tree::PCNode*> PQTree::nodeMapping() {
  return pc_tree::PCTreeNodeArray<pc_tree::PCNode*>(*this); // not (PCTree)*this: a shallow temporary copy
}


 /**
 * Copy a PCTree.
 * @param other The PCTree to copy.
 * @param mark leaf in other PCTree to be the mark in new PQTree.
 * @param nodeMapping Will be assigned a mapping from the nodes of \p other to the newly created nodes in this tree.
 */
PQTree::PQTree(const pc_tree::PCTree& other,pc_tree::PCTreeNodeArray<pc_tree::PCNode*>& nodeMapping,int markinother,bool keep_ids)
  : pc_tree::PCTree(other,nodeMapping,keep_ids) {
  pqlog() << "PCTree to PQTree" << endl;
  int n=getLeafCount();
  assert(n==other.getLeafCount());
  perm.resize(n);
  // trivial mapping other -> pct1
  auto L1= getLeaves();
  auto it1 = L1.begin();
  auto L2 = other.getLeaves();
  for (auto it2=L2.begin();it2!=L2.end();it2++,it1++) {
    pc_tree::PCNode *leaf2=*it2;
    pc_tree::PCNode *leaf1=nodeMapping[leaf2];
    //pc_tree::PCNode* leaf1ptr=make_shared<pc_tree::PCNode>(leaf1,fake_delete);
    size_t indx1=leaf1->index(),indx2=leaf2->index();
    //pqlog() << *leaf2 << " --->" << *leaf1 << " ==  " << indx2 << "-->" << indx1 << endl;
    index2leaf[indx1]=leaf1; 
    if (indx2==markinother)
      dummy=indx1;
  }
  assert(it1==L1.end());
  assert(dummy>=0);
  assert(checkValid());
  pqlog() << indexRooted() << " dummy " << dummy <<endl;
}
  

PQTree::PQTree(const PQTree& other,pc_tree::PCTreeNodeArray<pc_tree::PCNode*>& nodeMapping,bool keep_ids)
  : PQTree((const pc_tree::PCTree &)other,nodeMapping,other.dummy,keep_ids) {
  pqlog() << "copy PQTree " << indexRooted() << " " << dummy << endl;
}

/**
 * Factory for copy constructor independent of NodeMapping (CxxWrap interface deficient) 
 */
PQTree PQTree::copy(bool keep_ids) {
  // Deep copy through the PCTree copy constructor with a node mapping.
  // (PCTree's implicit copy constructor is shallow: the copy shares the nodes of
  // *this and destroys them when it goes out of scope.)
  pc_tree::PCTreeNodeArray<pc_tree::PCNode*> nodeMapping(*this,nullptr);
  return PQTree(*this,nodeMapping,keep_ids); // returned prvalue: no further copy
}

vector<int> PQTree::currentLeafOrder(bool isrotate) {
  vector<pc_tree::PCNode*> leaves=((pc_tree::PCTree*) this)->currentLeafOrder();
  vector<int>::iterator itmark=perm.end(),itperm=perm.begin();
  for (auto itleaf=leaves.begin();itleaf!=leaves.end();itleaf++) {
    pc_tree::PCNode *leaf=*itleaf;
    int leafindx=leaf->index();
    if (leafindx==dummy)
      itmark=itperm;
    *itperm++=leafindx;
  }
  if (isrotate and itmark != perm.end())  // shift circular mark to end
    rotate(perm.begin(), itmark + 1, perm.end());
  return perm;
}

/**
   index of leaves starts with 1. List do not exist in Julia
*/
bool PQTree::listConsecutive(initializer_list<int> consecutiveLeaves) {
  vector<pc_tree::PCNode*> consleaves; //PCTree
  consleaves.reserve(consecutiveLeaves.size());
  for (size_t leafindx : consecutiveLeaves) {
    auto it=index2leaf.find(leafindx);
    if (it!=index2leaf.end()) {
      pc_tree::PCNode* leaf=it->second;
      //pc_tree::PCNode* leafptr=make_shared<pc_tree::PCNode>(it->second,fake_delete);
      //pqlog() << leafindx << " " << *leaf << endl;
      consleaves.push_back(leaf);
    }
  }
  bool feasible=makeConsecutive(consleaves);//PCTree
  assert(checkValid());
  return feasible;
}

/**
   index of leaves starts with 1.
*/
bool PQTree::vectorConsecutive(vector<int> consecutiveLeaves) { 
  vector<pc_tree::PCNode*> consleaves; //PCTree
  consleaves.reserve(consecutiveLeaves.size());
  for (size_t leafindx : consecutiveLeaves) {
    auto it=index2leaf.find(leafindx);
    if (it!=index2leaf.end()) {
      pc_tree::PCNode* leaf=it->second;
      //pc_tree::PCNode* leafptr=make_shared<pc_tree::PCNode>(it->second,fake_delete);
      //pqlog() << leafindx << " " << *leaf << endl;
      consleaves.push_back(leaf);
    }
  }
  bool feasible=makeConsecutive(consleaves);//PCTree
  assert(checkValid());
  return feasible;
}

vector<string> PQTree::getRestrictions(int fixedLeaf) const {
  auto it=(fixedLeaf<0) ? index2leaf.end() : index2leaf.find(fixedLeaf);
  pc_tree::PCNode* leaf=(it==index2leaf.end()) ? nullptr : it->second;
  vector<vector<pc_tree::PCNode*>> restrict;
  ((pc_tree::PCTree*) this)->getRestrictions(restrict,leaf);
  vector<string> restring;
  for (auto v : restrict) {
    vector<int> leaves;
    stringstream sb;
    sb << "{";
    bool space=false;
    for (auto node : v) {
      auto it=index2leaf.find(node->index());
      assert(it!=index2leaf.end() and it->second==node);
      if (space) sb << ",";
      else space=true; 
      sb<< to_string(it->first);
    }
    sb<<"}";
    restring.emplace_back(sb.str());
  }
  return restring;
}

/**
 * @param order is permutation of all leaves in PCTree (dummy included)
 */
bool PQTree::isCircularOrder(vector<int> order) const {
  vector<pc_tree::PCNode*> leaforder; //PCTree
  for (size_t leafindx : order) {
    auto it=index2leaf.find(leafindx);
    if (it!=index2leaf.end()) {
      pc_tree::PCNode* leaf=it->second;
      //pc_tree::PCNode* leafptr=make_shared<pc_tree::PCNode>(it->second,fake_delete);
      pqlog() << leafindx << " " << *leaf << endl;
      leaforder.push_back(leaf);
    }
  }
  pqlog() << "dummy " << dummy  << endl;
  for (auto it=leaforder.begin();it!=leaforder.begin();it++) {
    pc_tree::PCNode* leaf=*it;
    pqlog() << leaf->index() << "=>" << leaf << endl;
  }
  return ((pc_tree::PCTree*) this)->isValidOrder(leaforder);
}


string PQTree::indexRooted() { // default printNode,compareNodes 
  assert(checkValid());
  return ((pc_tree::PCTree*)this)->uniqueIDRooted();
}

/**
 * Check PCTree first then index2leaf mapping of PQTree
 */
bool PQTree::checkValid() const {
  pc_tree::PCTree* pct=(pc_tree::PCTree*) this;
  bool pqtvalid=pct->checkValid(true);
  if (!pqtvalid) return pqtvalid;
  // lasy check index2leaf
  auto L=getLeaves();
  for (auto it=L.begin();it!=L.end();it++) {
    pc_tree::PCNode *leaf=*it;
    size_t indx=leaf->index();
    pqlog() << *leaf << endl;
    auto itmap=index2leaf.find(indx);
    bool found=itmap!=index2leaf.end();
    if (found) {
      pc_tree::PCNode *leafmap=itmap->second;
      if (leaf!=leafmap) {
	pqtvalid=false;
	pqlog() << "bad leaf index " << indx << endl;
      }
    } else pqlog() << indx << " not found in indx2leaf" << endl; 
  }
  if (!pqtvalid)
    pqlog() << indexLeaf("failure\n",true) << endl;
  return pqtvalid;
}
     
/**
 * mapping index of other PQTree leaves to index of this PQTree leaves (dummy included).
 * otherindices[i] maps to indices[i]. CXxxWrap could not handle map<int,int> to Dict{Int32,Int32} easily.
 */
bool PQTree::inter(const PQTree& other,const vector<int> &otherindices, const vector<int> &indices) {
  //assert(other.checkValid());
  pc_tree::PCTreeNodeArray<pc_tree::PCNode*> other2pct((pc_tree::PCTree&)other,nullptr);
  //other index == pct index
  pc_tree::PCTree pct((pc_tree::PCTree&)other,other2pct,true); //pct modified by intersect
  pc_tree::PCTreeNodeArray<pc_tree::PCNode*> pct2this(pct,nullptr);
  assert(pct.checkValid());
  pqlog() << "PCTree other" << pct.uniqueIDRooted() << " valid" << endl;
  // trivial mapping between pct indices and this indices for leaves
  int sz =0;
  for (auto& [pctindx,othernode] : other.index2leaf) { // pctindx==otherindx
    auto it=index2leaf.find(pctindx); 
    if (it!=index2leaf.end()) {
      pc_tree::PCNode* leaf=it->second;
      pqlog() << pctindx << "," << othernode->index() << "->" << leaf->index() << endl;
      assert(pctindx==leaf->index());
      pc_tree::PCNode* pctleaf=other2pct[othernode];
      assert(pctleaf!=nullptr);
      pct2this[pctleaf]=leaf;
      sz++;
    }
    else
      pqlog() << pctindx << " not found in this PQTree" << endl;
  }  
  set<pc_tree::PCNode*> prevleaf,curleaf;
  int m=min(otherindices.size(),indices.size());
  for (int i=0;i<m;i++) {
    auto itother=other.index2leaf.find(otherindices[i]); 
    auto it=index2leaf.find(indices[i]);
    if (itother!=other.index2leaf.end() && it!=index2leaf.end()) {
      // leaf correspondence found
      pc_tree::PCNode* leaf=it->second, *pctleaf=other2pct[itother->second];
      assert(pctleaf!=nullptr);
      pc_tree::PCNode *oldleaf=pct2this[pctleaf];
      prevleaf.insert(oldleaf);
      pct2this[pctleaf]=leaf;
      curleaf.insert(leaf);
    }
    else
      pqlog() << "bad indices correspondence " << otherindices[i] << "->" << indices[i] << endl;
  }
  // Check one to one mapping of leaves, namely prevleaf==curleaf
  set<pc_tree::PCNode*> diff;
  set_symmetric_difference(prevleaf.begin(),prevleaf.end(),curleaf.begin(),curleaf.end(),inserter(diff,diff.begin()));
  assert(diff.size()==0);
  pqlog() << "map other to this  size " << sz << endl;
  bool feasible=((pc_tree::PCTree*)this)->intersect(pct,pct2this);
  if (feasible)
    assert(checkValid());
  return feasible;
}

/**
 * intersect this with other PQTree providing a mapping of other leaves'indices to this leaves'indices.
 */
bool PQTree::intersect(const PQTree& other,const map<int,int> &otherindicesTothisindices) {
  int n=getLeafCount();
  assert(n==index2leaf.size() and n==other.getLeafCount() and n==other.index2leaf.size());
  vector<int> otherindices, indices;
  for (const auto& [otherindx, indx] :  otherindicesTothisindices) {
    otherindices.push_back(otherindx);
    indices.push_back(indx);
  }
  return inter(other,otherindices,indices);
}
vector<int> PQTree::pnodeChildCounts() const {
  vector<int> counts;
  for (pc_tree::PCNode* node : innerNodes()) {
    if (node->getNodeType() == pc_tree::PCNodeType::PNode) {
      int children = node->getChildCount();
      if (node == getRootNode())
        children -= 1; // circular shifts are not counted
      counts.push_back(children);
    }
  }
  return counts;
}

bool PQTree::admits(vector<int> linear) const {
  if (linear.size() + 1 != index2leaf.size())
    return false;
  vector<pc_tree::PCNode*> leaforder;
  leaforder.reserve(index2leaf.size());
  set<int> seen;
  for (int leafindx : linear) {
    auto it = index2leaf.find(leafindx);
    if (it == index2leaf.end() or leafindx == dummy or !seen.insert(leafindx).second)
      return false;
    leaforder.push_back(it->second);
  }
  leaforder.push_back(index2leaf.at(dummy)); // the dummy leaf closes the linear order
  return isValidOrder(leaforder);
}

/**
   CxxWrap julia interface
   avoid overloading for method 
// JLCXX_MODULE init_pqtree_module(jlcxx::Module& mod)
*/
JLCXX_MODULE define_julia_module_pqtree(jlcxx::Module& pq_tree) {
  pq_tree.add_type<PQTree>("PQTree")
    //.constructor()
    .constructor<int>()
    .constructor<PQTree>()
    .constructor<string,int>()
    .method("checkValid", &PQTree::checkValid) // for Julia debug
    .method("firstEmbedding", &PQTree::firstEmbedding) // for Julia iterator
    .method("nextEmbedding", &PQTree::nextEmbedding)   // for Julia iterator
    // .method("listConsecutive", &PQTree::listConsecutive) // Lists do not exist in Julia
    .method("makeConsecutive", &PQTree::vectorConsecutive)
    .method("getRestrictions",&PQTree::getRestrictions)
    .method("currentLeafOrder", &PQTree::currentLeafOrder)
    .method("LeafCount", [](const PQTree& t) { return t.getLeafCount(); }) // the PCNode* subtree argument is not exposed to Julia
    .method("PNodeCount", [](const PQTree& t) { return t.getPNodeCount(); }) // the PCNode* subtree argument is not exposed to Julia
    .method("CNodeCount", [](const PQTree& t) { return t.getCNodeCount(); }) // the PCNode* subtree argument is not exposed to Julia
    .method("copy", &PQTree::copy)
    .method("isTrivial", &PQTree::isTrivial)
    .method("indexLeaf", &PQTree::indexLeaf)
    .method("indexRooted", &PQTree::indexRooted)
    .method("isCircularOrder", &PQTree::isCircularOrder)
    .method("mark", &PQTree::mark) // #dummy leaf
    .method("indices", &PQTree::PCindices) // #index of all leaves (dummy included)
    .method("orders", &PQTree::orders) // #permutations
    .method("intersect", &PQTree::inter)
    .method("canonicalID", &PQTree::canonicalID)
    .method("pnodeChildCounts", &PQTree::pnodeChildCounts)
    .method("admits", &PQTree::admits);
  pq_tree.method("setVerbose", [](bool verbose) { std::pqtreeVerbose() = verbose; });
  
}



