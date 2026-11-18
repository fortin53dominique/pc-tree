// Selects the PCTree implementation.
// The default is the original version (PCTree_orig.h); configuring CMake with
// -DPCTREE_VARIANT=extd defines PCTREE_EXTD and selects PCTree_extd.h instead.
#pragma once

#ifdef PCTREE_EXTD
#	include <pctree/PCTree_extd.h>
#else
#	include <pctree/PCTree_orig.h>
#endif
