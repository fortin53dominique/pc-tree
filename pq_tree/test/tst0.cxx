#include "pqtree.h"
#include <vector>       // std::vector
#include <iostream>    // cout

using namespace std;
int main( )

{

  //initializer_list<int> vec={4,1,3};
  vector<int> vec={4,1,3};
  PQTree pqt=PQTree(5);           
  vector<int>* perm=pqt.permutation();
  bool success;
  success=pqt.vectorConsecutive(vec);
  cout << "list/vec {4,1,3} to consecutive " << success << endl;
  pqt.firstEmbedding();
  do {
    pqt.currentLeafOrder();
    cout << "[";
    for (vector<int>::iterator itvec=perm->begin();itvec!= perm->end();itvec++)
      cout << *itvec << "," ;
    cout << "]" << endl;
  } while (pqt.nextEmbedding());
  /*
  success=pqt.listConsecutive({1,2});
  cout << " list {1,2} to consecutive " << success << endl;
  */
  //initializer_list<int> cons={2,3};
  vector<int> cons={2,3};
  success=pqt.vectorConsecutive(cons);
  cout << " vector {2,3} to consecutive " << success << endl;
  pqt.firstEmbedding();
  do {
    pqt.currentLeafOrder();
    cout << "[";
    for (vector<int>::iterator itvec=perm->begin();itvec!= perm->end();itvec++)
      cout << *itvec << "," ;
    cout << "]" << endl;
  } while (pqt.nextEmbedding());
  cout << "===11111111=====" << endl;
  
  pc_tree::PCTree pct1(10);
  pc_tree::PCTree pct2("0:(14:[15:(6, 5), 4, 3, 2, 1], 10, 9, 8, 7)",nullptr,true);
  cout << pct2.uniqueIDRooted() << endl;

  pc_tree::PCTreeNodeArray<pc_tree::PCNode*> leafMap2(pct1);
  cout << "copy constructor" << endl;
  //pc_tree::PCTree pct(pct2,&&pc_tree::PCTreeNodeArray<pc_tree::PCNode*>(pct2),true);
  pc_tree::PCTree pct(pct2,leafMap2,true);
  string str=pct.uniqueIDRooted();
  cout << str << endl;
  PQTree p2(pct,leafMap2,2);
  str=p2.uniqueIDRooted();
  cout << str << endl;
  cout << "copy PQTree constructor" << endl;
  PQTree P2=p2.copy();
  str=P2.indexRooted();
  cout << str << endl;
  unique_ptr<pc_tree::PCTreeNodeArray<pc_tree::PCNode*>> ptr(nullptr);
  if (ptr!=nullptr)
    cout << "node mapping exists" << endl;
  ptr=nullptr;
  if (ptr==nullptr)
    cout << "NO node mapping" << endl;
   
  exit(0);
  // trivial mapping pct2 -> pct1
  auto L1= pct1.getLeaves();
  auto it1=L1.begin();
  auto L2 = pct2.getLeaves();
  for (auto it2=L2.begin();it2!=L2.end();it2++,it1++) {
    pc_tree::PCNode *leaf1=*it1,*leaf2=*it2;
    leafMap2[leaf2] = leaf1;
    cout << leaf2->index() << "=>" << leaf1->index() << ",";
  }
  cout << endl;
  assert(it1==L1.end());

  cout << "pct2" << endl;
  for (auto it2=L2.begin();it2!=L2.end();it2++) {
    pc_tree::PCNode *leaf2=*it2;
    cout << leaf2->index() << "=>" << leafMap2[leaf2] << endl;
  }
  cout << endl;
  cout << "pct2 permutations=====" << endl;
  pct2.firstEmbedding();
  do {
    vector<pc_tree::PCNode*> vnode=pct2.currentLeafOrder();
    cout << "[";
    for (auto itvec=vnode.begin();itvec!= vnode.end();itvec++) {
      pc_tree::PCNode *node=*itvec;
      cout << node->index() << "," ;
    }
    cout << "]" << endl;
  } while (pct2.nextEmbedding());
  cout << pct2.getLeafCount() <<  " pct2 cnt " << pct2.possibleOrders<int64_t>() << endl;
  cout << "pqt2" << endl;
  PQTree pqt2(pct2,leafMap2,2);
  cout << "===pqt2=========" << endl;
  cout << "PC indices " << endl;
  for (int pcindx: pqt2.PCindices())
    cout << pcindx << " ";
  cout << endl;
  pqt2.firstEmbedding();
  do {
    vector<int> p=pqt2.currentLeafOrder();
    cout << "[";
    for (int indx : p)
      cout << indx << '(' << pqt2.PCindex(indx) << ")," ;
    cout << "]" << endl;
  } while (pqt2.nextEmbedding());
  cout << pqt2.getLeafCount() <<  " pqt2 cnt " << pqt2.possibleOrders<int64_t>() << " dummy " << endl;
  cout << "====22222222222222222222222========" << endl;
  cout << "pct2 leaves before intersect " << endl;

  success=pct1.intersect(pct2, leafMap2);
  cout << "intersect " << success << endl;
  cout << "pct2 leaves after intersect " << endl;
  auto L=pct2.getLeaves();
  for (auto it=L.begin();it!=L.end();it++) {
    pc_tree::PCNode* leaf=*it;
    cout << leaf->index() << endl;
  }
  cout << "====22222222222222222222222========" << endl;
  pct1.firstEmbedding();
  do {
    vector<pc_tree::PCNode*> vnode=pct1.currentLeafOrder();
    cout << "[";
    for (auto itvec=vnode.begin();itvec!= vnode.end();itvec++) {
       pc_tree::PCNode *node=*itvec;
       cout << node->index() << "," ;
    }
    cout << "]" << endl;
  } while (pct1.nextEmbedding());
  cout << pct1.getLeafCount() <<  " pct1 intersect pct2 cnt" << pct2.possibleOrders<int64_t>()  << endl;
  cout << "====333333========" << endl;
  // //PQTree pqt2(pct2,leafMap2inter);
  // for (int i=0;i<pqt2.getLeafCount();i++)
  //   cout << i << "=>" << leafMap2inter[i] <<  endl;
  // cout << "====44444444444========" << endl;
  
  // perm=pqt2.permutation();
  // cout << "pqt2 " << endl;
  // pqt2.firstEmbedding();
  // do {
  //   pqt2.currentLeafOrder();
  //   cout << "[";
  //   for (int p : *perm)
  //     cout << p << "," ;
  //   cout << "]" << endl;
  // } while (pqt2.nextEmbedding());
  // cout << pqt2.orders() << endl;
  // cout << "====5========" << endl;
  // pc_tree::PCTreeNodeArray<pc_tree::PCNode*> leafMap1(pct1);
  
  // for (int i=0;i<pct1.getLeafCount();i++)
  //   cout << i << "=>" << leafMap1[i] << endl;
  // cout << "====44444444444========" << endl;
  // PQTree pqt1(pct1,leafMap1,-1);
  // perm=pqt1.permutation();
  // cout << "pqt1 " << endl;
  // pqt1.firstEmbedding();
  // do {
  //   pqt1.currentLeafOrder();
  //   cout << "[";
  //   for (int p : *perm)
  //     cout << p << "," ;
  //   cout << "]" << endl;
  // } while (pqt1.nextEmbedding());
  // cout << pqt1.orders() << endl;
  return 0;
}

