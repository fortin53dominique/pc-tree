#include <pctree/PCNode.h>
#include <pctree/PCTree.h>

#include <bandit/bandit.h>
#include <map>
#include <fstream>

using namespace std;
using namespace pc_tree;
using namespace snowhouse;
using namespace bandit;

std::string treeToString(const PCTree& tree) {
  std::stringstream ss;
  ss << tree;
  return ss.str();
}

map<int,pc_tree::PCNode*> leaf2node(const PCTree& tree) {
  map<int,pc_tree::PCNode*> mapping;
  for (auto leaf : tree.getLeaves()) 
    mapping.insert_or_assign(leaf->index(),leaf);
  
  return mapping;
}


template<class Iterable>
void checkOrder(std::vector<PCNode*>& nodes, Iterable iter, std::vector<int> ids) {
  size_t index = 0;
  for (PCNode* node : iter) {
    AssertThat(node, Equals(nodes.at(ids.at(index))));
    index++;
  }
  AssertThat(index, Equals(ids.size()));
}

bool makeConsecutive(PCTree& tree, std::initializer_list<int> listIndexes) {
  std::vector<PCNode*> restriction;
  restriction.reserve(listIndexes.size());
  for (int i : listIndexes) {
    auto it = tree.getLeaves().begin();
    std::advance(it, i);
    restriction.push_back(*it);
  }
  return tree.makeConsecutive(restriction);
}

void testFromString(PCTree& tree) {
  it("produces equivalent trees when constructed with fromString", [&]() {
    std::stringstream ss;
    ss << tree;
    PCTreeNodeArray<std::string> node_labels;
    PCTree copy(ss.str(), &node_labels, true);
    AssertThat(tree.uniqueID(uid_utils::nodeToID), Equals(copy.uniqueID(uid_utils::nodeToID)));
    FilteringPCTreeDFS dfs(tree, copy.getRootNode());
    for (PCNode* n : dfs) {
      AssertThat(node_labels[n], Equals(std::to_string(n->index())));
    }
  });
}

void testCopyCtor(PCTree& tree) {
  it("copies the tree correctly", [&]() {
    PCTreeNodeArray<PCNode*> map(tree);
    PCTree copy(tree, map, true);
    AssertThat(tree.uniqueID(uid_utils::leafToID), Equals(copy.uniqueID(uid_utils::leafToID)));
    FilteringPCTreeDFS dfs(tree, tree.getRootNode());
    for (PCNode* n : dfs) {
      AssertThat(map[n]->index(), Equals(n->index()));
    }
  });
}

void testLeafOrder(PCTree& tree) {
  it("considers the current leaf order a valid permutation", [&]() {
    std::vector<PCNode*> leafOrder;
    tree.currentLeafOrder(leafOrder);
    AssertThat(tree.isValidOrder(leafOrder), IsTrue());
  });
}

template<typename Iterable>
void testIterator(PCTree& tree, Iterable iterable) {
  PCTreeNodeArray<bool> visited(tree, false);

  size_t visitedLeafs = 0;
  size_t visitedPNodes = 0;
  size_t visitedCNodes = 0;
  for (PCNode* n : iterable) {
    AssertThat(visited[n], IsFalse());
    visited[n] = true;
    if (n->isLeaf()) {
      ++visitedLeafs;
    } else if (n->getNodeType() == PCNodeType::PNode) {
      ++visitedPNodes;
    } else {
      OGDF_ASSERT(n->getNodeType() == PCNodeType::CNode);
      ++visitedCNodes;
    }
  }
  AssertThat(visitedLeafs, Equals(tree.getLeafCount()));
  AssertThat(visitedPNodes, Equals(tree.getPNodeCount()));
  AssertThat(visitedCNodes, Equals(tree.getCNodeCount()));
}

void testIterators(PCTree& tree) {
  testIterator(tree, FilteringPCTreeDFS(tree, tree.getRootNode()));
  testIterator(tree, FilteringPCTreeBFS(tree, tree.getRootNode()));
}

void testGeneric(PCTree& tree) {
  testFromString(tree);
  testCopyCtor(tree);
  testLeafOrder(tree);
  testIterators(tree);
}

