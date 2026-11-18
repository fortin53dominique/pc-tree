//#include "pctree/PCtree.h"
#include "pqtree.h"
#include <vector>       // std::vector
#include <iostream>    // cout

using namespace std;
int main( )

{
  vector<string> strs;
  strs.emplace_back("0:(25:[16, 3], 24:[17, 14], 23:(19, 15, 11, 7), 22:[13, 9], 21:[18, 2], 20, 12, 10, 8, 6, 5, 4, 1)");
  strs.emplace_back("0:(25:(19, 10, 7, 6), 24:[15, 4], 23:(9, 5, 3), 22:(17, 14, 13), 21:[16, 1], 20, 18, 12, 11, 8, 2)");
  strs.emplace_back("0:(24:[16, 1], 23:[9, 5], 22:(19, 15, 11, 10, 7, 6, 4), 21:[12, 2], 20, 18, 17, 14, 13, 8, 3)");
  strs.emplace_back("0:(25:[19, 5], 24:(18, 13, 12, 9), 23:[17, 2], 22:(16, 14, 8, 3), 21:[7, 6], 20, 15, 11, 10, 4, 1)");		 
  strs.emplace_back("0:(25:[19, 13], 24:[10, 4], 23:(16, 15, 11, 3, 1), 22:(18, 17, 14, 12, 8, 2), 21:[7, 6], 20, 9, 5)");
  strs.emplace_back("0:(23:[10, 7], 22:(18, 15, 12, 11), 21:(13, 9, 5), 20, 19, 17, 16, 14, 8, 6, 4, 3, 2, 1)");
  strs.emplace_back("0:(24:[19, 6], 23:(16, 8, 3, 1), 22:(18, 12, 11), 21:(15, 13, 4), 20, 17, 14, 10, 9, 7, 5, 2)");
  strs.emplace_back("0:(23:(19, 11, 7, 4), 22:(17, 16, 3, 1), 21:(13, 9, 5), 20, 18, 15, 14, 12, 10, 8, 6, 2)");
  strs.emplace_back("0:(24:[19, 13], 23:(15, 4, 3), 22:[16, 1], 21:(18, 17, 14, 12, 8, 2), 20, 11, 10, 9, 7, 6, 5)");
  strs.emplace_back("0:(23:(19, 18, 13, 12, 9, 5, 2), 22:[14, 3], 21:(15, 11, 4), 20, 17, 16, 10, 8, 7, 6, 1)");
  strs.emplace_back("0:(23:(18, 13, 12, 9), 22:(17, 14, 8, 3, 2, 1), 21:[7, 6], 20, 19, 16, 15, 11, 10, 5, 4)");
  strs.emplace_back("0:(24:[15, 11], 23:(19, 7, 6), 22:(16, 9, 5, 3, 1), 21:(17, 14, 13), 20, 18, 12, 10, 8, 4, 2)");
  strs.emplace_back("0:(25:(19, 9, 5), 24:[15, 11], 23:(16, 3, 1), 22:(14, 8, 7), 21:(18, 12, 6, 2), 20, 17, 13, 10, 4)");
  strs.emplace_back("0:(25:(16, 3, 1), 24:[7, 6], 23:(15, 11, 10, 4), 22:(13, 9, 5), 21:(18, 12, 2), 20, 19, 17, 14, 8)");
  strs.emplace_back("0:(23:[9, 5], 22:(18, 13, 12, 2), 21:(17, 14, 3, 1), 20, 19, 16, 15, 11, 10, 8, 7, 6, 4)");
  strs.emplace_back("0:(25:[3, 1], 24:[17, 14], 23:[7, 4], 22:[13, 9], 21:[18, 2], 20, 19, 16, 15, 12, 11, 10, 8, 6, 5)");
  strs.emplace_back("0:(27:[16, 1], 26:(10, 7, 6), 25:[15, 11], 24:[14, 8], 23:[9, 5], 22:(18, 12, 2), 21:[13, 3], 20, 19, 17, 4)");
  strs.emplace_back("0:(25:[15, 11], 24:(19, 7, 6), 23:[9, 5], 22:(17, 14, 13), 21:[16, 1], 20, 18, 12, 10, 8, 4, 3, 2)");
  strs.emplace_back("0:(24:(13, 9, 5), 23:(17, 15, 14, 11, 10, 4, 2), 22:(8, 3, 1), 21:[18, 12], 20, 19, 16, 7, 6)");
  int n=strs.size();
  vector<PQTree> pqts;
  pqts.reserve(n);
  int i=0; 
  for (string str : strs) {
    cout << ++i << "-th string " << str << endl;
    PQTree pqt(str,n+1);
    pqts.emplace_back(pqt); //PQTree(str,n+1));
    cout << pqts.back().indexRooted() << endl;
    cout << "pushed" << endl;
  }				  
  vector<PQTree> inters;
  PQTree prev=PQTree(n);
  bool possible=false;
  map<int,int> trivialmap; 
  for (auto pqt : pqts) {
    if (pqt.isTrivial()) continue;
    PQTree cp1=prev.copy(); // keep ids
    bool suc=cp1.intersect(pqt,trivialmap);
    if (suc) {
      prev=cp1;
      cout << "inter" << cp1.indexRooted() << endl;
    } else {
      cout << "intersection failure restart " << endl;
      prev=PQTree(n);
    }
  }
  
  return 0;
}

