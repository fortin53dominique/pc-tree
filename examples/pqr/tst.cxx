using namespace std;
int main( )

{

  vector<int> vec=vector<int>({4,1,3});
  vector<int>::iterator beg=vec.begin(),fin=vec.end();
  for (vector<int>::iterator it=beg;it!=fin;it++)
    cout << *it << " ";
  cout << endl;
  PQTree pqt=PQTree(4);           
  vector<int>* perm=pqt.permutation();
  bool success;
  success=pqt.vectorConsecutive(vec);
  cout << "{4,1,3}" << success << endl;
  pqt.firstEmbedding();
  do {
    pqt.currentLeafOrder();
    cout << "[";
    for (vector<int>::iterator itvec=perm->begin();itvec!= perm->end();itvec++)
      cout << *itvec << "," ;
    cout << "]" << endl;
  } while (pqt.nextEmbedding());
  success=pqt.listConsecutive({1,2});
  cout << "{1,2}" << success << endl;
  pqt.firstEmbedding();
  do {
    pqt.currentLeafOrder();
    cout << "[";
    for (vector<int>::iterator itvec=perm->begin();itvec!= perm->end();itvec++)
      cout << *itvec << "," ;
    cout << "]" << endl;
  } while (pqt.nextEmbedding());
  return 0;

}

