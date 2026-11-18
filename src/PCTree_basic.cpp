/** \file
 * \brief Implementation for pc_tree::PCTree basic methods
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

#include <pctree/PCNode.h>
#include <pctree/PCTree.h>

#include <queue>
#include <stack>
#include <variant>
// Polar coordinates
#include <pctree/PCPolarData.h>
#include <utility>   // pair  
#include <map>     
#include <iostream>     // cout
#include <cmath>  //Pi

namespace pc_tree {

  bool PCTree::isTrivial() const {
    if (m_leaves.empty()) {
      OGDF_ASSERT(m_rootNode == nullptr);
      return true;
    }
    return m_rootNode->getNodeType() == PCNodeType::PNode
      && m_rootNode->m_childCount == m_leaves.size();
  }

  // void PCTree::getTree(Graph& tree, GraphAttributes* g_a, PCTreeNodeArray<ogdf::node>& pc_repr,
  // 		ogdf::NodeArray<PCNode*>* g_repr, bool mark_full, bool show_sibs) const {
  // 	tree.clear();
  //
  // 	if (m_leaves.empty()) {
  // 		return;
  // 	}
  //
  // 	bool nodeGraphics = false, nodeLabel = false, edgeStyle = false, edgeLabel = false;
  // 	if (g_a != nullptr) {
  // 		nodeGraphics = g_a->has(GraphAttributes::nodeGraphics);
  // 		nodeLabel = g_a->has(GraphAttributes::nodeLabel);
  // 		edgeStyle = g_a->has(GraphAttributes::edgeStyle);
  // 		edgeLabel = g_a->has(GraphAttributes::edgeLabel);
  // 	}
  //
  // 	for (PCNode* pc_node : allNodes()) {
  // 		ogdf::node g_node = pc_repr[pc_node] = tree.newNode();
  // 		if (g_repr != nullptr) {
  // 			(*g_repr)[g_node] = pc_node;
  // 		}
  //
  // 		if (nodeGraphics) {
  // 			if (pc_node->m_nodeType == PCNodeType::CNode) {
  // 				g_a->shape(g_node) = Shape::Rhomb;
  // 			} else if (pc_node->m_nodeType == PCNodeType::PNode) {
  // 				g_a->shape(g_node) = Shape::Ellipse;
  // 			} else {
  // 				OGDF_ASSERT(pc_node->isLeaf());
  // 				g_a->shape(g_node) = Shape::Triangle;
  // 			}
  // 			if (mark_full) {
  // 				NodeLabel label = pc_node->getLabel();
  // 				if (label == NodeLabel::Full) {
  // 					g_a->fillColor(g_node) = (Color(Color::Name::Darkblue));
  // 				} else if (label == NodeLabel::Partial) {
  // 					g_a->fillColor(g_node) = (Color(Color::Name::Lightblue));
  // 				}
  // 			}
  // 		}
  // 		if (nodeLabel) {
  // 			g_a->label(g_node) = std::to_string(pc_node->index());
  // 		}
  // 		PCNode* parent = pc_node->getParent();
  // 		if (parent != nullptr) {
  // 			ogdf::edge e = tree.newEdge(pc_repr[parent], g_node);
  // 			if (edgeStyle) {
  // 				if (pc_node->m_parentPNode != nullptr) {
  // 					g_a->strokeType(e) = ogdf::StrokeType::Solid;
  // 				} else if (pc_node->m_parentCNodeId != UNIONFINDINDEX_EMPTY) {
  // 					g_a->strokeType(e) = ogdf::StrokeType::Dot;
  // 				} else {
  // 					g_a->strokeType(e) = ogdf::StrokeType::None;
  // 				}
  //
  // 				if (parent->getChild1() == pc_node) {
  // 					g_a->strokeColor(e) = (Color(Color::Name::Red));
  // 				}
  // 				if (parent->getChild2() == pc_node) {
  // 					g_a->strokeColor(e) = (Color(Color::Name::Green));
  // 				}
  // 			}
  // 			if (edgeLabel) {
  // 				if (parent->getChild1() == pc_node) {
  // 					g_a->label(e) = "c1";
  // 				}
  // 				if (parent->getChild2() == pc_node) {
  // 					g_a->label(e) = "c2";
  // 				}
  // 			}
  // 		}
  // 	}
  // 	if (!show_sibs) {
  // 		return;
  // 	}
  // 	for (PCNode* pc_node : allNodes()) {
  // 		ogdf::node g_node = pc_repr[pc_node];
  // 		//        PCNode* parent = pc_node->getParent();
  // 		if (pc_node->getSibling1() != nullptr) {
  // 			ogdf::edge e = tree.newEdge(g_node, pc_repr[pc_node->getSibling1()]);
  // 			if (edgeStyle) {
  // 				g_a->strokeType(e) = ogdf::StrokeType::Dash;
  // 				g_a->strokeColor(e) = Color(Color::Name::Red);
  // 			}
  // 			if (edgeLabel) {
  // 				g_a->label(e) = "s1";
  // 			}
  // 		}
  // 		if (pc_node->getSibling2() != nullptr) {
  // 			ogdf::edge e = tree.newEdge(g_node, pc_repr[pc_node->getSibling2()]);
  // 			if (edgeStyle) {
  // 				g_a->strokeType(e) = ogdf::StrokeType::Dash;
  // 				g_a->strokeColor(e) = Color(Color::Name::Green);
  // 			}
  // 			if (edgeLabel) {
  // 				g_a->label(e) = "s2";
  // 			}
  // 		}
  // 	}
  // }

  std::ostream& operator<<(std::ostream& os, const PCTree& tree) { return os << &tree; }

  std::ostream& operator<<(std::ostream& os, const PCTree* tree) {
    std::stack<std::variant<PCNode*, std::string>> stack;
    stack.push(tree->m_rootNode);
    if (tree->m_rootNode == nullptr) {
      return os << "empty";
    }

    while (!stack.empty()) {
      auto next = stack.top();
      stack.pop();

      // Next stack element is either a string we need to append or an arc pointing to a
      // subtree we still need to process.
      if (std::holds_alternative<std::string>(next)) {
	os << std::get<std::string>(next);
	continue;
      }

      PCNode* base = std::get<PCNode*>(next);
      if (base->m_nodeType == PCNodeType::CNode) {
	os << base->m_id << ":[";
	stack.push("]");
      } else if (base->m_nodeType == PCNodeType::PNode) {
	os << base->m_id << ":(";
	stack.push(")");
      } else if (base->m_nodeType == PCNodeType::RNode) {
	os << base->m_id << ":<";
	stack.push(">");
      } else {
	OGDF_ASSERT(base->m_nodeType == PCNodeType::Leaf);
	if (base != tree->m_rootNode) {
	  os << base->m_id;
	  continue;
	} else {
	  os << base->m_id << ":{";
	  stack.push("}");
	}
      }

      bool space = false;
      for (PCNode* node : base->children()) {
	if (space) {
	  stack.push(", ");
	}
	OGDF_ASSERT(node != nullptr);
	stack.emplace(node);
	space = true;
      }
    }

    return os;
  }

  void uid_utils::nodeToID(std::ostream& os, PCNode* n, int pos) {
    os << n->index();
    if (!n->isLeaf()) {
      os << ":";
    }
  }

  void uid_utils::nodeToPosition(std::ostream& os, PCNode* n, int pos) {
    os << pos;
    if (!n->isLeaf()) {
      os << ":";
    }
  }

  void uid_utils::leafToID(std::ostream& os, PCNode* n, int pos) {
    if (n->isLeaf()) {
      os << n->index();
    }
  }

  void uid_utils::leafToPosition(std::ostream& os, PCNode* n, int pos) {
    if (n->isLeaf()) {
      os << pos;
    }
  }

  bool uid_utils::compareNodesByID(PCNode* a, PCNode* b) { return a->index() < b->index(); }

  std::ostream& PCTree::uniqueID(std::ostream& os,
				 const std::function<void(std::ostream& os, PCNode*, int)>& printNode,
				 const std::function<bool(PCNode*, PCNode*)>& compareNodes) {
    if (m_rootNode == nullptr) {
      return os << "empty";
    }
    std::vector<PCNode*> sortedLeaves(m_leaves.begin(), m_leaves.end());
    std::sort(sortedLeaves.begin(), sortedLeaves.end(), compareNodes);

    PCTreeNodeArray<int> order(*this, -1);
    int i = 0;
    for (PCNode* leaf : sortedLeaves) {
      order[leaf] = i++;
    }

    PCNode* lastLeaf = sortedLeaves.back();
    sortedLeaves.resize(m_leaves.size() - 1);
    std::vector<PCNode*> fullNodeOrder;
    {
      resetTempData();
      markFull(sortedLeaves.begin(), sortedLeaves.end(), &fullNodeOrder);
    }
    for (PCNode* node : fullNodeOrder) {
      order[node] = i++;
    }

    std::stack<std::variant<PCNode*, std::string>> stack;
    stack.push(fullNodeOrder.back());
    while (!stack.empty()) {
      auto next = stack.top();
      stack.pop();

      if (std::holds_alternative<std::string>(next)) {
	os << std::get<std::string>(next);
	continue;
      }

      PCNode* node = std::get<PCNode*>(next);
      std::list<PCNode*> children;
      if (node->m_nodeType == PCNodeType::CNode) {
	printNode(os, node, order[node]);
	os << "[";
	stack.push("]");
	if (node == fullNodeOrder.back()) {
	  children.assign(node->neighbors().begin(), node->neighbors().end());
	  PCNode* minChild = *std::min_element(children.begin(), children.end(),
					       [&order](PCNode* elem, PCNode* min) { return order[elem] < order[min]; });
	  while (children.front() != minChild) {
	    children.push_back(children.front());
	    children.pop_front();
	  }
	  PCNode* second = *(++children.begin());
	  if (order[second] > order[children.back()]) {
	    children.push_back(children.front());
	    children.pop_front();
	    children.reverse();
	  }
	  second = *(++children.begin());
	  OGDF_ASSERT(children.front() == minChild);
	  OGDF_ASSERT(order[second] < order[children.back()]);
	} else {
	  PCNode* informedNeighbor = nullptr;
	  for (PCNode* neigh : node->neighbors()) {
	    if (order[neigh] > order[node]) {
	      OGDF_ASSERT(informedNeighbor == nullptr);
	      informedNeighbor = neigh;
	    }
	  }
	  OGDF_ASSERT(informedNeighbor != nullptr);
	  PCNode* neigh1 = node->getNextNeighbor(nullptr, informedNeighbor);
	  PCNode* neigh2 = node->getNextNeighbor(neigh1, informedNeighbor);
	  if (order[neigh2] < order[neigh1]) {
	    std::swap(neigh1, neigh2);
	  }
	  for (PCNode *pred = informedNeighbor, *curr = neigh1; curr != informedNeighbor;
	       node->proceedToNextNeighbor(pred, curr)) {
	    children.push_back(curr);
	  }
	}
      } else if (node->m_nodeType == PCNodeType::PNode) {
	printNode(os, node, order[node]);
	if (node->getDegree() <= 3) {
	  os << "[";
	  stack.push("]");
	} else {
	  os << "(";
	  stack.push(")");
	}
	std::vector<PCNode*>& fullNeighbors = node->tempInfo().fullNeighbors;
	children.assign(fullNeighbors.begin(), fullNeighbors.end());
	if (node == fullNodeOrder.back()) {
	  children.push_back(lastLeaf);
	}
	children.sort([&order](PCNode* a, PCNode* b) { return order[a] < order[b]; });
      } else if (node->m_nodeType == PCNodeType::RNode) { // TODO almost same as PNode
	printNode(os, node, order[node]);
	os << "<TODO ";
	stack.push(">");
	std::vector<PCNode*>& fullNeighbors = node->tempInfo().fullNeighbors;
	children.assign(fullNeighbors.begin(), fullNeighbors.end());
	if (node == fullNodeOrder.back()) {
	  children.push_back(lastLeaf);
	}
	children.sort([&order](PCNode* a, PCNode* b) { return order[a] < order[b]; });
      } else {
	OGDF_ASSERT(node->m_nodeType == PCNodeType::Leaf);
	printNode(os, node, order[node]);
	continue;
      }
      if (node == fullNodeOrder.back()) {
	OGDF_ASSERT(children.size() == node->tempInfo().fullNeighbors.size() + 1);
      } else {
	OGDF_ASSERT(children.size() == node->tempInfo().fullNeighbors.size());
      }
      OGDF_ASSERT(order[children.front()] < order[children.back()]);

      bool space = false;
      for (PCNode* child : children) {
	if (space) {
	  stack.push(", ");
	}
	OGDF_ASSERT(child != nullptr);
	stack.push(child);
	space = true;
      }
    }

    return os;
  }

  std::ostream& PCTree::uniqueIDRooted(std::ostream& os,
				       const std::function<void(std::ostream& os, PCNode*, int)>& printNode,
				       const std::function<bool(PCNode*, PCNode*)>& compareNodes, bool print_root) {
    if (m_rootNode == nullptr) {
      return os << "empty";
    }
    int pos = 0;
    std::stack<std::variant<PCNode*, std::string>> stack;
    std::vector<PCNode*> children;
    stack.push(m_rootNode);
    while (!stack.empty()) {
      auto next = stack.top();
      stack.pop();

      if (std::holds_alternative<std::string>(next)) {
	os << std::get<std::string>(next);
	continue;
      }

      PCNode* node = std::get<PCNode*>(next);
      printNode(os, node, pos);
      pos++;
      if (node->m_nodeType == PCNodeType::CNode) {
	os << "[";
	stack.push("]");
	children.assign(node->children().begin(), node->children().end());
	if (compareNodes(children.back(), children.front())) {
	  std::reverse(children.begin(), children.end());
	}
      } else if (node->m_nodeType == PCNodeType::PNode) {
	if (node->getDegree() <= 3) {
	  os << "[";
	  stack.push("]");
	} else {
	  os << "(";
	  stack.push(")");
	}
	children.assign(node->children().begin(), node->children().end());
	std::sort(children.begin(), children.end(), compareNodes);
      } else if (node->m_nodeType == PCNodeType::RNode) { // TODO almost same as Pnode
	if (node->getDegree() <= 3) {
	  os << "<";
	  stack.push(">");
	} else {
	  os << "<";
	  stack.push(">");
	}
	children.assign(node->children().begin(), node->children().end());
	std::sort(children.begin(), children.end(), compareNodes);
      } else {
	OGDF_ASSERT(node->m_nodeType == PCNodeType::Leaf);
	if (print_root && node == m_rootNode) {
	  printNode(os, node, pos);
	  pos++;
	  os << "{";
	  stack.push("}");
	}
	if (node->getChildCount() > 0) {
	  OGDF_ASSERT(node == m_rootNode);
	  stack.push(node->getOnlyChild());
	}
	continue;
      }
      OGDF_ASSERT(!compareNodes(children.back(), children.front()));

      bool space = false;
      for (PCNode* child : children) {
	if (space) {
	  stack.push(", ");
	}
	OGDF_ASSERT(child != nullptr);
	stack.push(child);
	space = true;
      }
      children.clear();
    }

    return os;
  }

  std::ostream& operator<<(std::ostream& os, const PCNodeType t) {
    switch (t) {
    case PCNodeType::Leaf:
      return os << "Leaf";
    case PCNodeType::PNode:
      return os << "PNode";
    case PCNodeType::CNode:
      return os << "CNode";
    case PCNodeType::RNode:
      return os << "RNode";
    default:
      OGDF_ASSERT(false);
      return os << "PCNodeType???";
    }
  }

  std::ostream& operator<<(std::ostream& os, const NodeLabel l) {
    switch (l) {
    case NodeLabel::Unknown:
      return os << "Empty/Unknown";
    case NodeLabel::Partial:
      return os << "Partial";
    case NodeLabel::Full:
      return os << "Full";
    default:
      OGDF_ASSERT(false);
      return os << "NodeLabel???";
    }
  }

  bool PCTree::isValidOrder(const std::vector<PCNode*>& order) const {
    OGDF_ASSERT(order.size() == m_leaves.size());
    PCTreeNodeArray<PCNode*> leafMapping(*this);
    PCTree copy(*this, leafMapping);
    PCNode* previous = nullptr;
    for (PCNode* node : order) {
      OGDF_ASSERT(node->m_forest == m_forest);
      if (previous == nullptr) {
	previous = node;
	continue;
      }
      if (!copy.makeConsecutive({leafMapping[previous], leafMapping[node]})) {
	return false;
      }
      previous = node;
    }
#ifdef OGDF_DEBUG
    OGDF_ASSERT(copy.possibleOrders<int>() == 2);
    OGDF_ASSERT(copy.makeConsecutive({leafMapping[order.front()], leafMapping[order.back()]}));
    std::list<PCNode*> res_order;
    copy.currentLeafOrder(res_order);
    OGDF_ASSERT(res_order.size() == order.size());
    for (size_t i = 0; res_order.front() != leafMapping[order.front()]; i++) {
      res_order.push_back(res_order.front());
      res_order.pop_front();
      OGDF_ASSERT(i < order.size());
    }
    if (res_order.back() != leafMapping[order.back()]) {
      std::reverse(res_order.begin(), res_order.end());
      res_order.push_front(res_order.back());
      res_order.pop_back();
    }
    OGDF_ASSERT(res_order.size() == order.size());
    int i = 0;
    for (PCNode* n : res_order) {
      OGDF_ASSERT(n == leafMapping[order.at(i)]);
      ++i;
    }
#endif

    return true;
  }

  int PCTREE_DEBUG_CHECK_FREQ = 10;
  int PCTREE_DEBUG_CHECK_CNT = 0;

  bool PCTree::checkValid(bool allow_small_deg) const {
#ifdef OGDF_DEBUG
    if (PCTREE_DEBUG_CHECK_FREQ == 0) {
      return true;
    }
    ++PCTREE_DEBUG_CHECK_CNT;
    if (PCTREE_DEBUG_CHECK_CNT % PCTREE_DEBUG_CHECK_FREQ != 0) {
      return true;
    }

    if (m_rootNode == nullptr) {
      OGDF_ASSERT(m_leaves.size() == 0);
      OGDF_ASSERT(m_pNodeCount == 0);
      OGDF_ASSERT(m_cNodeCount == 0);
      OGDF_ASSERT(m_rNodeCount == 0);
      return true;
    }

    OGDF_ASSERT(m_rootNode->getParent() == nullptr);
    for (PCNode* leaf : m_leaves) {
      OGDF_ASSERT(leaf->isLeaf());
      if (leaf == m_rootNode) {
	OGDF_ASSERT(leaf->getChildCount() <= 1);
      } else {
	OGDF_ASSERT(leaf->getChildCount() == 0);
      }
    }

    if (m_leaves.size() == 0) {
      OGDF_ASSERT(m_rootNode->getDegree() == 0);
      OGDF_ASSERT(!m_rootNode->isLeaf());
      OGDF_ASSERT(m_pNodeCount + m_cNodeCount == 1); //TODO RNode
      return true;
    } else if (m_leaves.size() == 1) {
      if (m_rootNode->isLeaf()) {
	OGDF_ASSERT(m_rootNode == m_leaves.front());
	if (m_rootNode->getDegree() == 1) {
	  OGDF_ASSERT(m_pNodeCount + m_cNodeCount == 1);
	  OGDF_ASSERT(m_rootNode->getOnlyChild()->isValidNode(m_forest));
	  OGDF_ASSERT(m_rootNode->getOnlyChild()->getChildCount() == 0);
	  OGDF_ASSERT(!m_rootNode->getOnlyChild()->isLeaf());
	} else {
	  OGDF_ASSERT(m_pNodeCount + m_cNodeCount == 0);
	}
      } else {
	OGDF_ASSERT(m_rootNode->getOnlyChild()->isValidNode(m_forest));
	OGDF_ASSERT(m_rootNode->getOnlyChild() == m_leaves.front());
	OGDF_ASSERT(m_rootNode->getOnlyChild()->isLeaf());
      }
      return true;
    } else if (m_leaves.size() == 2) {
      OGDF_ASSERT(m_pNodeCount + m_cNodeCount == 1);//TODO RNode
      if (m_rootNode->isLeaf()) {
	OGDF_ASSERT(!m_rootNode->getOnlyChild()->isLeaf());
	if (m_rootNode == m_leaves.front()) {
	  OGDF_ASSERT(m_rootNode->getOnlyChild()->getOnlyChild() == m_leaves.back());
	} else {
	  OGDF_ASSERT(m_rootNode == m_leaves.back());
	  OGDF_ASSERT(m_rootNode->getOnlyChild()->getOnlyChild() == m_leaves.front());
	}
      } else {
	if (m_rootNode->getChild1() == m_leaves.front()) {
	  OGDF_ASSERT(m_rootNode->getChild2() == m_leaves.back());
	} else {
	  OGDF_ASSERT(m_rootNode->getChild2() == m_leaves.front());
	  OGDF_ASSERT(m_rootNode->getChild1() == m_leaves.back());
	}
      }
      return true;
    }
    OGDF_ASSERT(m_leaves.size() > 2);

    // bottom-up
    std::queue<PCNode*> todo;
    for (PCNode* leaf : m_leaves) {
      if (leaf != m_rootNode) {
	todo.push(leaf);
      }
    }
    if (m_rootNode->isLeaf()) {
      OGDF_ASSERT(todo.size() == m_leaves.size() - 1);
    } else {
      OGDF_ASSERT(todo.size() == m_leaves.size());
    }
    PCNode* lastLeaf = todo.back();
    bool leaves_done = false, root_found = false;
    size_t leaves_found = 0, p_nodes_found = 0, c_nodes_found = 0, r_nodes_found = 0;
    std::vector<PCNode*> id_seen(m_forest->m_nextNodeId, nullptr);
    while (!todo.empty()) {
      PCNode* node = todo.front();
      todo.pop();

      if (id_seen.at(node->m_id) == node) {
	OGDF_ASSERT(leaves_done);
	continue;
      }
      OGDF_ASSERT(node->isValidNode(m_forest));
      OGDF_ASSERT(id_seen[node->m_id] == nullptr);
      id_seen[node->m_id] = node;
      PCNode* parent = node->getParent();
      OGDF_ASSERT((node == m_rootNode) == (parent == nullptr));
      if (node == m_rootNode) {
	OGDF_ASSERT(leaves_done);
	root_found = true;
      } else {
	OGDF_ASSERT(leaves_done == (node->m_nodeType != PCNodeType::Leaf));
	todo.push(parent);
      }

      if (node->m_nodeType == PCNodeType::PNode) {
	p_nodes_found++;
      } else if (node->m_nodeType == PCNodeType::CNode) {
	c_nodes_found++;
      } else if (node->m_nodeType == PCNodeType::RNode) {
	r_nodes_found++;
      } else {
	OGDF_ASSERT(node->isLeaf());
	leaves_found++;
	if (node == m_rootNode) {
	  OGDF_ASSERT(node->getChildCount() == 1);
	} else {
	  OGDF_ASSERT(node->getChildCount() == 0);
	}
      }

      if (node == lastLeaf) {
	leaves_done = true;
      }
    }
    OGDF_ASSERT(leaves_done);
    OGDF_ASSERT(root_found);
    OGDF_ASSERT(leaves_found == m_leaves.size());
    OGDF_ASSERT(p_nodes_found == m_pNodeCount);
    OGDF_ASSERT(c_nodes_found == m_cNodeCount);
    OGDF_ASSERT(r_nodes_found == m_rNodeCount);

    // top-down
    leaves_found = p_nodes_found = c_nodes_found = r_nodes_found= 0;
    OGDF_ASSERT(todo.empty());
    todo.push(m_rootNode);
    while (!todo.empty()) {
      PCNode* node = todo.front();
      todo.pop();
      OGDF_ASSERT(id_seen[node->m_id] == node);

      if (node->m_nodeType == PCNodeType::PNode) {
	p_nodes_found++;
      } else if (node->m_nodeType == PCNodeType::CNode) {
	c_nodes_found++;
      } else if (node->m_nodeType == PCNodeType::RNode) {
	r_nodes_found++;
      } else {
	OGDF_ASSERT(node->isLeaf());
	leaves_found++;
      }

      OGDF_ASSERT(node->getDegree() >= 1);
      if (node->m_nodeType != PCNodeType::Leaf && !allow_small_deg) {
	OGDF_ASSERT(node->getDegree() >= 3);
      }

      // also check that all my children know me and that my degree is right
      PCNode* pred = nullptr;
      PCNode* curr = node->m_child1;
      size_t children = 0;
      while (curr != nullptr) {
	todo.push(curr);
	OGDF_ASSERT(curr->getParent() == node);
	if (node->getNodeType() == PCNodeType::CNode) {
	  OGDF_ASSERT(curr->m_parentPNode == nullptr);
	  OGDF_ASSERT(curr->m_parentCNodeId
		      == node->m_nodeListIndex); // getParent() updates parentCNodeId
	} else {
	  OGDF_ASSERT(curr->m_parentPNode == node);
	  OGDF_ASSERT(curr->m_parentCNodeId == UNIONFINDINDEX_EMPTY);
	}
	children++;
	proceedToNextSibling(pred, curr);
      }
      OGDF_ASSERT(children == node->m_childCount);
      OGDF_ASSERT(pred == node->m_child2);
    }
    OGDF_ASSERT(leaves_found == m_leaves.size());
    OGDF_ASSERT(p_nodes_found == m_pNodeCount);
    OGDF_ASSERT(c_nodes_found == m_cNodeCount);
    OGDF_ASSERT(r_nodes_found == m_rNodeCount);

    OGDF_ASSERT(m_forest->m_cNodes.size() >= m_cNodeCount);
#endif
    return true;
  }

  void PCTree::getRestrictions(std::vector<std::vector<PCNode*>>& restrictions,
			       PCNode* fixedLeaf) const {
    PCTreeNodeArray<size_t> readyChildren(*this, 0);
    PCTreeNodeArray<std::list<PCNode*>> subtreeLeaves(*this);
    std::queue<PCNode*> todo;
    for (PCNode* leaf : m_leaves) {
      if (leaf == fixedLeaf) {
	continue;
      }
      subtreeLeaves[leaf].push_back(leaf);
      PCNode* next = leaf == m_rootNode ? leaf->getOnlyChild() : leaf->getParent();
      if ((readyChildren[next] += 1) == next->getDegree() - 1) {
	todo.push(next);
      }
    }
#ifdef OGDF_DEBUG
    PCNode* central = nullptr;
#endif
    while (!todo.empty()) {
      PCNode* node = todo.front();
      todo.pop();
      OGDF_ASSERT(node);
      OGDF_ASSERT(node != fixedLeaf);

      PCNode* next = nullptr;
      PCNode* parent = node->getParent();
      if (parent != nullptr && subtreeLeaves[parent].empty()
	  && !(parent == m_rootNode && parent->isLeaf())) {
	next = parent;
      }
#ifndef OGDF_DEBUG
      else
#endif
	{
	  for (PCNode* neigh : node->neighbors()) {
	    if (subtreeLeaves[neigh].empty()) {
	      OGDF_ASSERT(next == nullptr || (next == parent && neigh == parent));
	      next = neigh;
#ifndef OGDF_DEBUG
	      break;
#endif
	    }
	  }
	}
#ifdef OGDF_DEBUG
      if (next == nullptr) {
	OGDF_ASSERT(fixedLeaf == nullptr);
	OGDF_ASSERT(central == nullptr);
	OGDF_ASSERT(todo.empty());
	central = node;
      }
#endif

      PCNode* pred = nullptr;
      for (PCNode* curr : node->neighbors(next)) {
	if (curr == next) {
	  continue;
	}
	OGDF_ASSERT(!subtreeLeaves[curr].empty());
	if (node->m_nodeType == PCNodeType::CNode && pred != nullptr) {
	  unsigned long size = subtreeLeaves[pred].size() + subtreeLeaves[curr].size();
	  if (!isTrivialRestriction(size)) {
	    std::vector<PCNode*>& back = restrictions.emplace_back();
	    back.reserve(size);
	    back.insert(back.end(), subtreeLeaves[pred].begin(), subtreeLeaves[pred].end());
	    back.insert(back.end(), subtreeLeaves[curr].begin(), subtreeLeaves[curr].end());
	  }
	}
	if (pred != nullptr) {
	  subtreeLeaves[node].splice(subtreeLeaves[node].end(), subtreeLeaves[pred]);
	}
	pred = curr;
      }
      if (pred != next) {
	subtreeLeaves[node].splice(subtreeLeaves[node].end(), subtreeLeaves[pred]);
      }

      if (node->m_nodeType == PCNodeType::PNode
	  && !isTrivialRestriction(subtreeLeaves[node].size())) {
	restrictions.emplace_back(subtreeLeaves[node].begin(), subtreeLeaves[node].end());
      }

      if (node->m_nodeType == PCNodeType::RNode //TODO RNode
	  && !isTrivialRestriction(subtreeLeaves[node].size())) {
	restrictions.emplace_back(subtreeLeaves[node].begin(), subtreeLeaves[node].end());
      }
      if (next != nullptr && (readyChildren[next] += 1) == next->getDegree() - 1
	  && next != fixedLeaf) {
	todo.push(next);
      }
    }
#ifdef OGDF_DEBUG
    if (fixedLeaf != nullptr) {
      OGDF_ASSERT(central == nullptr);
      central = fixedLeaf == m_rootNode ? fixedLeaf->m_child1 : fixedLeaf->getParent();
      OGDF_ASSERT(readyChildren[central] == central->getDegree() - 1);
      OGDF_ASSERT(subtreeLeaves[central].size() == getLeafCount() - 1);
    } else {
      OGDF_ASSERT(central != nullptr);
      OGDF_ASSERT(readyChildren[central] == central->getDegree());
      OGDF_ASSERT(subtreeLeaves[central].size() == getLeafCount());
    }
#endif
  }

  PCNode* PCTree::setRoot(PCNode* newRoot) {
    OGDF_ASSERT(newRoot != nullptr && newRoot->isValidNode(m_forest));
    OGDF_ASSERT(newRoot->isDetached());
    PCNode* oldRoot = m_rootNode;
    m_rootNode = newRoot;
    OGDF_ASSERT(checkValid());
    return oldRoot;
  }

  PCNode* PCTree::changeRoot(PCNode* newRoot) {
    OGDF_ASSERT(newRoot != nullptr && newRoot->isValidNode(m_forest));
    OGDF_HEAVY_ASSERT(checkValid());
    std::stack<PCNode*> path;
    for (PCNode* node = newRoot; node != nullptr; node = node->getParent()) {
      OGDF_ASSERT(node != nullptr);
      OGDF_ASSERT(node->m_forest == m_forest);
      path.push(node);
    }
    while (path.size() > 1) {
      PCNode* old_parent = path.top();
      path.pop();
      PCNode* new_parent = path.top();

      if (!old_parent->isLeaf()) {
	PCNode* sib1 = old_parent->getNextNeighbor(nullptr, new_parent);
	PCNode* sib2 = old_parent->getNextNeighbor(sib1, new_parent);
	new_parent->detach();
	old_parent->m_child1->replaceSibling(nullptr, old_parent->m_child2);
	old_parent->m_child2->replaceSibling(nullptr, old_parent->m_child1);
	old_parent->m_child1 = sib1;
	old_parent->m_child2 = sib2;
	sib1->replaceSibling(sib2, nullptr);
	sib2->replaceSibling(sib1, nullptr);
      } else {
	new_parent->detach();
      }
      new_parent->appendChild(old_parent);
    }
    OGDF_ASSERT(path.size() == 1);
    OGDF_ASSERT(path.top() == newRoot);
    return setRoot(newRoot);
  }

  
  std::pair<std::vector<PCPolarData>,std::vector<std::pair<int,int>>> PCTree::polarCoordinates() const {
    // result (vertices,edges) on the stack
    std::map<int,int> indx2loc;
    // vectors on the heap
    std::vector<PCPolarData> vertices;
    std::vector<std::pair<int,int>> edges;
    int max_depth=0;
    FilteringPCTreeDFS tree=allNodes();
    PCNode* node;
    do {
      node=tree.top();
      PCNode* parent=node->getParent();
      int nodeindx=node->index();
      int parentloc=(parent==nullptr) ? -1 : indx2loc[parent->index()];
      int depth=(parentloc<0) ? 0 :  1+vertices[parentloc].depth();
      int nodeloc=vertices.size();
      if (node->isLeaf()) 
	max_depth=std::max(max_depth,depth);
      indx2loc.insert_or_assign(nodeindx,nodeloc);
      vertices.push_back(PCPolarData(node,depth));
      if (parentloc>=0) {
	vertices[parentloc].childCount(-1); // visited
	vertices[nodeloc].start(vertices[parentloc].start()+vertices[parentloc].width());
	edges.push_back(std::pair(parentloc,nodeloc));
	if (vertices[nodeloc].childrenDone()) { // update width bottom-up
	  vertices[parentloc].width(vertices[nodeloc].width());
	  for (PCNode* grandparent=parent->getParent();grandparent!=nullptr;grandparent=parent->getParent()) {
	    int grandparentloc=indx2loc[grandparent->index()];
	    if (!vertices[parentloc].childrenDone()) break;
	    vertices[grandparentloc].width(vertices[parentloc].width()); // width
	    parent=grandparent;
	    parentloc=grandparentloc;
	  }
	}
      }
      tree.next();
    } while (tree.pendingCount()>0);
    // root depth redefined as -maximum depth of the tree
    vertices[0].maxDepth(-max_depth); 
#ifdef OGDF_DEBUG
    //Check vertices
    for (const auto& vertex : vertices)
      OGDF_ASSERT(vertex.childrenDone());
#endif
    std::pair graph(vertices,edges);
    return graph;
  }

  std::ostream& PCTree::toFig(std::ostream& os) const {
    std::pair graph=polarCoordinates();
    std::cout << "PCTree FIG layout " << std::endl;
    PCPolarData root=graph.first[0];
    double unitradius=-PCPolarData::radius/root.depth(),unitangle=PCPolarData::pi*2./root.width();
    os << PCPolarData::preamble;
    os << "#" << root.index() << " " << root.width()<< "=>" << unitangle <<  std::endl ;
    // {id,type,color,x,y,xtxt,ytxt,justxt,angletxt};
    std::vector<std::vector<int>> coords;
    for (PCPolarData vertex : graph.first) {
      auto figvalues=vertex.toFig(unitradius,unitangle);
      coords.push_back(figvalues);
      // type -1 Leaf 1 Cnode 3 Pnode 5 Rnode
      int fill=20;
      int radius1= (figvalues[1]<0) ? PCPolarData::leafradius
	: (figvalues[1]==5) ? PCPolarData::Rradius
	: PCPolarData::Pradius;
      int radius2=figvalues[1]==5 ? 2*radius1 : radius1;
      os << PCPolarData::nodeformat[0] << figvalues[1]
	 << PCPolarData::nodeformat[1] << figvalues[2]
	 << PCPolarData::nodeformat[2] << fill << PCPolarData::nodeformat[3]
	 << figvalues[3] << " " << figvalues[4] << " "
	 << radius1 << " " << radius2 << " "
	 << figvalues[3]+radius1 << " " << figvalues[4] << " "
	 << figvalues[3]+radius2 << " " << figvalues[4] << std::endl;
      if (figvalues[1]==1) { //Cnode empty outer circle
	radius1=radius2=PCPolarData::Cradius;
	os << PCPolarData::nodeformat[0] << figvalues[1]
	   << PCPolarData::nodeformat[1] << figvalues[2]
	   << PCPolarData::nodeformat[2] << -1 << PCPolarData::nodeformat[3]
	   << figvalues[3] << " " << figvalues[4] << " "
	   << radius1 << " " << radius2 << " "
	   << figvalues[3]+radius1 << " " << figvalues[4] << " "
	   << figvalues[3]+radius2 << " " << figvalues[4] << std::endl;
      }
      double angletxt=figvalues[8]/10000.;
      os << PCPolarData::textformat[0] << figvalues[7]
	 << PCPolarData::textformat[1] << angletxt << PCPolarData::textformat[2]
	 << figvalues[5] << " " << figvalues[6] << " "
	 << figvalues[0] << PCPolarData::textformat[3];
      // std::vector<int> values=coords.back();
      // std::cout << "[" << values[0] << "," << values[1] << "]," << values[2] << "," << values[3] << std::endl;
    }
    // lineformat{"2 1 0 1 " color " 7  50 -1 -1 0.000 0 0 0 0 0 2\n \t" x1 y1 x2 y2 "\n"};
    // color
    // -1 = Default
    // 	0 = Black
    // 	1 = Blue
    // 	2 = Green
    // 	3 = Cyan
    // 	4 = Red
    // 	5 = Magenta
    // 	6 = Yellow
    // 	7 = White
   for (std::pair srctgt : graph.second) {
      int x1=coords[srctgt.first][3],y1=coords[srctgt.first][4];
      int x2=coords[srctgt.second][3],y2=coords[srctgt.second][4];
      os << PCPolarData::lineformat[0] << 0 << PCPolarData::lineformat[1]
	 << x1 << " " << y1 << " "
	 << x2 << " " << y2 << "\n";
    }
    std::cout << "FIG Done " << std::endl;
    return os;
  }

}
