==22274== Memcheck, a memory error detector
==22274== Copyright (C) 2002-2022, and GNU GPL'd, by Julian Seward et al.
==22274== Using Valgrind-3.22.0 and LibVEX; rerun with -h for copyright info
==22274== Command: ./tst
==22274== 
==22282== 
==22282== HEAP SUMMARY:
==22282==     in use at exit: 1,744 bytes in 6 blocks
==22282==   total heap usage: 17 allocs, 11 frees, 80,414 bytes allocated
==22282== 
==22282== LEAK SUMMARY:
==22282==    definitely lost: 0 bytes in 0 blocks
==22282==    indirectly lost: 0 bytes in 0 blocks
==22282==      possibly lost: 0 bytes in 0 blocks
==22282==    still reachable: 1,744 bytes in 6 blocks
==22282==         suppressed: 0 bytes in 0 blocks
==22282== Rerun with --leak-check=full to see details of leaked memory
==22282== 
==22282== ERROR SUMMARY: 0 errors from 0 contexts (suppressed: 0 from 0)
PQTree from string, dummy 20
destructor 20
1-th string 0:(25:[16, 3], 24:[17, 14], 23:(19, 15, 11, 7), 22:[13, 9], 21:[18, 2], 20, 12, 10, 8, 6, 5, 4, 1)
1-th PQT check index2Leaf
==22274== Invalid read of size 8
==22274==    at 0x12A986: pc_tree::PCNode::index() const (PCNode.h:506)
==22274==    by 0x131EAA: std::PQTree::checkValid() const (pqtree.cxx:230)
==22274==    by 0x131CCF: std::PQTree::indexRooted[abi:cxx11]() (pqtree.cxx:215)
==22274==    by 0x12A3C5: main (tst.cxx:36)
==22274==  Address 0x5013d30 is 16 bytes inside a block of size 224 free'd
==22274==    at 0x484A61D: operator delete(void*, unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4917113: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:43)
==22274==    by 0x4917187: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:46)
==22274==    by 0x4900A8E: pc_tree::PCTree::~PCTree() (PCTree_construction.cpp:281)
==22274==    by 0x12AB2D: std::PQTree::~PQTree() (pqtree.h:69)
==22274==    by 0x12A312: main (tst.cxx:34)
==22274==  Block was alloc'd at
==22274==    at 0x4846FA3: operator new(unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4900F43: pc_tree::PCTree::newNode(pc_tree::PCNodeType, pc_tree::PCNode*, int) (PCTree_construction.cpp:341)
==22274==    by 0x48FD5E2: pc_tree::PCTree::PCTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*, bool, pc_tree::PCTreeForest*) (PCTree_construction.cpp:107)
==22274==    by 0x1304E1: std::PQTree::PQTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, int, bool, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*) (pqtree.cxx:46)
==22274==    by 0x12A2EA: main (tst.cxx:34)
==22274== 
==22274== Invalid read of size 8
==22274==    at 0x13D043: pc_tree::IntrusiveList<pc_tree::PCNode>::iterator::operator++() (IntrusiveList.h:60)
==22274==    by 0x137CBC: pc_tree::IntrusiveList<pc_tree::PCNode>::iterator::operator++(int) (IntrusiveList.h:66)
==22274==    by 0x132067: std::PQTree::checkValid() const (pqtree.cxx:228)
==22274==    by 0x131CCF: std::PQTree::indexRooted[abi:cxx11]() (pqtree.cxx:215)
==22274==    by 0x12A3C5: main (tst.cxx:36)
==22274==  Address 0x5013d20 is 0 bytes inside a block of size 224 free'd
==22274==    at 0x484A61D: operator delete(void*, unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4917113: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:43)
==22274==    by 0x4917187: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:46)
==22274==    by 0x4900A8E: pc_tree::PCTree::~PCTree() (PCTree_construction.cpp:281)
==22274==    by 0x12AB2D: std::PQTree::~PQTree() (pqtree.h:69)
==22274==    by 0x12A312: main (tst.cxx:34)
==22274==  Block was alloc'd at
==22274==    at 0x4846FA3: operator new(unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4900F43: pc_tree::PCTree::newNode(pc_tree::PCNodeType, pc_tree::PCNode*, int) (PCTree_construction.cpp:341)
==22274==    by 0x48FD5E2: pc_tree::PCTree::PCTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*, bool, pc_tree::PCTreeForest*) (PCTree_construction.cpp:107)
==22274==    by 0x1304E1: std::PQTree::PQTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, int, bool, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*) (pqtree.cxx:46)
==22274==    by 0x12A2EA: main (tst.cxx:34)
==22274== 
==22274== Invalid read of size 8
==22274==    at 0x12A986: pc_tree::PCNode::index() const (PCNode.h:506)
==22274==    by 0x48DD335: pc_tree::uid_utils::nodeToID(std::ostream&, pc_tree::PCNode*, int) (PCTree_basic.cpp:204)
==22274==    by 0x14AC53: void std::__invoke_impl<void, void (*&)(std::ostream&, pc_tree::PCNode*, int), std::ostream&, pc_tree::PCNode*, int>(std::__invoke_other, void (*&)(std::ostream&, pc_tree::PCNode*, int), std::ostream&, pc_tree::PCNode*&&, int&&) (invoke.h:61)
==22274==    by 0x144A8E: std::enable_if<is_invocable_r_v<void, void (*&)(std::ostream&, pc_tree::PCNode*, int), std::ostream&, pc_tree::PCNode*, int>, void>::type std::__invoke_r<void, void (*&)(std::ostream&, pc_tree::PCNode*, int), std::ostream&, pc_tree::PCNode*, int>(void (*&)(std::ostream&, pc_tree::PCNode*, int), std::ostream&, pc_tree::PCNode*&&, int&&) (invoke.h:111)
==22274==    by 0x13E03F: std::_Function_handler<void (std::ostream&, pc_tree::PCNode*, int), void (*)(std::ostream&, pc_tree::PCNode*, int)>::_M_invoke(std::_Any_data const&, std::ostream&, pc_tree::PCNode*&&, int&&) (std_function.h:290)
==22274==    by 0x48E4DBC: std::function<void (std::ostream&, pc_tree::PCNode*, int)>::operator()(std::ostream&, pc_tree::PCNode*, int) const (std_function.h:591)
==22274==    by 0x48DE85D: pc_tree::PCTree::uniqueIDRooted(std::ostream&, std::function<void (std::ostream&, pc_tree::PCNode*, int)> const&, std::function<bool (pc_tree::PCNode*, pc_tree::PCNode*)> const&, bool) (PCTree_basic.cpp:371)
==22274==    by 0x134822: pc_tree::PCTree::uniqueIDRooted[abi:cxx11](std::function<void (std::ostream&, pc_tree::PCNode*, int)> const&, std::function<bool (pc_tree::PCNode*, pc_tree::PCNode*)> const&, bool) (PCTree.h:650)
==22274==    by 0x131D48: std::PQTree::indexRooted[abi:cxx11]() (pqtree.cxx:216)
==22274==    by 0x12A3C5: main (tst.cxx:36)
==22274==  Address 0x5013aa0 is 16 bytes inside a block of size 224 free'd
==22274==    at 0x484A61D: operator delete(void*, unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4917113: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:43)
==22274==    by 0x4917187: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:46)
==22274==    by 0x4900A8E: pc_tree::PCTree::~PCTree() (PCTree_construction.cpp:281)
==22274==    by 0x12AB2D: std::PQTree::~PQTree() (pqtree.h:69)
==22274==    by 0x12A312: main (tst.cxx:34)
==22274==  Block was alloc'd at
==22274==    at 0x4846FA3: operator new(unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4900F43: pc_tree::PCTree::newNode(pc_tree::PCNodeType, pc_tree::PCNode*, int) (PCTree_construction.cpp:341)
==22274==    by 0x48FD5E2: pc_tree::PCTree::PCTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*, bool, pc_tree::PCTreeForest*) (PCTree_construction.cpp:107)
==22274==    by 0x1304E1: std::PQTree::PQTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, int, bool, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*) (pqtree.cxx:46)
==22274==    by 0x12A2EA: main (tst.cxx:34)
==22274== 
==22274== Invalid read of size 4
==22274==    at 0x13413E: pc_tree::PCNode::isLeaf() const (PCNode.h:364)
==22274==    by 0x48DD353: pc_tree::uid_utils::nodeToID(std::ostream&, pc_tree::PCNode*, int) (PCTree_basic.cpp:205)
==22274==    by 0x14AC53: void std::__invoke_impl<void, void (*&)(std::ostream&, pc_tree::PCNode*, int), std::ostream&, pc_tree::PCNode*, int>(std::__invoke_other, void (*&)(std::ostream&, pc_tree::PCNode*, int), std::ostream&, pc_tree::PCNode*&&, int&&) (invoke.h:61)
==22274==    by 0x144A8E: std::enable_if<is_invocable_r_v<void, void (*&)(std::ostream&, pc_tree::PCNode*, int), std::ostream&, pc_tree::PCNode*, int>, void>::type std::__invoke_r<void, void (*&)(std::ostream&, pc_tree::PCNode*, int), std::ostream&, pc_tree::PCNode*, int>(void (*&)(std::ostream&, pc_tree::PCNode*, int), std::ostream&, pc_tree::PCNode*&&, int&&) (invoke.h:111)
==22274==    by 0x13E03F: std::_Function_handler<void (std::ostream&, pc_tree::PCNode*, int), void (*)(std::ostream&, pc_tree::PCNode*, int)>::_M_invoke(std::_Any_data const&, std::ostream&, pc_tree::PCNode*&&, int&&) (std_function.h:290)
==22274==    by 0x48E4DBC: std::function<void (std::ostream&, pc_tree::PCNode*, int)>::operator()(std::ostream&, pc_tree::PCNode*, int) const (std_function.h:591)
==22274==    by 0x48DE85D: pc_tree::PCTree::uniqueIDRooted(std::ostream&, std::function<void (std::ostream&, pc_tree::PCNode*, int)> const&, std::function<bool (pc_tree::PCNode*, pc_tree::PCNode*)> const&, bool) (PCTree_basic.cpp:371)
==22274==    by 0x134822: pc_tree::PCTree::uniqueIDRooted[abi:cxx11](std::function<void (std::ostream&, pc_tree::PCNode*, int)> const&, std::function<bool (pc_tree::PCNode*, pc_tree::PCNode*)> const&, bool) (PCTree.h:650)
==22274==    by 0x131D48: std::PQTree::indexRooted[abi:cxx11]() (pqtree.cxx:216)
==22274==    by 0x12A3C5: main (tst.cxx:36)
==22274==  Address 0x5013ab8 is 40 bytes inside a block of size 224 free'd
==22274==    at 0x484A61D: operator delete(void*, unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4917113: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:43)
==22274==    by 0x4917187: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:46)
==22274==    by 0x4900A8E: pc_tree::PCTree::~PCTree() (PCTree_construction.cpp:281)
==22274==    by 0x12AB2D: std::PQTree::~PQTree() (pqtree.h:69)
==22274==    by 0x12A312: main (tst.cxx:34)
==22274==  Block was alloc'd at
==22274==    at 0x4846FA3: operator new(unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4900F43: pc_tree::PCTree::newNode(pc_tree::PCNodeType, pc_tree::PCNode*, int) (PCTree_construction.cpp:341)
==22274==    by 0x48FD5E2: pc_tree::PCTree::PCTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*, bool, pc_tree::PCTreeForest*) (PCTree_construction.cpp:107)
==22274==    by 0x1304E1: std::PQTree::PQTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, int, bool, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*) (pqtree.cxx:46)
==22274==    by 0x12A2EA: main (tst.cxx:34)
==22274== 
==22274== Invalid read of size 4
==22274==    at 0x48DE86C: pc_tree::PCTree::uniqueIDRooted(std::ostream&, std::function<void (std::ostream&, pc_tree::PCNode*, int)> const&, std::function<bool (pc_tree::PCNode*, pc_tree::PCNode*)> const&, bool) (PCTree_basic.cpp:373)
==22274==    by 0x134822: pc_tree::PCTree::uniqueIDRooted[abi:cxx11](std::function<void (std::ostream&, pc_tree::PCNode*, int)> const&, std::function<bool (pc_tree::PCNode*, pc_tree::PCNode*)> const&, bool) (PCTree.h:650)
==22274==    by 0x131D48: std::PQTree::indexRooted[abi:cxx11]() (pqtree.cxx:216)
==22274==    by 0x12A3C5: main (tst.cxx:36)
==22274==  Address 0x5013ab8 is 40 bytes inside a block of size 224 free'd
==22274==    at 0x484A61D: operator delete(void*, unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4917113: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:43)
==22274==    by 0x4917187: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:46)
==22274==    by 0x4900A8E: pc_tree::PCTree::~PCTree() (PCTree_construction.cpp:281)
==22274==    by 0x12AB2D: std::PQTree::~PQTree() (pqtree.h:69)
==22274==    by 0x12A312: main (tst.cxx:34)
==22274==  Block was alloc'd at
==22274==    at 0x4846FA3: operator new(unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4900F43: pc_tree::PCTree::newNode(pc_tree::PCNodeType, pc_tree::PCNode*, int) (PCTree_construction.cpp:341)
==22274==    by 0x48FD5E2: pc_tree::PCTree::PCTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*, bool, pc_tree::PCTreeForest*) (PCTree_construction.cpp:107)
==22274==    by 0x1304E1: std::PQTree::PQTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, int, bool, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*) (pqtree.cxx:46)
==22274==    by 0x12A2EA: main (tst.cxx:34)
==22274== 
==22274== Invalid read of size 4
==22274==    at 0x48DEA01: pc_tree::PCTree::uniqueIDRooted(std::ostream&, std::function<void (std::ostream&, pc_tree::PCNode*, int)> const&, std::function<bool (pc_tree::PCNode*, pc_tree::PCNode*)> const&, bool) (PCTree_basic.cpp:380)
==22274==    by 0x134822: pc_tree::PCTree::uniqueIDRooted[abi:cxx11](std::function<void (std::ostream&, pc_tree::PCNode*, int)> const&, std::function<bool (pc_tree::PCNode*, pc_tree::PCNode*)> const&, bool) (PCTree.h:650)
==22274==    by 0x131D48: std::PQTree::indexRooted[abi:cxx11]() (pqtree.cxx:216)
==22274==    by 0x12A3C5: main (tst.cxx:36)
==22274==  Address 0x5013ab8 is 40 bytes inside a block of size 224 free'd
==22274==    at 0x484A61D: operator delete(void*, unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4917113: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:43)
==22274==    by 0x4917187: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:46)
==22274==    by 0x4900A8E: pc_tree::PCTree::~PCTree() (PCTree_construction.cpp:281)
==22274==    by 0x12AB2D: std::PQTree::~PQTree() (pqtree.h:69)
==22274==    by 0x12A312: main (tst.cxx:34)
==22274==  Block was alloc'd at
==22274==    at 0x4846FA3: operator new(unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4900F43: pc_tree::PCTree::newNode(pc_tree::PCNodeType, pc_tree::PCNode*, int) (PCTree_construction.cpp:341)
==22274==    by 0x48FD5E2: pc_tree::PCTree::PCTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*, bool, pc_tree::PCTreeForest*) (PCTree_construction.cpp:107)
==22274==    by 0x1304E1: std::PQTree::PQTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, int, bool, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*) (pqtree.cxx:46)
==22274==    by 0x12A2EA: main (tst.cxx:34)
==22274== 
==22274== Invalid read of size 8
==22274==    at 0x48D5A9A: pc_tree::PCNode::isDetached() const (PCNode.h:351)
==22274==    by 0x48D5E1B: pc_tree::PCNode::getDegree() const (PCNode.h:512)
==22274==    by 0x48DEA1A: pc_tree::PCTree::uniqueIDRooted(std::ostream&, std::function<void (std::ostream&, pc_tree::PCNode*, int)> const&, std::function<bool (pc_tree::PCNode*, pc_tree::PCNode*)> const&, bool) (PCTree_basic.cpp:381)
==22274==    by 0x134822: pc_tree::PCTree::uniqueIDRooted[abi:cxx11](std::function<void (std::ostream&, pc_tree::PCNode*, int)> const&, std::function<bool (pc_tree::PCNode*, pc_tree::PCNode*)> const&, bool) (PCTree.h:650)
==22274==    by 0x131D48: std::PQTree::indexRooted[abi:cxx11]() (pqtree.cxx:216)
==22274==    by 0x12A3C5: main (tst.cxx:36)
==22274==  Address 0x5013ac8 is 56 bytes inside a block of size 224 free'd
==22274==    at 0x484A61D: operator delete(void*, unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4917113: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:43)
==22274==    by 0x4917187: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:46)
==22274==    by 0x4900A8E: pc_tree::PCTree::~PCTree() (PCTree_construction.cpp:281)
==22274==    by 0x12AB2D: std::PQTree::~PQTree() (pqtree.h:69)
==22274==    by 0x12A312: main (tst.cxx:34)
==22274==  Block was alloc'd at
==22274==    at 0x4846FA3: operator new(unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4900F43: pc_tree::PCTree::newNode(pc_tree::PCNodeType, pc_tree::PCNode*, int) (PCTree_construction.cpp:341)
==22274==    by 0x48FD5E2: pc_tree::PCTree::PCTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*, bool, pc_tree::PCTreeForest*) (PCTree_construction.cpp:107)
==22274==    by 0x1304E1: std::PQTree::PQTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, int, bool, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*) (pqtree.cxx:46)
==22274==    by 0x12A2EA: main (tst.cxx:34)
==22274== 
==22274== Invalid read of size 8
==22274==    at 0x48D5AA8: pc_tree::PCNode::isDetached() const (PCNode.h:351)
==22274==    by 0x48D5E1B: pc_tree::PCNode::getDegree() const (PCNode.h:512)
==22274==    by 0x48DEA1A: pc_tree::PCTree::uniqueIDRooted(std::ostream&, std::function<void (std::ostream&, pc_tree::PCNode*, int)> const&, std::function<bool (pc_tree::PCNode*, pc_tree::PCNode*)> const&, bool) (PCTree_basic.cpp:381)
==22274==    by 0x134822: pc_tree::PCTree::uniqueIDRooted[abi:cxx11](std::function<void (std::ostream&, pc_tree::PCNode*, int)> const&, std::function<bool (pc_tree::PCNode*, pc_tree::PCNode*)> const&, bool) (PCTree.h:650)
==22274==    by 0x131D48: std::PQTree::indexRooted[abi:cxx11]() (pqtree.cxx:216)
==22274==    by 0x12A3C5: main (tst.cxx:36)
==22274==  Address 0x5013ac0 is 48 bytes inside a block of size 224 free'd
==22274==    at 0x484A61D: operator delete(void*, unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4917113: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:43)
==22274==    by 0x4917187: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:46)
==22274==    by 0x4900A8E: pc_tree::PCTree::~PCTree() (PCTree_construction.cpp:281)
==22274==    by 0x12AB2D: std::PQTree::~PQTree() (pqtree.h:69)
==22274==    by 0x12A312: main (tst.cxx:34)
==22274==  Block was alloc'd at
==22274==    at 0x4846FA3: operator new(unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4900F43: pc_tree::PCTree::newNode(pc_tree::PCNodeType, pc_tree::PCNode*, int) (PCTree_construction.cpp:341)
==22274==    by 0x48FD5E2: pc_tree::PCTree::PCTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*, bool, pc_tree::PCTreeForest*) (PCTree_construction.cpp:107)
==22274==    by 0x1304E1: std::PQTree::PQTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, int, bool, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*) (pqtree.cxx:46)
==22274==    by 0x12A2EA: main (tst.cxx:34)
==22274== 
==22274== Invalid read of size 8
==22274==    at 0x48D5ABC: pc_tree::PCNode::isDetached() const (PCNode.h:354)
==22274==    by 0x48D5E1B: pc_tree::PCNode::getDegree() const (PCNode.h:512)
==22274==    by 0x48DEA1A: pc_tree::PCTree::uniqueIDRooted(std::ostream&, std::function<void (std::ostream&, pc_tree::PCNode*, int)> const&, std::function<bool (pc_tree::PCNode*, pc_tree::PCNode*)> const&, bool) (PCTree_basic.cpp:381)
==22274==    by 0x134822: pc_tree::PCTree::uniqueIDRooted[abi:cxx11](std::function<void (std::ostream&, pc_tree::PCNode*, int)> const&, std::function<bool (pc_tree::PCNode*, pc_tree::PCNode*)> const&, bool) (PCTree.h:650)
==22274==    by 0x131D48: std::PQTree::indexRooted[abi:cxx11]() (pqtree.cxx:216)
==22274==    by 0x12A3C5: main (tst.cxx:36)
==22274==  Address 0x5013ac8 is 56 bytes inside a block of size 224 free'd
==22274==    at 0x484A61D: operator delete(void*, unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4917113: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:43)
==22274==    by 0x4917187: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:46)
==22274==    by 0x4900A8E: pc_tree::PCTree::~PCTree() (PCTree_construction.cpp:281)
==22274==    by 0x12AB2D: std::PQTree::~PQTree() (pqtree.h:69)
==22274==    by 0x12A312: main (tst.cxx:34)
==22274==  Block was alloc'd at
==22274==    at 0x4846FA3: operator new(unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4900F43: pc_tree::PCTree::newNode(pc_tree::PCNodeType, pc_tree::PCNode*, int) (PCTree_construction.cpp:341)
==22274==    by 0x48FD5E2: pc_tree::PCTree::PCTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*, bool, pc_tree::PCTreeForest*) (PCTree_construction.cpp:107)
==22274==    by 0x1304E1: std::PQTree::PQTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, int, bool, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*) (pqtree.cxx:46)
==22274==    by 0x12A2EA: main (tst.cxx:34)
==22274== 
==22274== Invalid read of size 8
==22274==    at 0x48D5E2E: pc_tree::PCNode::getDegree() const (PCNode.h:512)
==22274==    by 0x48DEA1A: pc_tree::PCTree::uniqueIDRooted(std::ostream&, std::function<void (std::ostream&, pc_tree::PCNode*, int)> const&, std::function<bool (pc_tree::PCNode*, pc_tree::PCNode*)> const&, bool) (PCTree_basic.cpp:381)
==22274==    by 0x134822: pc_tree::PCTree::uniqueIDRooted[abi:cxx11](std::function<void (std::ostream&, pc_tree::PCNode*, int)> const&, std::function<bool (pc_tree::PCNode*, pc_tree::PCNode*)> const&, bool) (PCTree.h:650)
==22274==    by 0x131D48: std::PQTree::indexRooted[abi:cxx11]() (pqtree.cxx:216)
==22274==    by 0x12A3C5: main (tst.cxx:36)
==22274==  Address 0x5013af0 is 96 bytes inside a block of size 224 free'd
==22274==    at 0x484A61D: operator delete(void*, unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4917113: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:43)
==22274==    by 0x4917187: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:46)
==22274==    by 0x4900A8E: pc_tree::PCTree::~PCTree() (PCTree_construction.cpp:281)
==22274==    by 0x12AB2D: std::PQTree::~PQTree() (pqtree.h:69)
==22274==    by 0x12A312: main (tst.cxx:34)
==22274==  Block was alloc'd at
==22274==    at 0x4846FA3: operator new(unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4900F43: pc_tree::PCTree::newNode(pc_tree::PCNodeType, pc_tree::PCNode*, int) (PCTree_construction.cpp:341)
==22274==    by 0x48FD5E2: pc_tree::PCTree::PCTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*, bool, pc_tree::PCTreeForest*) (PCTree_construction.cpp:107)
==22274==    by 0x1304E1: std::PQTree::PQTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, int, bool, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*) (pqtree.cxx:46)
==22274==    by 0x12A2EA: main (tst.cxx:34)
==22274== 
==22274== Invalid read of size 8
==22274==    at 0x48D5729: pc_tree::PCNodeChildrenIterable::end() const (PCNode.cpp:640)
==22274==    by 0x48DEAF8: pc_tree::PCTree::uniqueIDRooted(std::ostream&, std::function<void (std::ostream&, pc_tree::PCNode*, int)> const&, std::function<bool (pc_tree::PCNode*, pc_tree::PCNode*)> const&, bool) (PCTree_basic.cpp:388)
==22274==    by 0x134822: pc_tree::PCTree::uniqueIDRooted[abi:cxx11](std::function<void (std::ostream&, pc_tree::PCNode*, int)> const&, std::function<bool (pc_tree::PCNode*, pc_tree::PCNode*)> const&, bool) (PCTree.h:650)
==22274==    by 0x131D48: std::PQTree::indexRooted[abi:cxx11]() (pqtree.cxx:216)
==22274==    by 0x12A3C5: main (tst.cxx:36)
==22274==  Address 0x5013ae0 is 80 bytes inside a block of size 224 free'd
==22274==    at 0x484A61D: operator delete(void*, unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4917113: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:43)
==22274==    by 0x4917187: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:46)
==22274==    by 0x4900A8E: pc_tree::PCTree::~PCTree() (PCTree_construction.cpp:281)
==22274==    by 0x12AB2D: std::PQTree::~PQTree() (pqtree.h:69)
==22274==    by 0x12A312: main (tst.cxx:34)
==22274==  Block was alloc'd at
==22274==    at 0x4846FA3: operator new(unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4900F43: pc_tree::PCTree::newNode(pc_tree::PCNodeType, pc_tree::PCNode*, int) (PCTree_construction.cpp:341)
==22274==    by 0x48FD5E2: pc_tree::PCTree::PCTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*, bool, pc_tree::PCTreeForest*) (PCTree_construction.cpp:107)
==22274==    by 0x1304E1: std::PQTree::PQTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, int, bool, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*) (pqtree.cxx:46)
==22274==    by 0x12A2EA: main (tst.cxx:34)
==22274== 
==22274== Invalid read of size 8
==22274==    at 0x48D5791: pc_tree::PCNodeChildrenIterable::end() const (PCNode.cpp:643)
==22274==    by 0x48DEAF8: pc_tree::PCTree::uniqueIDRooted(std::ostream&, std::function<void (std::ostream&, pc_tree::PCNode*, int)> const&, std::function<bool (pc_tree::PCNode*, pc_tree::PCNode*)> const&, bool) (PCTree_basic.cpp:388)
==22274==    by 0x134822: pc_tree::PCTree::uniqueIDRooted[abi:cxx11](std::function<void (std::ostream&, pc_tree::PCNode*, int)> const&, std::function<bool (pc_tree::PCNode*, pc_tree::PCNode*)> const&, bool) (PCTree.h:650)
==22274==    by 0x131D48: std::PQTree::indexRooted[abi:cxx11]() (pqtree.cxx:216)
==22274==    by 0x12A3C5: main (tst.cxx:36)
==22274==  Address 0x5013ae0 is 80 bytes inside a block of size 224 free'd
==22274==    at 0x484A61D: operator delete(void*, unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4917113: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:43)
==22274==    by 0x4917187: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:46)
==22274==    by 0x4900A8E: pc_tree::PCTree::~PCTree() (PCTree_construction.cpp:281)
==22274==    by 0x12AB2D: std::PQTree::~PQTree() (pqtree.h:69)
==22274==    by 0x12A312: main (tst.cxx:34)
==22274==  Block was alloc'd at
==22274==    at 0x4846FA3: operator new(unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4900F43: pc_tree::PCTree::newNode(pc_tree::PCNodeType, pc_tree::PCNode*, int) (PCTree_construction.cpp:341)
==22274==    by 0x48FD5E2: pc_tree::PCTree::PCTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*, bool, pc_tree::PCTreeForest*) (PCTree_construction.cpp:107)
==22274==    by 0x1304E1: std::PQTree::PQTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, int, bool, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*) (pqtree.cxx:46)
==22274==    by 0x12A2EA: main (tst.cxx:34)
==22274== 
==22274== Invalid read of size 8
==22274==    at 0x48D579C: pc_tree::PCNodeChildrenIterable::end() const (PCNode.cpp:643)
==22274==    by 0x48DEAF8: pc_tree::PCTree::uniqueIDRooted(std::ostream&, std::function<void (std::ostream&, pc_tree::PCNode*, int)> const&, std::function<bool (pc_tree::PCNode*, pc_tree::PCNode*)> const&, bool) (PCTree_basic.cpp:388)
==22274==    by 0x134822: pc_tree::PCTree::uniqueIDRooted[abi:cxx11](std::function<void (std::ostream&, pc_tree::PCNode*, int)> const&, std::function<bool (pc_tree::PCNode*, pc_tree::PCNode*)> const&, bool) (PCTree.h:650)
==22274==    by 0x131D48: std::PQTree::indexRooted[abi:cxx11]() (pqtree.cxx:216)
==22274==    by 0x12A3C5: main (tst.cxx:36)
==22274==  Address 0x5013ae8 is 88 bytes inside a block of size 224 free'd
==22274==    at 0x484A61D: operator delete(void*, unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4917113: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:43)
==22274==    by 0x4917187: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:46)
==22274==    by 0x4900A8E: pc_tree::PCTree::~PCTree() (PCTree_construction.cpp:281)
==22274==    by 0x12AB2D: std::PQTree::~PQTree() (pqtree.h:69)
==22274==    by 0x12A312: main (tst.cxx:34)
==22274==  Block was alloc'd at
==22274==    at 0x4846FA3: operator new(unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4900F43: pc_tree::PCTree::newNode(pc_tree::PCNodeType, pc_tree::PCNode*, int) (PCTree_construction.cpp:341)
==22274==    by 0x48FD5E2: pc_tree::PCTree::PCTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*, bool, pc_tree::PCTreeForest*) (PCTree_construction.cpp:107)
==22274==    by 0x1304E1: std::PQTree::PQTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, int, bool, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*) (pqtree.cxx:46)
==22274==    by 0x12A2EA: main (tst.cxx:34)
==22274== 
==22274== Invalid read of size 8
==22274==    at 0x48D56E9: pc_tree::PCNodeChildrenIterable::begin() const (PCNode.cpp:636)
==22274==    by 0x48DEB27: pc_tree::PCTree::uniqueIDRooted(std::ostream&, std::function<void (std::ostream&, pc_tree::PCNode*, int)> const&, std::function<bool (pc_tree::PCNode*, pc_tree::PCNode*)> const&, bool) (PCTree_basic.cpp:388)
==22274==    by 0x134822: pc_tree::PCTree::uniqueIDRooted[abi:cxx11](std::function<void (std::ostream&, pc_tree::PCNode*, int)> const&, std::function<bool (pc_tree::PCNode*, pc_tree::PCNode*)> const&, bool) (PCTree.h:650)
==22274==    by 0x131D48: std::PQTree::indexRooted[abi:cxx11]() (pqtree.cxx:216)
==22274==    by 0x12A3C5: main (tst.cxx:36)
==22274==  Address 0x5013ae0 is 80 bytes inside a block of size 224 free'd
==22274==    at 0x484A61D: operator delete(void*, unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4917113: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:43)
==22274==    by 0x4917187: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:46)
==22274==    by 0x4900A8E: pc_tree::PCTree::~PCTree() (PCTree_construction.cpp:281)
==22274==    by 0x12AB2D: std::PQTree::~PQTree() (pqtree.h:69)
==22274==    by 0x12A312: main (tst.cxx:34)
==22274==  Block was alloc'd at
==22274==    at 0x4846FA3: operator new(unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4900F43: pc_tree::PCTree::newNode(pc_tree::PCNodeType, pc_tree::PCNode*, int) (PCTree_construction.cpp:341)
==22274==    by 0x48FD5E2: pc_tree::PCTree::PCTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*, bool, pc_tree::PCTreeForest*) (PCTree_construction.cpp:107)
==22274==    by 0x1304E1: std::PQTree::PQTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, int, bool, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*) (pqtree.cxx:46)
==22274==    by 0x12A2EA: main (tst.cxx:34)
==22274== 
==22274== Invalid read of size 8
==22274==    at 0x48DED79: pc_tree::PCTree::uniqueIDRooted(std::ostream&, std::function<void (std::ostream&, pc_tree::PCNode*, int)> const&, std::function<bool (pc_tree::PCNode*, pc_tree::PCNode*)> const&, bool) (PCTree_basic.cpp:404)
==22274==    by 0x134822: pc_tree::PCTree::uniqueIDRooted[abi:cxx11](std::function<void (std::ostream&, pc_tree::PCNode*, int)> const&, std::function<bool (pc_tree::PCNode*, pc_tree::PCNode*)> const&, bool) (PCTree.h:650)
==22274==    by 0x131D48: std::PQTree::indexRooted[abi:cxx11]() (pqtree.cxx:216)
==22274==    by 0x12A3C5: main (tst.cxx:36)
==22274==  Address 0x0 is not stack'd, malloc'd or (recently) free'd
==22274== 
==22274== 
==22274== Process terminating with default action of signal 11 (SIGSEGV)
==22274==  Access not within mapped region at address 0x0
==22274==    at 0x48DED79: pc_tree::PCTree::uniqueIDRooted(std::ostream&, std::function<void (std::ostream&, pc_tree::PCNode*, int)> const&, std::function<bool (pc_tree::PCNode*, pc_tree::PCNode*)> const&, bool) (PCTree_basic.cpp:404)
==22274==    by 0x134822: pc_tree::PCTree::uniqueIDRooted[abi:cxx11](std::function<void (std::ostream&, pc_tree::PCNode*, int)> const&, std::function<bool (pc_tree::PCNode*, pc_tree::PCNode*)> const&, bool) (PCTree.h:650)
==22274==    by 0x131D48: std::PQTree::indexRooted[abi:cxx11]() (pqtree.cxx:216)
==22274==    by 0x12A3C5: main (tst.cxx:36)
==22274==  If you believe this happened as a result of a stack
==22274==  overflow in your program's main thread (unlikely but
==22274==  possible), you can try to increase the size of the
==22274==  main thread stack using the --main-stacksize= flag.
==22274==  The main thread stack size used in this run was 8388608.
==22274== 
==22274== HEAP SUMMARY:
==22274==     in use at exit: 265,494 bytes in 1,976 blocks
==22274==   total heap usage: 2,232 allocs, 256 frees, 311,062 bytes allocated
==22274== 
==22274== LEAK SUMMARY:
==22274==    definitely lost: 32 bytes in 1 blocks
==22274==    indirectly lost: 0 bytes in 0 blocks
==22274==      possibly lost: 4,608 bytes in 2 blocks
==22274==    still reachable: 260,854 bytes in 1,973 blocks
==22274==         suppressed: 0 bytes in 0 blocks
==22274== Rerun with --leak-check=full to see details of leaked memory
==22274== 
==22274== ERROR SUMMARY: 15 errors from 15 contexts (suppressed: 0 from 0)
==22274== 
==22274== 1 errors in context 1 of 15:
==22274== Invalid read of size 8
==22274==    at 0x48DED79: pc_tree::PCTree::uniqueIDRooted(std::ostream&, std::function<void (std::ostream&, pc_tree::PCNode*, int)> const&, std::function<bool (pc_tree::PCNode*, pc_tree::PCNode*)> const&, bool) (PCTree_basic.cpp:404)
==22274==    by 0x134822: pc_tree::PCTree::uniqueIDRooted[abi:cxx11](std::function<void (std::ostream&, pc_tree::PCNode*, int)> const&, std::function<bool (pc_tree::PCNode*, pc_tree::PCNode*)> const&, bool) (PCTree.h:650)
==22274==    by 0x131D48: std::PQTree::indexRooted[abi:cxx11]() (pqtree.cxx:216)
==22274==    by 0x12A3C5: main (tst.cxx:36)
==22274==  Address 0x0 is not stack'd, malloc'd or (recently) free'd
==22274== 
==22274== 
==22274== 1 errors in context 2 of 15:
==22274== Invalid read of size 8
==22274==    at 0x48D56E9: pc_tree::PCNodeChildrenIterable::begin() const (PCNode.cpp:636)
==22274==    by 0x48DEB27: pc_tree::PCTree::uniqueIDRooted(std::ostream&, std::function<void (std::ostream&, pc_tree::PCNode*, int)> const&, std::function<bool (pc_tree::PCNode*, pc_tree::PCNode*)> const&, bool) (PCTree_basic.cpp:388)
==22274==    by 0x134822: pc_tree::PCTree::uniqueIDRooted[abi:cxx11](std::function<void (std::ostream&, pc_tree::PCNode*, int)> const&, std::function<bool (pc_tree::PCNode*, pc_tree::PCNode*)> const&, bool) (PCTree.h:650)
==22274==    by 0x131D48: std::PQTree::indexRooted[abi:cxx11]() (pqtree.cxx:216)
==22274==    by 0x12A3C5: main (tst.cxx:36)
==22274==  Address 0x5013ae0 is 80 bytes inside a block of size 224 free'd
==22274==    at 0x484A61D: operator delete(void*, unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4917113: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:43)
==22274==    by 0x4917187: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:46)
==22274==    by 0x4900A8E: pc_tree::PCTree::~PCTree() (PCTree_construction.cpp:281)
==22274==    by 0x12AB2D: std::PQTree::~PQTree() (pqtree.h:69)
==22274==    by 0x12A312: main (tst.cxx:34)
==22274==  Block was alloc'd at
==22274==    at 0x4846FA3: operator new(unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4900F43: pc_tree::PCTree::newNode(pc_tree::PCNodeType, pc_tree::PCNode*, int) (PCTree_construction.cpp:341)
==22274==    by 0x48FD5E2: pc_tree::PCTree::PCTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*, bool, pc_tree::PCTreeForest*) (PCTree_construction.cpp:107)
==22274==    by 0x1304E1: std::PQTree::PQTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, int, bool, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*) (pqtree.cxx:46)
==22274==    by 0x12A2EA: main (tst.cxx:34)
==22274== 
==22274== 
==22274== 1 errors in context 3 of 15:
==22274== Invalid read of size 8
==22274==    at 0x48D579C: pc_tree::PCNodeChildrenIterable::end() const (PCNode.cpp:643)
==22274==    by 0x48DEAF8: pc_tree::PCTree::uniqueIDRooted(std::ostream&, std::function<void (std::ostream&, pc_tree::PCNode*, int)> const&, std::function<bool (pc_tree::PCNode*, pc_tree::PCNode*)> const&, bool) (PCTree_basic.cpp:388)
==22274==    by 0x134822: pc_tree::PCTree::uniqueIDRooted[abi:cxx11](std::function<void (std::ostream&, pc_tree::PCNode*, int)> const&, std::function<bool (pc_tree::PCNode*, pc_tree::PCNode*)> const&, bool) (PCTree.h:650)
==22274==    by 0x131D48: std::PQTree::indexRooted[abi:cxx11]() (pqtree.cxx:216)
==22274==    by 0x12A3C5: main (tst.cxx:36)
==22274==  Address 0x5013ae8 is 88 bytes inside a block of size 224 free'd
==22274==    at 0x484A61D: operator delete(void*, unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4917113: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:43)
==22274==    by 0x4917187: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:46)
==22274==    by 0x4900A8E: pc_tree::PCTree::~PCTree() (PCTree_construction.cpp:281)
==22274==    by 0x12AB2D: std::PQTree::~PQTree() (pqtree.h:69)
==22274==    by 0x12A312: main (tst.cxx:34)
==22274==  Block was alloc'd at
==22274==    at 0x4846FA3: operator new(unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4900F43: pc_tree::PCTree::newNode(pc_tree::PCNodeType, pc_tree::PCNode*, int) (PCTree_construction.cpp:341)
==22274==    by 0x48FD5E2: pc_tree::PCTree::PCTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*, bool, pc_tree::PCTreeForest*) (PCTree_construction.cpp:107)
==22274==    by 0x1304E1: std::PQTree::PQTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, int, bool, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*) (pqtree.cxx:46)
==22274==    by 0x12A2EA: main (tst.cxx:34)
==22274== 
==22274== 
==22274== 1 errors in context 4 of 15:
==22274== Invalid read of size 8
==22274==    at 0x48D5791: pc_tree::PCNodeChildrenIterable::end() const (PCNode.cpp:643)
==22274==    by 0x48DEAF8: pc_tree::PCTree::uniqueIDRooted(std::ostream&, std::function<void (std::ostream&, pc_tree::PCNode*, int)> const&, std::function<bool (pc_tree::PCNode*, pc_tree::PCNode*)> const&, bool) (PCTree_basic.cpp:388)
==22274==    by 0x134822: pc_tree::PCTree::uniqueIDRooted[abi:cxx11](std::function<void (std::ostream&, pc_tree::PCNode*, int)> const&, std::function<bool (pc_tree::PCNode*, pc_tree::PCNode*)> const&, bool) (PCTree.h:650)
==22274==    by 0x131D48: std::PQTree::indexRooted[abi:cxx11]() (pqtree.cxx:216)
==22274==    by 0x12A3C5: main (tst.cxx:36)
==22274==  Address 0x5013ae0 is 80 bytes inside a block of size 224 free'd
==22274==    at 0x484A61D: operator delete(void*, unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4917113: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:43)
==22274==    by 0x4917187: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:46)
==22274==    by 0x4900A8E: pc_tree::PCTree::~PCTree() (PCTree_construction.cpp:281)
==22274==    by 0x12AB2D: std::PQTree::~PQTree() (pqtree.h:69)
==22274==    by 0x12A312: main (tst.cxx:34)
==22274==  Block was alloc'd at
==22274==    at 0x4846FA3: operator new(unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4900F43: pc_tree::PCTree::newNode(pc_tree::PCNodeType, pc_tree::PCNode*, int) (PCTree_construction.cpp:341)
==22274==    by 0x48FD5E2: pc_tree::PCTree::PCTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*, bool, pc_tree::PCTreeForest*) (PCTree_construction.cpp:107)
==22274==    by 0x1304E1: std::PQTree::PQTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, int, bool, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*) (pqtree.cxx:46)
==22274==    by 0x12A2EA: main (tst.cxx:34)
==22274== 
==22274== 
==22274== 1 errors in context 5 of 15:
==22274== Invalid read of size 8
==22274==    at 0x48D5729: pc_tree::PCNodeChildrenIterable::end() const (PCNode.cpp:640)
==22274==    by 0x48DEAF8: pc_tree::PCTree::uniqueIDRooted(std::ostream&, std::function<void (std::ostream&, pc_tree::PCNode*, int)> const&, std::function<bool (pc_tree::PCNode*, pc_tree::PCNode*)> const&, bool) (PCTree_basic.cpp:388)
==22274==    by 0x134822: pc_tree::PCTree::uniqueIDRooted[abi:cxx11](std::function<void (std::ostream&, pc_tree::PCNode*, int)> const&, std::function<bool (pc_tree::PCNode*, pc_tree::PCNode*)> const&, bool) (PCTree.h:650)
==22274==    by 0x131D48: std::PQTree::indexRooted[abi:cxx11]() (pqtree.cxx:216)
==22274==    by 0x12A3C5: main (tst.cxx:36)
==22274==  Address 0x5013ae0 is 80 bytes inside a block of size 224 free'd
==22274==    at 0x484A61D: operator delete(void*, unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4917113: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:43)
==22274==    by 0x4917187: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:46)
==22274==    by 0x4900A8E: pc_tree::PCTree::~PCTree() (PCTree_construction.cpp:281)
==22274==    by 0x12AB2D: std::PQTree::~PQTree() (pqtree.h:69)
==22274==    by 0x12A312: main (tst.cxx:34)
==22274==  Block was alloc'd at
==22274==    at 0x4846FA3: operator new(unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4900F43: pc_tree::PCTree::newNode(pc_tree::PCNodeType, pc_tree::PCNode*, int) (PCTree_construction.cpp:341)
==22274==    by 0x48FD5E2: pc_tree::PCTree::PCTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*, bool, pc_tree::PCTreeForest*) (PCTree_construction.cpp:107)
==22274==    by 0x1304E1: std::PQTree::PQTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, int, bool, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*) (pqtree.cxx:46)
==22274==    by 0x12A2EA: main (tst.cxx:34)
==22274== 
==22274== 
==22274== 1 errors in context 6 of 15:
==22274== Invalid read of size 8
==22274==    at 0x48D5E2E: pc_tree::PCNode::getDegree() const (PCNode.h:512)
==22274==    by 0x48DEA1A: pc_tree::PCTree::uniqueIDRooted(std::ostream&, std::function<void (std::ostream&, pc_tree::PCNode*, int)> const&, std::function<bool (pc_tree::PCNode*, pc_tree::PCNode*)> const&, bool) (PCTree_basic.cpp:381)
==22274==    by 0x134822: pc_tree::PCTree::uniqueIDRooted[abi:cxx11](std::function<void (std::ostream&, pc_tree::PCNode*, int)> const&, std::function<bool (pc_tree::PCNode*, pc_tree::PCNode*)> const&, bool) (PCTree.h:650)
==22274==    by 0x131D48: std::PQTree::indexRooted[abi:cxx11]() (pqtree.cxx:216)
==22274==    by 0x12A3C5: main (tst.cxx:36)
==22274==  Address 0x5013af0 is 96 bytes inside a block of size 224 free'd
==22274==    at 0x484A61D: operator delete(void*, unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4917113: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:43)
==22274==    by 0x4917187: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:46)
==22274==    by 0x4900A8E: pc_tree::PCTree::~PCTree() (PCTree_construction.cpp:281)
==22274==    by 0x12AB2D: std::PQTree::~PQTree() (pqtree.h:69)
==22274==    by 0x12A312: main (tst.cxx:34)
==22274==  Block was alloc'd at
==22274==    at 0x4846FA3: operator new(unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4900F43: pc_tree::PCTree::newNode(pc_tree::PCNodeType, pc_tree::PCNode*, int) (PCTree_construction.cpp:341)
==22274==    by 0x48FD5E2: pc_tree::PCTree::PCTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*, bool, pc_tree::PCTreeForest*) (PCTree_construction.cpp:107)
==22274==    by 0x1304E1: std::PQTree::PQTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, int, bool, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*) (pqtree.cxx:46)
==22274==    by 0x12A2EA: main (tst.cxx:34)
==22274== 
==22274== 
==22274== 1 errors in context 7 of 15:
==22274== Invalid read of size 8
==22274==    at 0x48D5ABC: pc_tree::PCNode::isDetached() const (PCNode.h:354)
==22274==    by 0x48D5E1B: pc_tree::PCNode::getDegree() const (PCNode.h:512)
==22274==    by 0x48DEA1A: pc_tree::PCTree::uniqueIDRooted(std::ostream&, std::function<void (std::ostream&, pc_tree::PCNode*, int)> const&, std::function<bool (pc_tree::PCNode*, pc_tree::PCNode*)> const&, bool) (PCTree_basic.cpp:381)
==22274==    by 0x134822: pc_tree::PCTree::uniqueIDRooted[abi:cxx11](std::function<void (std::ostream&, pc_tree::PCNode*, int)> const&, std::function<bool (pc_tree::PCNode*, pc_tree::PCNode*)> const&, bool) (PCTree.h:650)
==22274==    by 0x131D48: std::PQTree::indexRooted[abi:cxx11]() (pqtree.cxx:216)
==22274==    by 0x12A3C5: main (tst.cxx:36)
==22274==  Address 0x5013ac8 is 56 bytes inside a block of size 224 free'd
==22274==    at 0x484A61D: operator delete(void*, unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4917113: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:43)
==22274==    by 0x4917187: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:46)
==22274==    by 0x4900A8E: pc_tree::PCTree::~PCTree() (PCTree_construction.cpp:281)
==22274==    by 0x12AB2D: std::PQTree::~PQTree() (pqtree.h:69)
==22274==    by 0x12A312: main (tst.cxx:34)
==22274==  Block was alloc'd at
==22274==    at 0x4846FA3: operator new(unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4900F43: pc_tree::PCTree::newNode(pc_tree::PCNodeType, pc_tree::PCNode*, int) (PCTree_construction.cpp:341)
==22274==    by 0x48FD5E2: pc_tree::PCTree::PCTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*, bool, pc_tree::PCTreeForest*) (PCTree_construction.cpp:107)
==22274==    by 0x1304E1: std::PQTree::PQTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, int, bool, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*) (pqtree.cxx:46)
==22274==    by 0x12A2EA: main (tst.cxx:34)
==22274== 
==22274== 
==22274== 1 errors in context 8 of 15:
==22274== Invalid read of size 8
==22274==    at 0x48D5AA8: pc_tree::PCNode::isDetached() const (PCNode.h:351)
==22274==    by 0x48D5E1B: pc_tree::PCNode::getDegree() const (PCNode.h:512)
==22274==    by 0x48DEA1A: pc_tree::PCTree::uniqueIDRooted(std::ostream&, std::function<void (std::ostream&, pc_tree::PCNode*, int)> const&, std::function<bool (pc_tree::PCNode*, pc_tree::PCNode*)> const&, bool) (PCTree_basic.cpp:381)
==22274==    by 0x134822: pc_tree::PCTree::uniqueIDRooted[abi:cxx11](std::function<void (std::ostream&, pc_tree::PCNode*, int)> const&, std::function<bool (pc_tree::PCNode*, pc_tree::PCNode*)> const&, bool) (PCTree.h:650)
==22274==    by 0x131D48: std::PQTree::indexRooted[abi:cxx11]() (pqtree.cxx:216)
==22274==    by 0x12A3C5: main (tst.cxx:36)
==22274==  Address 0x5013ac0 is 48 bytes inside a block of size 224 free'd
==22274==    at 0x484A61D: operator delete(void*, unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4917113: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:43)
==22274==    by 0x4917187: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:46)
==22274==    by 0x4900A8E: pc_tree::PCTree::~PCTree() (PCTree_construction.cpp:281)
==22274==    by 0x12AB2D: std::PQTree::~PQTree() (pqtree.h:69)
==22274==    by 0x12A312: main (tst.cxx:34)
==22274==  Block was alloc'd at
==22274==    at 0x4846FA3: operator new(unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4900F43: pc_tree::PCTree::newNode(pc_tree::PCNodeType, pc_tree::PCNode*, int) (PCTree_construction.cpp:341)
==22274==    by 0x48FD5E2: pc_tree::PCTree::PCTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*, bool, pc_tree::PCTreeForest*) (PCTree_construction.cpp:107)
==22274==    by 0x1304E1: std::PQTree::PQTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, int, bool, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*) (pqtree.cxx:46)
==22274==    by 0x12A2EA: main (tst.cxx:34)
==22274== 
==22274== 
==22274== 1 errors in context 9 of 15:
==22274== Invalid read of size 8
==22274==    at 0x48D5A9A: pc_tree::PCNode::isDetached() const (PCNode.h:351)
==22274==    by 0x48D5E1B: pc_tree::PCNode::getDegree() const (PCNode.h:512)
==22274==    by 0x48DEA1A: pc_tree::PCTree::uniqueIDRooted(std::ostream&, std::function<void (std::ostream&, pc_tree::PCNode*, int)> const&, std::function<bool (pc_tree::PCNode*, pc_tree::PCNode*)> const&, bool) (PCTree_basic.cpp:381)
==22274==    by 0x134822: pc_tree::PCTree::uniqueIDRooted[abi:cxx11](std::function<void (std::ostream&, pc_tree::PCNode*, int)> const&, std::function<bool (pc_tree::PCNode*, pc_tree::PCNode*)> const&, bool) (PCTree.h:650)
==22274==    by 0x131D48: std::PQTree::indexRooted[abi:cxx11]() (pqtree.cxx:216)
==22274==    by 0x12A3C5: main (tst.cxx:36)
==22274==  Address 0x5013ac8 is 56 bytes inside a block of size 224 free'd
==22274==    at 0x484A61D: operator delete(void*, unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4917113: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:43)
==22274==    by 0x4917187: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:46)
==22274==    by 0x4900A8E: pc_tree::PCTree::~PCTree() (PCTree_construction.cpp:281)
==22274==    by 0x12AB2D: std::PQTree::~PQTree() (pqtree.h:69)
==22274==    by 0x12A312: main (tst.cxx:34)
==22274==  Block was alloc'd at
==22274==    at 0x4846FA3: operator new(unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4900F43: pc_tree::PCTree::newNode(pc_tree::PCNodeType, pc_tree::PCNode*, int) (PCTree_construction.cpp:341)
==22274==    by 0x48FD5E2: pc_tree::PCTree::PCTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*, bool, pc_tree::PCTreeForest*) (PCTree_construction.cpp:107)
==22274==    by 0x1304E1: std::PQTree::PQTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, int, bool, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*) (pqtree.cxx:46)
==22274==    by 0x12A2EA: main (tst.cxx:34)
==22274== 
==22274== 
==22274== 1 errors in context 10 of 15:
==22274== Invalid read of size 4
==22274==    at 0x48DEA01: pc_tree::PCTree::uniqueIDRooted(std::ostream&, std::function<void (std::ostream&, pc_tree::PCNode*, int)> const&, std::function<bool (pc_tree::PCNode*, pc_tree::PCNode*)> const&, bool) (PCTree_basic.cpp:380)
==22274==    by 0x134822: pc_tree::PCTree::uniqueIDRooted[abi:cxx11](std::function<void (std::ostream&, pc_tree::PCNode*, int)> const&, std::function<bool (pc_tree::PCNode*, pc_tree::PCNode*)> const&, bool) (PCTree.h:650)
==22274==    by 0x131D48: std::PQTree::indexRooted[abi:cxx11]() (pqtree.cxx:216)
==22274==    by 0x12A3C5: main (tst.cxx:36)
==22274==  Address 0x5013ab8 is 40 bytes inside a block of size 224 free'd
==22274==    at 0x484A61D: operator delete(void*, unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4917113: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:43)
==22274==    by 0x4917187: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:46)
==22274==    by 0x4900A8E: pc_tree::PCTree::~PCTree() (PCTree_construction.cpp:281)
==22274==    by 0x12AB2D: std::PQTree::~PQTree() (pqtree.h:69)
==22274==    by 0x12A312: main (tst.cxx:34)
==22274==  Block was alloc'd at
==22274==    at 0x4846FA3: operator new(unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4900F43: pc_tree::PCTree::newNode(pc_tree::PCNodeType, pc_tree::PCNode*, int) (PCTree_construction.cpp:341)
==22274==    by 0x48FD5E2: pc_tree::PCTree::PCTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*, bool, pc_tree::PCTreeForest*) (PCTree_construction.cpp:107)
==22274==    by 0x1304E1: std::PQTree::PQTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, int, bool, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*) (pqtree.cxx:46)
==22274==    by 0x12A2EA: main (tst.cxx:34)
==22274== 
==22274== 
==22274== 1 errors in context 11 of 15:
==22274== Invalid read of size 4
==22274==    at 0x48DE86C: pc_tree::PCTree::uniqueIDRooted(std::ostream&, std::function<void (std::ostream&, pc_tree::PCNode*, int)> const&, std::function<bool (pc_tree::PCNode*, pc_tree::PCNode*)> const&, bool) (PCTree_basic.cpp:373)
==22274==    by 0x134822: pc_tree::PCTree::uniqueIDRooted[abi:cxx11](std::function<void (std::ostream&, pc_tree::PCNode*, int)> const&, std::function<bool (pc_tree::PCNode*, pc_tree::PCNode*)> const&, bool) (PCTree.h:650)
==22274==    by 0x131D48: std::PQTree::indexRooted[abi:cxx11]() (pqtree.cxx:216)
==22274==    by 0x12A3C5: main (tst.cxx:36)
==22274==  Address 0x5013ab8 is 40 bytes inside a block of size 224 free'd
==22274==    at 0x484A61D: operator delete(void*, unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4917113: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:43)
==22274==    by 0x4917187: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:46)
==22274==    by 0x4900A8E: pc_tree::PCTree::~PCTree() (PCTree_construction.cpp:281)
==22274==    by 0x12AB2D: std::PQTree::~PQTree() (pqtree.h:69)
==22274==    by 0x12A312: main (tst.cxx:34)
==22274==  Block was alloc'd at
==22274==    at 0x4846FA3: operator new(unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4900F43: pc_tree::PCTree::newNode(pc_tree::PCNodeType, pc_tree::PCNode*, int) (PCTree_construction.cpp:341)
==22274==    by 0x48FD5E2: pc_tree::PCTree::PCTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*, bool, pc_tree::PCTreeForest*) (PCTree_construction.cpp:107)
==22274==    by 0x1304E1: std::PQTree::PQTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, int, bool, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*) (pqtree.cxx:46)
==22274==    by 0x12A2EA: main (tst.cxx:34)
==22274== 
==22274== 
==22274== 1 errors in context 12 of 15:
==22274== Invalid read of size 4
==22274==    at 0x13413E: pc_tree::PCNode::isLeaf() const (PCNode.h:364)
==22274==    by 0x48DD353: pc_tree::uid_utils::nodeToID(std::ostream&, pc_tree::PCNode*, int) (PCTree_basic.cpp:205)
==22274==    by 0x14AC53: void std::__invoke_impl<void, void (*&)(std::ostream&, pc_tree::PCNode*, int), std::ostream&, pc_tree::PCNode*, int>(std::__invoke_other, void (*&)(std::ostream&, pc_tree::PCNode*, int), std::ostream&, pc_tree::PCNode*&&, int&&) (invoke.h:61)
==22274==    by 0x144A8E: std::enable_if<is_invocable_r_v<void, void (*&)(std::ostream&, pc_tree::PCNode*, int), std::ostream&, pc_tree::PCNode*, int>, void>::type std::__invoke_r<void, void (*&)(std::ostream&, pc_tree::PCNode*, int), std::ostream&, pc_tree::PCNode*, int>(void (*&)(std::ostream&, pc_tree::PCNode*, int), std::ostream&, pc_tree::PCNode*&&, int&&) (invoke.h:111)
==22274==    by 0x13E03F: std::_Function_handler<void (std::ostream&, pc_tree::PCNode*, int), void (*)(std::ostream&, pc_tree::PCNode*, int)>::_M_invoke(std::_Any_data const&, std::ostream&, pc_tree::PCNode*&&, int&&) (std_function.h:290)
==22274==    by 0x48E4DBC: std::function<void (std::ostream&, pc_tree::PCNode*, int)>::operator()(std::ostream&, pc_tree::PCNode*, int) const (std_function.h:591)
==22274==    by 0x48DE85D: pc_tree::PCTree::uniqueIDRooted(std::ostream&, std::function<void (std::ostream&, pc_tree::PCNode*, int)> const&, std::function<bool (pc_tree::PCNode*, pc_tree::PCNode*)> const&, bool) (PCTree_basic.cpp:371)
==22274==    by 0x134822: pc_tree::PCTree::uniqueIDRooted[abi:cxx11](std::function<void (std::ostream&, pc_tree::PCNode*, int)> const&, std::function<bool (pc_tree::PCNode*, pc_tree::PCNode*)> const&, bool) (PCTree.h:650)
==22274==    by 0x131D48: std::PQTree::indexRooted[abi:cxx11]() (pqtree.cxx:216)
==22274==    by 0x12A3C5: main (tst.cxx:36)
==22274==  Address 0x5013ab8 is 40 bytes inside a block of size 224 free'd
==22274==    at 0x484A61D: operator delete(void*, unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4917113: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:43)
==22274==    by 0x4917187: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:46)
==22274==    by 0x4900A8E: pc_tree::PCTree::~PCTree() (PCTree_construction.cpp:281)
==22274==    by 0x12AB2D: std::PQTree::~PQTree() (pqtree.h:69)
==22274==    by 0x12A312: main (tst.cxx:34)
==22274==  Block was alloc'd at
==22274==    at 0x4846FA3: operator new(unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4900F43: pc_tree::PCTree::newNode(pc_tree::PCNodeType, pc_tree::PCNode*, int) (PCTree_construction.cpp:341)
==22274==    by 0x48FD5E2: pc_tree::PCTree::PCTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*, bool, pc_tree::PCTreeForest*) (PCTree_construction.cpp:107)
==22274==    by 0x1304E1: std::PQTree::PQTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, int, bool, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*) (pqtree.cxx:46)
==22274==    by 0x12A2EA: main (tst.cxx:34)
==22274== 
==22274== 
==22274== 1 errors in context 13 of 15:
==22274== Invalid read of size 8
==22274==    at 0x12A986: pc_tree::PCNode::index() const (PCNode.h:506)
==22274==    by 0x48DD335: pc_tree::uid_utils::nodeToID(std::ostream&, pc_tree::PCNode*, int) (PCTree_basic.cpp:204)
==22274==    by 0x14AC53: void std::__invoke_impl<void, void (*&)(std::ostream&, pc_tree::PCNode*, int), std::ostream&, pc_tree::PCNode*, int>(std::__invoke_other, void (*&)(std::ostream&, pc_tree::PCNode*, int), std::ostream&, pc_tree::PCNode*&&, int&&) (invoke.h:61)
==22274==    by 0x144A8E: std::enable_if<is_invocable_r_v<void, void (*&)(std::ostream&, pc_tree::PCNode*, int), std::ostream&, pc_tree::PCNode*, int>, void>::type std::__invoke_r<void, void (*&)(std::ostream&, pc_tree::PCNode*, int), std::ostream&, pc_tree::PCNode*, int>(void (*&)(std::ostream&, pc_tree::PCNode*, int), std::ostream&, pc_tree::PCNode*&&, int&&) (invoke.h:111)
==22274==    by 0x13E03F: std::_Function_handler<void (std::ostream&, pc_tree::PCNode*, int), void (*)(std::ostream&, pc_tree::PCNode*, int)>::_M_invoke(std::_Any_data const&, std::ostream&, pc_tree::PCNode*&&, int&&) (std_function.h:290)
==22274==    by 0x48E4DBC: std::function<void (std::ostream&, pc_tree::PCNode*, int)>::operator()(std::ostream&, pc_tree::PCNode*, int) const (std_function.h:591)
==22274==    by 0x48DE85D: pc_tree::PCTree::uniqueIDRooted(std::ostream&, std::function<void (std::ostream&, pc_tree::PCNode*, int)> const&, std::function<bool (pc_tree::PCNode*, pc_tree::PCNode*)> const&, bool) (PCTree_basic.cpp:371)
==22274==    by 0x134822: pc_tree::PCTree::uniqueIDRooted[abi:cxx11](std::function<void (std::ostream&, pc_tree::PCNode*, int)> const&, std::function<bool (pc_tree::PCNode*, pc_tree::PCNode*)> const&, bool) (PCTree.h:650)
==22274==    by 0x131D48: std::PQTree::indexRooted[abi:cxx11]() (pqtree.cxx:216)
==22274==    by 0x12A3C5: main (tst.cxx:36)
==22274==  Address 0x5013aa0 is 16 bytes inside a block of size 224 free'd
==22274==    at 0x484A61D: operator delete(void*, unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4917113: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:43)
==22274==    by 0x4917187: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:46)
==22274==    by 0x4900A8E: pc_tree::PCTree::~PCTree() (PCTree_construction.cpp:281)
==22274==    by 0x12AB2D: std::PQTree::~PQTree() (pqtree.h:69)
==22274==    by 0x12A312: main (tst.cxx:34)
==22274==  Block was alloc'd at
==22274==    at 0x4846FA3: operator new(unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4900F43: pc_tree::PCTree::newNode(pc_tree::PCNodeType, pc_tree::PCNode*, int) (PCTree_construction.cpp:341)
==22274==    by 0x48FD5E2: pc_tree::PCTree::PCTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*, bool, pc_tree::PCTreeForest*) (PCTree_construction.cpp:107)
==22274==    by 0x1304E1: std::PQTree::PQTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, int, bool, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*) (pqtree.cxx:46)
==22274==    by 0x12A2EA: main (tst.cxx:34)
==22274== 
==22274== 
==22274== 1 errors in context 14 of 15:
==22274== Invalid read of size 8
==22274==    at 0x13D043: pc_tree::IntrusiveList<pc_tree::PCNode>::iterator::operator++() (IntrusiveList.h:60)
==22274==    by 0x137CBC: pc_tree::IntrusiveList<pc_tree::PCNode>::iterator::operator++(int) (IntrusiveList.h:66)
==22274==    by 0x132067: std::PQTree::checkValid() const (pqtree.cxx:228)
==22274==    by 0x131CCF: std::PQTree::indexRooted[abi:cxx11]() (pqtree.cxx:215)
==22274==    by 0x12A3C5: main (tst.cxx:36)
==22274==  Address 0x5013d20 is 0 bytes inside a block of size 224 free'd
==22274==    at 0x484A61D: operator delete(void*, unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4917113: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:43)
==22274==    by 0x4917187: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:46)
==22274==    by 0x4900A8E: pc_tree::PCTree::~PCTree() (PCTree_construction.cpp:281)
==22274==    by 0x12AB2D: std::PQTree::~PQTree() (pqtree.h:69)
==22274==    by 0x12A312: main (tst.cxx:34)
==22274==  Block was alloc'd at
==22274==    at 0x4846FA3: operator new(unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4900F43: pc_tree::PCTree::newNode(pc_tree::PCNodeType, pc_tree::PCNode*, int) (PCTree_construction.cpp:341)
==22274==    by 0x48FD5E2: pc_tree::PCTree::PCTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*, bool, pc_tree::PCTreeForest*) (PCTree_construction.cpp:107)
==22274==    by 0x1304E1: std::PQTree::PQTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, int, bool, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*) (pqtree.cxx:46)
==22274==    by 0x12A2EA: main (tst.cxx:34)
==22274== 
==22274== 
==22274== 1 errors in context 15 of 15:
==22274== Invalid read of size 8
==22274==    at 0x12A986: pc_tree::PCNode::index() const (PCNode.h:506)
==22274==    by 0x131EAA: std::PQTree::checkValid() const (pqtree.cxx:230)
==22274==    by 0x131CCF: std::PQTree::indexRooted[abi:cxx11]() (pqtree.cxx:215)
==22274==    by 0x12A3C5: main (tst.cxx:36)
==22274==  Address 0x5013d30 is 16 bytes inside a block of size 224 free'd
==22274==    at 0x484A61D: operator delete(void*, unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4917113: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:43)
==22274==    by 0x4917187: pc_tree::PCTreeForest::~PCTreeForest() (PCTreeForest.cpp:46)
==22274==    by 0x4900A8E: pc_tree::PCTree::~PCTree() (PCTree_construction.cpp:281)
==22274==    by 0x12AB2D: std::PQTree::~PQTree() (pqtree.h:69)
==22274==    by 0x12A312: main (tst.cxx:34)
==22274==  Block was alloc'd at
==22274==    at 0x4846FA3: operator new(unsigned long) (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==22274==    by 0x4900F43: pc_tree::PCTree::newNode(pc_tree::PCNodeType, pc_tree::PCNode*, int) (PCTree_construction.cpp:341)
==22274==    by 0x48FD5E2: pc_tree::PCTree::PCTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*, bool, pc_tree::PCTreeForest*) (PCTree_construction.cpp:107)
==22274==    by 0x1304E1: std::PQTree::PQTree(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, int, bool, pc_tree::RegisteredArray<pc_tree::PCTreeRegistry, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, true, pc_tree::PCTreeRegistry>*) (pqtree.cxx:46)
==22274==    by 0x12A2EA: main (tst.cxx:34)
==22274== 
==22274== ERROR SUMMARY: 15 errors from 15 contexts (suppressed: 0 from 0)