bool applyRestrictions(PCTree& t, std::initializer_list<std::initializer_list<int>> restrictions) {
  std::vector<PCNode*> leaves(t.getLeaves().begin(), t.getLeaves().end());
  for (auto restriction : restrictions) {
    std::vector<PCNode*> restrictionLeaves;
    for (int i : restriction) {
      restrictionLeaves.push_back(leaves.at(i));
    }
    if (!t.makeConsecutive(restrictionLeaves)) {
      return false;
    }
  }
  return true;
}

void testIntersection(int numLeaves, std::initializer_list<std::initializer_list<int>> restrictions1,
		      std::initializer_list<std::initializer_list<int>> restrictions2) {
  PCTree t1(numLeaves);
  PCTree t2(numLeaves);
  PCTreeNodeArray<PCNode*> mapLeaves(t2);
  auto it1 = t1.getLeaves().begin();
  auto it2 = t2.getLeaves().begin();
  for (int i = 0; i < numLeaves; i++) {
    AssertThat(it1, !Equals(t1.getLeaves().end()));
    AssertThat(it2, !Equals(t2.getLeaves().end()));
    mapLeaves[*it2] = *it1;
    ++it1;
    ++it2;
  }
  AssertThat(it1, Equals(t1.getLeaves().end()));
  AssertThat(it2, Equals(t2.getLeaves().end()));

  AssertThat(applyRestrictions(t1, restrictions1), IsTrue());
  AssertThat(applyRestrictions(t2, restrictions2), IsTrue());

  PCTree check(numLeaves);
  AssertThat(applyRestrictions(check, restrictions1), IsTrue());
  bool possibleCheck = applyRestrictions(check, restrictions2);

  bool possibleIntersection = t1.intersect(t2, mapLeaves);
  AssertThat(possibleIntersection, Equals(possibleCheck));
  if (possibleCheck) {
    AssertThat(t1.uniqueID(uid_utils::leafToID), Equals(check.uniqueID(uid_utils::leafToID)));
  }
}

