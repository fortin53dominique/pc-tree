#include <pctree/PCEnum.h>
#include <pctree/PCTreeForest.h>
#include <pctree/util/IntrusiveList.h>

#include <array>
#include <list>
#include <vector>

#ifdef OGDF_DEBUG
#	include <set>
#endif

namespace pc_tree {
  class OGDF_EXPORT PolarData {
	friend OGDF_EXPORT std::ostream&(operator<<)(std::ostream&, const pc_tree::PCTree*);
	friend OGDF_EXPORT std::ostream&(operator<<)(std::ostream&, const pc_tree::PCNode*);

	friend class PCTree;
	friend class PCNode;
private:
	NodeLabel m_label;
	PCNodeType m_nodeType;
	int m_children;
	int m_visit;
	int m_depth;
	int m_width;
	int m_offset;
public:
	PolarData(PCNode* node) {
	  m_label(node->getLabel());
	  m_nodeType(node->m_nodeType);
	  m_depth=0;
	  m_width=0;
	  m_children=node->m_childCount;
	}
	int& getWidth() {
	  return &m_width;
	}
	int& numVisit() {
	  return &m_visit;
	}
	int& getOffset() {
	  return &m_offset;
	}
	
  };
  
}
