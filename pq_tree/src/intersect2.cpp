/** \file
 * \brief Implementation for pc_tree::PCTree intersection method
 *
 * \author Simon D. Fink <ogdf@niko.fink.bayern>
 *
 * \par License:
 * This file is part of the Open Graph Drawing Framework (OGDF).
 *
 * \par
 * Copyright (C)<br>
 * See README.md in the OGDF root directory for details.
 *
 * \par
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * Version 2 or 3 as published by the Free Software Foundation;
 * see the file LICENSE.txt included in the packaging of this file
 * for details.
 *
 * \par
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * \par
 * You should have received a copy of the GNU General Public
 * License along with this program; if not, see
 * http://www.gnu.org/copyleft/gpl.html
 */

#include <pctree/PCTree.h>

#include <queue>
using namespace pc_tree;

bool PCTree::intersect(PCTree& other, PCTreeNodeArray<PCNode*>& mapping) {
	OGDF_HEAVY_ASSERT(checkValid() && other.checkValid());
	OGDF_ASSERT(m_leaves.size() == other.m_leaves.size());
	OGDF_ASSERT(mapping.registeredAt() == &other.m_forest->m_nodeArrayRegistry);
	if (other.isTrivial()) {
		return true;
	}

#ifdef OGDF_DEBUG
	size_t oldLeaves = m_leaves.size();
#endif
	PCTreeNodeArray<std::vector<PCNode*>> blockNodes(*this);
	PCTreeNodeArray<std::vector<PCNode*>> subtreeNodes(*this);
	PCTreeNodeArray<PCNode*> leafPartner(*this, nullptr);
	PCTreeNodeArray<bool> isFront(*this, false);
	bool possible = other.findNodeRestrictions(*this, mapping, blockNodes, subtreeNodes,
			leafPartner, isFront);
	restoreSubtrees(blockNodes, subtreeNodes, leafPartner, isFront);
	OGDF_ASSERT(oldLeaves == m_leaves.size());

	return possible;
}
