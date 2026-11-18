#include <pctree/PCPolarData.h>
#include <cmath>
#include <iostream>

namespace pc_tree {

  std::ostream& operator<<(std::ostream& os, const PCPolarData& polarcoord) {
    return os << &polarcoord;
  }
  std::ostream& operator<<(std::ostream& os, const PCPolarData* polarcoord) {
    if (polarcoord == nullptr) {
      return os << "null-Polarcoord";
    }
    os << "[" << polarcoord->index() << "," << polarcoord->getNodeType() << "," << polarcoord->getLabel() << "],"
       << polarcoord->childCount() << ","  
       << polarcoord->depth() << ",[" << polarcoord->start() << "," << (polarcoord->start()+polarcoord->width()) << ")";
    return os;
  }

  const double PCPolarData::pi{std::acos(-1.0)};
  
  std::vector<int> PCPolarData::toFig(double unitradius, double unitangle) const {
    bool isroot=depth()<0;
    int type = -1;
    switch (getNodeType()) {
        case PCNodeType::PNode: type = 3; break;
        case PCNodeType::CNode: type = 1; break;
        case PCNodeType::RNode: type = 5; break;
        default:                type = -1; break; // Leaf
    }
    // (depth,start,width) coordinates to polar coordinates 
    // X-axis horizontal left to right
    // Y-axis vertical up
    double rho=unitradius*depth();
    double theta=unitangle*(start()+ (type<0 ? 0 : width()/2.)); //Leaf:inner
    bool halfright=theta <= PCPolarData::pi/2 || theta >= PCPolarData::pi*3/2;
    bool halftop=theta <= PCPolarData::pi;
    bool clockwise=halfright ^ halftop;
    double rhotxt=rho+PCPolarData::textradius;    
    double thetatxt=isroot ? 0 : halfright ? theta : theta <= PCPolarData::pi ?  theta+PCPolarData::pi : theta-PCPolarData::pi;

    int id=static_cast<int>(index());
    // Fig origin at top left corner
    // X-axis horizontal from left to right
    // Y-axis vertical down
    auto project = [this](double r, double t) -> std::pair<int, int> {
        return {
            center.first + static_cast<int>(std::round(r * std::cos(t))),
            center.second - static_cast<int>(std::round(r * std::sin(t)))
        };
    };

    auto [x, y] = isroot ? center : project(rho, theta);
    auto [xtxt, ytxt] = isroot ? center : project(rho + textradius, theta);
    int justxt=halfright ? 0 : 2;  //Left : Right
    int angletxt=static_cast<int>(std::round(thetatxt*10000));
    int color = -1;
    switch (getLabel()) {
        case NodeLabel::Empty:   color = 1; break; // Blue
        case NodeLabel::Full:    color = 4; break; // Red
        case NodeLabel::Partial: color = 5; break; // Magenta
        default:                 color = -1; break;
    }
    std::vector<int>figvalues{id,type,color,x,y,xtxt,ytxt,justxt,angletxt};
    return figvalues;
  }
}
 
