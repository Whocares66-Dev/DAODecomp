#include "Pathfinding/MapAbstraction.h"  // verified class header (tools/adopt.py)
namespace ECMemory {
void operator_delete(void*) throw();
}



namespace Pathfinding {
struct Entry;
struct EdgeRef {
    unsigned short block;
    unsigned short entrance;
};
typedef std::vector<Entry> EntryVec;

class MapAbstractionBuilder {
public:
    int pad0[12];
    int blocksX;
    int ParentBlock(int);
    int ParentEntrance(void*, void*, unsigned, int);
    void SetParentEntrance(const EntryVec&, void*, unsigned, int, int, int);
    void EncodeSuperLevel(void*, std::vector<int>*, EntryVec*, std::vector<unsigned char>*);
    void BuildSuperLevel(MapAbstraction*, EntryVec*, std::vector<unsigned char>*, std::vector<EdgeRef>*);
};
}

namespace std {
template<> __declspec(noinline) unsigned vector<Pathfinding::EdgeRef>::size() {
    return first == 0 ? 0 : (unsigned)(last - first);
}
template<> vector<int>::~vector() {
    if (first) ECMemory::operator_delete(first);
    first = 0; last = 0; end = 0;
}
template<> vector<Pathfinding::EdgeRef>::~vector() {
    if (first) ECMemory::operator_delete(first);
    first = 0; last = 0; end = 0;
}
}

using namespace Pathfinding;

__declspec(noinline) int MapAbstractionBuilder::ParentBlock(int block) {
    int col = block % blocksX;
    int row = block / blocksX;
    return col / 2 + ((blocksX + 1) / 2) * (row / 2);
}

// FUNCTION: 0x00A50FC0
void MapAbstractionBuilder::BuildSuperLevel(MapAbstraction* abstraction, EntryVec* table,
                                            std::vector<unsigned char>* bytes,
                                            std::vector<EdgeRef>* entrances)
{
    std::vector<int> counts;
    std::vector<EdgeRef> pending;
    std::vector<EdgeRef> component;
    for (unsigned i = 0; i < entrances->size(); ++i) {
        EdgeRef seed;
        seed.block = (*entrances)[i].block;
        seed.entrance = (*entrances)[i].entrance;
        pending.push_back(seed);

        while (!pending.empty()) {
            int parent = ParentEntrance(table, bytes, pending.back().block, pending.back().entrance);
            unsigned block = ParentBlock(pending.back().block);
            if (parent != 255) {
                pending.pop_back();
                continue;
            }

            if ((int)block >= (counts.first == 0 ? 0 : counts.last - counts.first))
                counts.resize(block + 1, 0);
            ++counts[block];
            component.push_back(pending.back());
            pending.pop_back();

            while (!component.empty()) {
                std::vector<EdgeRef> neighbours;
                SetParentEntrance(*table, bytes, component.back().block, component.back().entrance,
                                  block, counts[block] - 1);
                abstraction->Neighbours(component.back().block, component.back().entrance, (std::vector<unsigned int>*)&neighbours);
                component.pop_back();
                for (unsigned j = 0; j < neighbours.size(); ++j) {
                    if (ParentEntrance(table, bytes, neighbours[j].block, neighbours[j].entrance) != 255)
                        continue;
                    if ((unsigned)ParentBlock(neighbours[j].block) == block)
                        component.push_back(neighbours[j]);
                    else
                        pending.push_back(neighbours[j]);
                }
            }
        }
    }
    EncodeSuperLevel(abstraction, &counts, table, bytes);
}

