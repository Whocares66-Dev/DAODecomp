#include <list>
namespace GraphicsStructures { namespace Morph {
class NodeInfo {
public:
    NodeInfo();
    bool operator==(const NodeInfo&) const;
    bool operator<(const NodeInfo&) const;
    bool operator>(const NodeInfo&) const;
    NodeInfo(const NodeInfo&);
    char pad[0x40];
};
} }

// FUNCTION: 0x00569C30 std::list<GraphicsStructures::Morph::NodeInfo>::_Buynode
template class std::list<GraphicsStructures::Morph::NodeInfo>;
