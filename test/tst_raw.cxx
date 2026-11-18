#include <pctree/PCTree.h>
#include <pctree/PCNode.h>
#include <initializer_list>          // std::map
#include <pctree/PCPolarData.h>
#include <utility>       // std::pair
#include <map>       // std::vector
#include <vector>       // std::vector
#include <iostream>     // cout
#include <fstream> // ofstream

using namespace std;

/**
 * @param listindexes relative ordering in leaves starting from 1
 */
bool makeConsecutive(pc_tree::PCTree& tree, initializer_list<int> listIndexes) {
  vector<pc_tree::PCNode*> leaves;
  tree.currentLeafOrder(leaves);
  sort(leaves.begin(), leaves.end(), pc_tree::uid_utils::compareNodesByID);
  vector<pc_tree::PCNode*> restriction;
  restriction.reserve(listIndexes.size());
  for (int i : listIndexes) {
    auto it = leaves.begin()-1;
    advance(it, i);
    restriction.push_back(*it);
    cout << i << "->" << restriction.back() << endl;
  }
  return tree.makeConsecutive(restriction);
}

int main( ) {
  vector<string> strs;
  pc_tree::PCTree pct;
  pc_tree::PCTreeNodeArray<std::string>  *labels=new pc_tree::PCTreeNodeArray<std::string>();
  vector<pc_tree::PCNode*> leaves;
  //pct=pc_tree::PCTree("0:(25:[16, 3], 24:[17, 14], 23:(19, 15, 11, 7), 22:[13, 9], 21:[18, 2], 20, 12, 10, 8, 6, 5, 4, 1)");
  //cout << labels <endl;
  //cout << pct.uniqueIDRooted() << endl;
  strs.push_back("0:(25:[16, 3], 24:[17, 14], 23:(19, 15, 11, 7), 22:[13, 9], 21:[18, 2], 20, 12, 10, 8, 6, 5, 4, 1)");
  strs.push_back("0:(25:(19, 10, 7, 6), 24:[15, 4], 23:(9, 5, 3), 22:(17, 14, 13), 21:[16, 1], 20, 18, 12, 11, 8, 2)");
  strs.push_back("0:(24:[16, 1], 23:[9, 5], 22:(19, 15, 11, 10, 7, 6, 4), 21:[12, 2], 20, 18, 17, 14, 13, 8, 3)");
  strs.push_back("0:(25:[19, 5], 24:(18, 13, 12, 9), 23:[17, 2], 22:(16, 14, 8, 3), 21:[7, 6], 20, 15, 11, 10, 4, 1)");		 
  strs.push_back("0:(25:[19, 13], 24:[10, 4], 23:(16, 15, 11, 3, 1), 22:(18, 17, 14, 12, 8, 2), 21:[7, 6], 20, 9, 5)");
  strs.push_back("0:(23:[10, 7], 22:(18, 15, 12, 11), 21:(13, 9, 5), 20, 19, 17, 16, 14, 8, 6, 4, 3, 2, 1)");
  strs.push_back("0:(24:[19, 6], 23:(16, 8, 3, 1), 22:(18, 12, 11), 21:(15, 13, 4), 20, 17, 14, 10, 9, 7, 5, 2)");
  strs.push_back("0:(23:(19, 11, 7, 4), 22:(17, 16, 3, 1), 21:(13, 9, 5), 20, 18, 15, 14, 12, 10, 8, 6, 2)");
  strs.push_back("0:(24:[19, 13], 23:(15, 4, 3), 22:[16, 1], 21:(18, 17, 14, 12, 8, 2), 20, 11, 10, 9, 7, 6, 5)");
  strs.push_back("0:(23:(19, 18, 13, 12, 9, 5, 2), 22:[14, 3], 21:(15, 11, 4), 20, 17, 16, 10, 8, 7, 6, 1)");
  strs.push_back("0:(23:(18, 13, 12, 9), 22:(17, 14, 8, 3, 2, 1), 21:[7, 6], 20, 19, 16, 15, 11, 10, 5, 4)");
  strs.push_back("0:(24:[15, 11], 23:(19, 7, 6), 22:(16, 9, 5, 3, 1), 21:(17, 14, 13), 20, 18, 12, 10, 8, 4, 2)");
  strs.push_back("0:(25:(19, 9, 5), 24:[15, 11], 23:(16, 3, 1), 22:(14, 8, 7), 21:(18, 12, 6, 2), 20, 17, 13, 10, 4)");
  strs.push_back("0:(25:(16, 3, 1), 24:[7, 6], 23:(15, 11, 10, 4), 22:(13, 9, 5), 21:(18, 12, 2), 20, 19, 17, 14, 8)");
  strs.push_back("0:(23:[9, 5], 22:(18, 13, 12, 2), 21:(17, 14, 3, 1), 20, 19, 16, 15, 11, 10, 8, 7, 6, 4)");
  strs.push_back("0:(25:[3, 1], 24:[17, 14], 23:[7, 4], 22:[13, 9], 21:[18, 2], 20, 19, 16, 15, 12, 11, 10, 8, 6, 5)");
  strs.push_back("0:(27:[16, 1], 26:(10, 7, 6), 25:[15, 11], 24:[14, 8], 23:[9, 5], 22:(18, 12, 2), 21:[13, 3], 20, 19, 17, 4)");
  strs.push_back("0:(25:[15, 11], 24:(19, 7, 6), 23:[9, 5], 22:(17, 14, 13), 21:[16, 1], 20, 18, 12, 10, 8, 4, 3, 2)");
  strs.push_back("0:(24:(13, 9, 5), 23:(17, 15, 14, 11, 10, 4, 2), 22:(8, 3, 1), 21:[18, 12], 20, 19, 16, 7, 6)");
  strs.push_back("0:(24:<13, 9, 5>, 23:(17, 15, 14, 11, 10, 4, 2), 22:<8, 3, 1>, 21:[18, 12], 20, 19, 16, 7, 6)");
  pc_tree::PCTree pqr("24:(23:(4,18:(5,6),19:(7,8,9)),20:[10,11,12],22:[21:(15,16:(13,14)),17:(1,2),3])",nullptr,true,nullptr);
  vector<unique_ptr<pc_tree::PCTree>> pqts;
  int i=0;
  for (string str : strs) {
    //pc_tree::PCTree pqt(str,nullptr,true); // keep id
    pc_tree::PCTree pqt(str); // keep id by default
    cout << ++i << "-th string " << str << endl;
    cout << i << "-th PCT " <<pqt.uniqueIDRooted() << endl;
    cout << i << "-th PCT RNode " <<pqt.getRNodeCount() << endl;
    pqts.push_back(unique_ptr<pc_tree::PCTree>(&pqt));
    cout <<  " pushed " <<pqts.back()->uniqueIDRooted() << endl;
  }
  cout << "push done" << endl;
  cout <<  " pqr " << pqr.uniqueID() << endl;
  pqr.currentLeafOrder(leaves);
  cout <<  " leaforder "  << endl;
  for (auto leaf : leaves) {
    cout << *leaf << ",";
  }
  cout << endl;
  pc_tree::FilteringPCTreeDFS selbfs=pqr.CNodes();
  pc_tree::PCNode* cnode;
  cout << "C nodes" << endl;
  for (auto node : selbfs) {
    cnode=node;
    cout << *node << endl;
  }
  cout << endl;
  cout << *cnode << " nodes " << "(" << pqr.getNodeCount(cnode) << "," << pqr.getInnerNodeCount(cnode) << ") (" << pqr.getLeafCount(cnode) << "," <<pqr.getPNodeCount(cnode) << "," << pqr.getRNodeCount(cnode) << "," << pqr.getCNodeCount(cnode) << ")" << endl;
  cout << " P nodes" << endl;
  pc_tree::FilteringPCTreeDFS seldfs=pqr.PNodes(cnode);
  for (auto node : seldfs) {
    cout << *node << endl;
  }
  cout << endl;
  pc_tree::IntrusiveList<pc_tree::PCNode> listleaves=pqr.getLeaves();
  // cout <<  " listleaf "  << endl;
  // for (auto leaf : listleaves) {
  //   cout << leaf << ",";
  // }
  // cout << endl;
  cout << "root  " << pqr.getRootNode() << "(" << pqr.getNodeCount() << "," << pqr.getInnerNodeCount() << ") (" << pqr.getLeafCount() << "," <<pqr.getPNodeCount() << "," << pqr.getRNodeCount() << "," << pqr.getCNodeCount() << ")" << endl;
  cout <<endl;
  std::ofstream pqrfig;
  pqrfig=std::ofstream("../out/pqr.fig");
  if (pqrfig.is_open()) {
    pqr.toFig(pqrfig);
    pqrfig.close();
  } else {
    cout << "failure pqrfig" << endl;
  }
  bool stagesuccess=false;
  pc_tree::PCTree::LoggingObserver pqrobserver;
  pqr.addObserver(&pqrobserver);
  cout << "observer added " << endl;
  std::map<int,pc_tree::PCNode*> leaf2node;
  for (auto leaf:pqr.getLeaves()) 
    leaf2node.insert_or_assign(leaf->index(),leaf);
  // leaves by their true indices

  auto cl_1_2_3_5_12={leaf2node[1],leaf2node[2],leaf2node[3],leaf2node[5],leaf2node[12]};
  pqr.resetTempData();
  pqr.markFull(cl_1_2_3_5_12.begin(),cl_1_2_3_5_12.end(),nullptr);
  cout << "markFull" << endl;
  stagesuccess=pqr.makeFullNodesConsecutive();
  cout << "makeFullNodesConsecutive " << (stagesuccess ? "" : "un") << "succesfull" << endl;


  //pqrobserve.makeConsecutiveDone(pqr,PCTree& tree, Stage stage, bool success)
  pqrfig=std::ofstream("../out/pqr_1_2_3_5_12.fig");
  if (pqrfig.is_open()) {
    pqr.toFig(pqrfig);
    pqrfig.close();
  } else {
    cout << "failure pqr1_2_3_5_12.fig" << endl;
  }
 
  auto cl_5_12_14={leaf2node[5],leaf2node[12],leaf2node[14]};
  pqr.resetTempData();
  pqr.markFull(cl_5_12_14.begin(),cl_5_12_14.end(),nullptr);
  cout << "markFull" << endl;
  stagesuccess=pqr.makeFullNodesConsecutive();
  cout << "makeFullNodesConsecutive " << (stagesuccess ? "" : "un") << "succesfull" << endl;

  pqrfig=std::ofstream("../out/pqr_5_12_14.fig");
  if (pqrfig.is_open()) {
    pqr.toFig(pqrfig);
    pqrfig.close();
  } else {
    cout << "failure pqr5_12_14" << endl;
  }


  cout << "tst done" << endl;
  return 0;
}

