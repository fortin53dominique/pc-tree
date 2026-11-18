// Selects the PCNode implementation.
// The default is the original version (PCNode_orig.h); configuring CMake with
// -DPCTREE_VARIANT=extd defines PCTREE_EXTD and selects PCNode_extd.h instead.
#pragma once

#ifdef PCTREE_EXTD
#	include <pctree/PCNode_extd.h>
#else
#	include <pctree/PCNode_orig.h>
#endif
