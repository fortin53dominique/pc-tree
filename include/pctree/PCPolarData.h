#pragma once

#include <pctree/PCEnum.h>
#include <pctree/PCNode.h>
#include <sstream>

namespace pc_tree {
  class OGDF_EXPORT PCPolarData {

    friend OGDF_EXPORT std::ostream&(operator<<)(std::ostream&,const PCPolarData&);
    friend OGDF_EXPORT std::ostream&(operator<<)(std::ostream&,const PCPolarData*);


  private:
  
  size_t m_id {0};
  PCNodeType m_nodeType {};
  NodeLabel m_label {}; 
  int m_childCount {0};
  int m_depth {0};  // redefined for root as -maximum depth of the tree
  // angular slices [start,start+width)
  int m_start {0};     
  int m_width {0};

  public:
  // Default Constructor
  explicit PCPolarData() : PCPolarData(nullptr) {};
    
  // main Constructor
  explicit PCPolarData(PCNode* node, int depth = 0) : m_depth(depth) {
    if (node == nullptr) return;
    m_id=node->index(); 
    m_nodeType = node->getNodeType();
    m_label = node->getLabel();
    m_childCount = node->getChildCount();
    m_width = node->isLeaf() ? 1 : 0;
  };

  // virtual destructor (unless inheritance)
  ~PCPolarData() = default;
    
  // Getters 
  size_t index() const { return m_id; };
  PCNodeType getNodeType() const { return m_nodeType; };
  NodeLabel getLabel() const { return m_label; };
  int childCount() const { return m_childCount; };
  int depth() const { return m_depth; };
  int start() const { return m_start; }; 
  int width() const { return m_width; };   

  bool isLeaf() const { return m_width-m_start==1; };
    
  bool childrenDone() const { return m_childCount==0; };
    
  // Setters 
  int maxDepth(int offset) { return m_depth=offset; };
  int& childCount(int offset) { return m_childCount+=offset; };
  int& start(int offset) { return m_start+=offset; };
  int& width(int offset) { return m_width+=offset; };

  //! @name Polar coordinates
  //! Fonctions for displaying PCTree in polar coordinates
  //! @{
  static const double pi; //{std::acos(-1.0)};
  
  // Fig origin at top left corner
  // X-axis horizontal from left to right
  // Y-axis vertical down
  static inline std::string preamble{"#FIG 3.2  Produced by xfig version 3.2.9 \n#encoding: UTF-8\nPortrait\nCenter\nMetric\nA4\n100.00\nSingle\n-2\n1200 2\n"};
  // 1 ellipse/circle 0 1 -1 color depth -1 area_fill 0.000 1 0.000 center_x center_y radius_x radius_y start_x start_y end_x end_y 
  // 1 3 0 1 -1 5 40 -1 -1 0.000 1 0.0000 5445 7020 220 220 5445 7020 5665 7020
  // 1 3 0 1 -1 4 40 -1 20 0.000 1 0.0000 3968 6660 120 120 3968 6660 4088 6660
  // 1 3 0 1 -1 1 40 -1 20 0.000 1 0.0000 4680 5940 90 90 4680 5940 4770 5940
  // 1 1 0 1 -1 2 50 -1 20 0.000 1 0.0000 4050 7920 270 135 4050 7920 4320 7920
  static inline std::vector<std::string> nodeformat{"1 ", " 0 1 -1 "," 40 -1 "," 0.000 1 0.000 "};
  // 2 1 0 1 color -1 color depth -1 area_fill 0.000 1 0.000 
  // 2 1 0 1 4 7 50 -1 -1 0.000 0 0 0 0 0 2
  static inline std::vector<std::string> lineformat{"2 1 0 1 "," 7  50 -1 -1 0.000 0 0 0 0 0 2\n\t"};
  //4 2 -1 40 -1 0 12 5.7587 4 143 1000 7200 7425 1234567890\001
  //4 Left/Right -1 40 -1 0 12 angle_radian 4 143 100*length(text) origin_x origin_y text\001
  //  left justified angle_radian=angle counterclockwise
  // right justified angle_radian=angle counterclockwise in (Pi/2,Pi) ? +Pi : in (Pi,3*Pi/2) ? -Pi :0
  // special flag 4: Times-Roman 2: TeX font                               " 2 143 500 "
  static inline std::vector<std::string> textformat{"4 "," -1 40 -1 0 12 "," 4 143 500 ","\\001\n"};
  static inline std::pair center={4725,5200};
  static inline int radius{4580};
  static inline int textradius{200};
  static inline int leafradius{50};
  static inline int Pradius{120};
  static inline int Cradius{170};
  static inline int Rradius{135};

  // {id,type,color,x,y,xtxt,ytxt,justxt,angletxt}
   std::vector<int> toFig(double unitradius, double unitangle) const;
  //! @}
  
};
}
