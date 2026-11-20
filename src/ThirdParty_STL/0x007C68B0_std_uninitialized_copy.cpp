#include <vector>
namespace Animation { namespace AnimationTreeBuilder {
struct MapTrail {
    MapTrail();
    MapTrail(const MapTrail&);
    ~MapTrail();
    int pad[0x13];
};
} }
// FUNCTION: 0x007C68B0 std::vector<Animation::AnimationTreeBuilder::MapTrail>::_Ucopy
template class std::vector<Animation::AnimationTreeBuilder::MapTrail>;
