file(REMOVE_RECURSE
  ".1"
  "libPQTree.pdb"
  "libPQTree.so"
  "libPQTree.so.1"
  "libPQTree.so.1.0"
)

# Per-language clean rules from dependency scanning.
foreach(lang CXX)
  include(CMakeFiles/PQTree.dir/cmake_clean_${lang}.cmake OPTIONAL)
endforeach()
