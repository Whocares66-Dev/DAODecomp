#include <vector>
#include <utility>
#include "Pathfinding/SearchEnvironment.h"
namespace Pathfinding {
class MapAbstraction {
public:
    int unk0;
    int width;
    int height;
    int unkC;
    int unk10;
    unsigned int* unk14;
    unsigned int* unk18;
    __forceinline bool IsRoot() { return (unk14 == 0 ? 0 : unk18 - unk14) == height * width; }
    void Neighbours(int block, int entrance, std::vector<std::pair<unsigned short, unsigned short> >* out);
    int ParentEntrance(int block, int k);
    int ParentBlock(int block);
};
class MapAbstractionSearchEnvironment : public SearchEnvironment {
public:
    virtual void GetSuccessors(unsigned int node, std::vector<unsigned int>* out);
    std::vector<unsigned int> routeMask;
};
}
// FUNCTION: 0x00A45F20
void Pathfinding::MapAbstractionSearchEnvironment::GetSuccessors(unsigned int node, std::vector<unsigned int>* out)
{
    std::vector<std::pair<unsigned short, unsigned short> > cand;
    MapAbstraction* abstraction = static_cast<MapAbstraction*>(field_0x8);
    abstraction->Neighbours(node >> 16, node & 0xffff, &cand);
    for (unsigned int i = 0; i < cand.size(); ++i) {
        if (!routeMask.empty() && !static_cast<MapAbstraction*>(field_0x8)->IsRoot()) {
            int pe = static_cast<MapAbstraction*>(field_0x8)->ParentEntrance(cand[i].first, cand[i].second);
            int pb = static_cast<MapAbstraction*>(field_0x8)->ParentBlock(cand[i].first);
            if (routeMask[pb] & (1u << pe)) {
                node = (cand[i].first << 16) | cand[i].second;
                out->push_back(node);
            }
        } else {
            node = (cand[i].first << 16) | cand[i].second;
            out->push_back(node);
        }
    }
}
