void __cdecl operator delete(void *) throw();
#include "Pathfinding/MapAbstraction.h" // verified class header (tools/adopt.py)
namespace ECMemory
{
}

namespace Pathfinding
{
struct Entry;
struct EdgeRef
{
    unsigned short block;
    unsigned short entrance;
};
typedef std::vector<Entry> EntryVec;

class MapAbstractionBuilder
{
  public:
    int pad0[12];
    int blocksX;
    int ParentBlock(int);
    int ParentEntrance(void *, void *, unsigned, int);
    void SetParentEntrance(const EntryVec &, void *, unsigned, int, int, int);
    void EncodeSuperLevel(void *, std::vector<int> *, EntryVec *, std::vector<unsigned char> *);
    void BuildSuperLevel(MapAbstraction *, EntryVec *, std::vector<unsigned char> *, std::vector<EdgeRef> *);
};
} // namespace Pathfinding

namespace std
{
template <> void vector<Pathfinding::EdgeRef>::push_back(const Pathfinding::EdgeRef &);
template <> void vector<int>::resize(unsigned int, int);
} // namespace std
template __declspec(noinline) unsigned int std::vector<Pathfinding::EdgeRef>::size() const;
namespace Pathfinding
{
template <class T> __forceinline unsigned int ArraySize(const std::vector<T> &v)
{
    return Storage(v).first == 0 ? 0 : (unsigned int)(Storage(v).last - Storage(v).first);
}
template <class T> __forceinline T &ArrayAt(std::vector<T> &v, unsigned int i)
{
    if (!(i < ArraySize(v)))
        _invalid_parameter_noinfo();
    return Storage(v).first[i];
}
template <class T> __forceinline void ArrayPop(std::vector<T> &v)
{
    if (ArraySize(v) != 0)
        --Storage(v).last;
}
} // namespace Pathfinding
using namespace Pathfinding;

__declspec(noinline) int MapAbstractionBuilder::ParentBlock(int block)
{
    int col = block % blocksX;
    int row = block / blocksX;
    return col / 2 + ((blocksX + 1) / 2) * (row / 2);
}

// FUNCTION: 0x00A50FC0
void MapAbstractionBuilder::BuildSuperLevel(MapAbstraction *abstraction, EntryVec *table,
                                            std::vector<unsigned char> *bytes, std::vector<EdgeRef> *entrances)
{
    std::vector<int> counts;
    std::vector<EdgeRef> pending;
    std::vector<EdgeRef> component;
    for (unsigned i = 0; i < entrances->size(); ++i)
    {
        EdgeRef seed;
        seed.block = ArrayAt(*entrances, i).block;
        seed.entrance = ArrayAt(*entrances, i).entrance;
        pending.push_back(seed);

        while (!(ArraySize(pending) == 0))
        {
            int parent = ParentEntrance(table, bytes, pending.back().block, pending.back().entrance);
            unsigned block = ParentBlock(pending.back().block);
            if (parent != 255)
            {
                ArrayPop(pending);
                continue;
            }

            if ((int)block >= (Storage(counts).first == 0 ? 0 : Storage(counts).last - Storage(counts).first))
                counts.resize(block + 1, 0);
            ++counts[block];
            component.push_back(pending.back());
            ArrayPop(pending);

            while (!(ArraySize(component) == 0))
            {
                std::vector<EdgeRef> neighbours;
                SetParentEntrance(*table, bytes, component.back().block, component.back().entrance, block,
                                  counts[block] - 1);
                abstraction->Neighbours(component.back().block, component.back().entrance,
                                        (std::vector<unsigned int> *)&neighbours);
                ArrayPop(component);
                for (unsigned j = 0; j < neighbours.size(); ++j)
                {
                    if (ParentEntrance(table, bytes, ArrayAt(neighbours, j).block, ArrayAt(neighbours, j).entrance) !=
                        255)
                        continue;
                    if ((unsigned)ParentBlock(ArrayAt(neighbours, j).block) == block)
                        component.push_back(ArrayAt(neighbours, j));
                    else
                        pending.push_back(ArrayAt(neighbours, j));
                }
            }
        }
    }
    EncodeSuperLevel(abstraction, &counts, table, bytes);
}