go_bandit([]() {
#ifdef OGDF_DEBUG
  PCTREE_DEBUG_CHECK_FREQ = 1;
#endif
  describe("PCTree", []() {
    it("correctly handles PCTree article page 18", []() {
      PCTreeNodeArray<std::string> labels;
      ofstream pqrfig;
      map<int,PCNode*> leaves;
      vector<PCNode*> fullnodeorder;
      bool stagesuccess=false;

      PCTree pqr2("19:(7,8,9,23:(4,18:(5,6),24:(20:[10,11,12],22:[21:(15,16:(13,14)),17:(1,2),3])))",&labels,true,nullptr);
      AssertThat(pqr2.checkValid(), IsTrue());
      cout << pqr2.uniqueIDRooted() << endl;
      leaves=leaf2node(pqr2);
      pqrfig=std::ofstream("../out/pqr2.fig");
      if (pqrfig.is_open()) {
	pqr2.toFig(pqrfig);
	pqrfig.close();
      } else {
	cout << "failure pqrfig" << endl;
      }
      cout << "other layout done" << endl;
      PCTree::LoggingObserver pqr2observer;
      pqr2.addObserver(&pqr2observer);
      auto cl_5_12_14={leaves[5],leaves[12],leaves[14]};
      pqr2.resetTempData();
      pqr2.markFull(cl_5_12_14.begin(),cl_5_12_14.end(),&fullnodeorder);
      cout << "second markFull" << endl;
      stagesuccess=pqr2.makeFullNodesConsecutive();
      cout << "makeFullNodesConsecutive " << (stagesuccess ? "" : "un") << "successfull" << endl;
      pqrfig=std::ofstream("../out/pqr_5_12_14.fig");
      if (pqrfig.is_open()) {
	pqr2.toFig(pqrfig);
	pqrfig.close();
      } else {
	cout << "failure pqr5_12_14" << endl;
      }
      
      AssertThat(stagesuccess, IsFalse());

      PCTree pqr1("24:(23:(4,18:(5,6),19:(7,8,9)),20:[10,11,12],22:[21:(15,16:(13,14)),17:(1,2),3])",&labels,true,nullptr);
      AssertThat(pqr1.checkValid(), IsTrue());
      cout << pqr1.uniqueIDRooted() << endl;
      leaves=leaf2node(pqr1);
      pqrfig=std::ofstream("../out/pqr1.fig");
      if (pqrfig.is_open()) {
	pqr1.toFig(pqrfig);
	pqrfig.close();
      } else {
	cout << "failure pqrfig" << endl;
      }
      PCTree::LoggingObserver pqr1observer;
      pqr1.addObserver(&pqr1observer);
      auto cl_1_2_3_5_12={leaves[1],leaves[2],leaves[3],leaves[5],leaves[12]};
      pqr1.resetTempData();
      pqr1.markFull(cl_1_2_3_5_12.begin(),cl_1_2_3_5_12.end(),&fullnodeorder);
      cout << "first markFull" << endl;
      stagesuccess=pqr1.makeFullNodesConsecutive();
      cout << "makeFullNodesConsecutive " << (stagesuccess ? "" : "un") << "succesfull" << endl;
      pqrfig=std::ofstream("../out/pqr_1_2_3_5_12.fig");
      if (pqrfig.is_open()) {
	pqr1.toFig(pqrfig);
	pqrfig.close();
      } else {
	cout << "failure pqr1_2_3_5_12.fig" << endl;
      }
      AssertThat(stagesuccess, IsFalse());
    });
    
#ifdef Zanetti
    it("correctly handles the first case where JPPZanetti fails", []() {
      std::vector<PCNode*> leaves;
      PCTree tree(7, &leaves);
      AssertThat(tree.checkValid(), IsTrue());
      AssertThat(tree.uniqueID(uid_utils::nodeToPosition), Equals("7:(6, 5, 4, 3, 2, 1, 0)"));
      tree.makeConsecutive({leaves.at(4), leaves.at(5)});
      AssertThat(tree.checkValid(), IsTrue());
      AssertThat(tree.uniqueID(uid_utils::nodeToPosition),
		 Equals("8:(7:[5, 4], 6, 3, 2, 1, 0)"));
      tree.makeConsecutive({leaves.at(3), leaves.at(4), leaves.at(5)});
      AssertThat(tree.checkValid(), IsTrue());
      AssertThat(tree.uniqueID(uid_utils::nodeToPosition),
		 Equals("9:(8:[7:[5, 4], 3], 6, 2, 1, 0)"));
      tree.makeConsecutive({leaves.at(0), leaves.at(1)});
      AssertThat(tree.checkValid(), IsTrue());
      AssertThat(tree.uniqueID(uid_utils::nodeToPosition),
		 Equals("10:(9:[8:[5, 4], 3], 7:[1, 0], 6, 2)"));
      tree.makeConsecutive({leaves.at(1), leaves.at(2)});
      AssertThat(tree.checkValid(), IsTrue());
      AssertThat(tree.uniqueID(uid_utils::nodeToPosition),
		 Equals("10:[9:[8:[5, 4], 3], 7:[2, 1, 0], 6]"));
      tree.makeConsecutive({leaves.at(2), leaves.at(3), leaves.at(4), leaves.at(5)});
      AssertThat(tree.checkValid(), IsTrue());
      AssertThat(tree.uniqueID(uid_utils::nodeToPosition),
		 Equals("9:[6, 8:[7:[5, 4], 3], 2, 1, 0]"));
      tree.makeConsecutive({leaves.at(3), leaves.at(4), leaves.at(5), leaves.at(6)});
      AssertThat(tree.checkValid(), IsTrue());
      AssertThat(tree.uniqueID(uid_utils::nodeToPosition),
		 Equals("9:[6, 8:[7:[5, 4], 3], 2, 1, 0]"));
      tree.makeConsecutive({leaves.at(3), leaves.at(4)});
      AssertThat(tree.checkValid(), IsTrue());
      AssertThat(tree.uniqueID(uid_utils::nodeToPosition),
		 Equals("8:[6, 7:[5, 4, 3], 2, 1, 0]"));
      tree.makeConsecutive({leaves.at(2), leaves.at(3), leaves.at(4), leaves.at(5)});
      AssertThat(tree.checkValid(), IsTrue());
      AssertThat(tree.uniqueID(uid_utils::nodeToPosition),
		 Equals("8:[6, 7:[5, 4, 3], 2, 1, 0]"));
    });
#endif
  });

 });
