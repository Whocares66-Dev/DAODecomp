#include <vector>
struct SuperPair { unsigned short hi; unsigned short lo; };

namespace Pathfinding {
class MapAbstraction {
public:
    void SuperNeighbours(int block, int entrance, std::vector<SuperPair>* out);
};

class SearchEnvironment {
public:
    SearchEnvironment() : field_0x4(false) {}
    virtual ~SearchEnvironment();
    virtual void GetSuccessors(unsigned int node, void* outNodes) = 0;
    virtual void Cost() = 0;
    virtual bool IsDoorCell(unsigned int node) = 0;
    bool field_0x4;
    void* field_0x8;
    void* field_0xC;
};

class MapSuperAbstractionSearchEnvironment : public SearchEnvironment {
public:
    MapSuperAbstractionSearchEnvironment(void* abstraction, void* grid);
    virtual void GetSuccessors(unsigned int node, void* outNodes);
    virtual void Cost();
    virtual bool IsDoorCell(unsigned int node);
};
}

// FUNCTION: 0x00A45D10
void Pathfinding::MapSuperAbstractionSearchEnvironment::GetSuccessors(unsigned int node, void* outNodes)
{
    std::vector<SuperPair> nbrs;
    ((MapAbstraction*)field_0x8)->SuperNeighbours(node >> 16, node & 0xffff, &nbrs);
    std::vector<unsigned int>* out = (std::vector<unsigned int>*)outNodes;
    for (unsigned int i = 0; i < nbrs.size(); i++) {
        const SuperPair& v = nbrs[i];
        unsigned int l = nbrs[i].lo;
        node = ((unsigned int)v.hi << 16) | l;
        out->push_back(node);
    }
}
