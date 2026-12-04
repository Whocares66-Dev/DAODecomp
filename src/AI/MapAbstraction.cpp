// The original translation unit of the object 0x00A49C70..0x00A4BAA0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Pathfinding/MapAbstraction.h"
#include <deque>

namespace Pathfinding
{
struct Block3
{
    int *first;
    int *last;
    int *end;
    void Tidy()
    {
        if (first != 0)
        {
            ::operator delete(first);
        }
        first = 0;
        last = 0;
        end = 0;
    }
};

struct BlockList
{
    int *first;
    int *last;
    unsigned size() const
    {
        return first == 0 ? 0 : (unsigned)(last - first);
    }
};

} // namespace Pathfinding

void __cdecl _invalid_parameter_noinfo();

using namespace Pathfinding;

namespace Pathfinding
{
struct Binding
{
    unsigned int a;
    int b;
    unsigned char c;
    unsigned char pad[3];
};

struct BindingVec
{
    Binding *first;
    Binding *last;
    Binding *end;

    unsigned int size() const
    {
        return first == 0 ? 0 : (unsigned int)(last - first);
    }
    bool empty() const
    {
        return size() == 0;
    }
    Binding &operator[](unsigned int i)
    {
        if (first == 0 || !(i < size()))
        {
            _invalid_parameter_noinfo();
        }
        return first[i];
    }
    void pop_back()
    {
        if (first != 0 && size() != 0)
        {
            last = last - 1;
        }
    }
};

struct SuperPlace
{
    unsigned int block;
    int entrance;
    unsigned char place;
    unsigned char pad[3];
};

struct SuperPlaceVec
{
    SuperPlace *first;
    SuperPlace *last;
    SuperPlace *end;

    unsigned int size() const
    {
        return first == 0 ? 0 : (unsigned int)(last - first);
    }
    bool empty() const
    {
        return size() == 0;
    }
    SuperPlace &operator[](unsigned int i)
    {
        if (first == 0 || !(i < size()))
        {
            _invalid_parameter_noinfo();
        }
        return first[i];
    }
    void pop_back()
    {
        if (first != 0 && size() != 0)
        {
            last = last - 1;
        }
    }
};

struct ListRef
{
    union {
        unsigned int *ptr;
        unsigned int count;
    };
    int index;
    int pad[2];
};

} // namespace Pathfinding

struct UintVec
{
    unsigned int *first;
    unsigned int *last;
    __forceinline unsigned int &operator[](unsigned int i)
    {
        if (!(i < (first == 0 ? 0u : (unsigned int)(last - first))))
        {
            _invalid_parameter_noinfo();
        }
        return *(first + i);
    }
};

__forceinline unsigned int checkedBytes(unsigned char *first, unsigned char *last)
{
    return first == 0 ? 0 : (unsigned int)(last - first);
}

__forceinline int checkedCount(Pathfinding::Block *first, Pathfinding::Block *last)
{
    return first == 0 ? 0 : int(last - first);
}

__forceinline short addBlock(int block, int delta)
{
    return (short)(block + delta);
}

#include "Pathfinding/AbstractSearch.h"
#include <string.h>
#include "ECBase/ECDynArray.h"
#include "Pathfinding/MapAbstractionBuilder.h"

typedef ECBase::ECHashMap<unsigned, Pathfinding::AStarSearch::Node> AStarNodeMap;

typedef AStarNodeMap::Base::_Mybase AStarHash;

typedef AStarNodeMap::Base AStarNodeTable;

template __declspec(noinline) AStarNodeTable::hash_map(const key_compare &, const allocator_type &);

template <>
__forceinline AStarNodeMap::ECHashMap(const unsigned &key, const Pathfinding::AStarSearch::Node &value)
    : Base(Base::key_compare(), Base::allocator_type()), defaultKey(key), defaultValue(value)
{
}

static __forceinline Pathfinding::AStarSearch::Node CopyAStarNode(const Pathfinding::AStarSearch::Node &value)
{
    Pathfinding::AStarSearch::Node copy;
    memcpy(&copy, &value, sizeof(Pathfinding::Quad));
    copy.heapIndex = value.heapIndex;
    return copy;
}

// the default Node stores 0xFFFE in its word before the map's constructor (0x00A53020); the map's own
// default value (operator[] 0x00A52B20) has a zero word
static __forceinline Pathfinding::AStarSearch::Node DefaultAStarNode()
{
    Pathfinding::AStarSearch::Node node;
    node.heapIndex = 0xfffe;
    return node;
}

#include "Pathfinding/Pathfinder.h"
#include <math.h>
#include <algorithm>
#include "Pathfinding/AreaGridMap.h"
#include "Math/Vector3f.h"
#include "Pathfinding/Grid.h"
#include "Pathfinding/MapAbstractionSearchEnvironment.h"
#include "Pathfinding/MapSuperAbstractionSearchEnvironment.h"
#include "Pathfinding/MapSearchEnvironment.h"

namespace
{
__forceinline Pathfinding::Grid *GridFor(const Pathfinding::AreaGridEntry *entry)
{
    return entry->grid;
}

__forceinline void AssignXYZ(Vector3 &out, const Vector3f &v)
{
    out.x = v.x;
    out.y = v.y;
    out.z = v.z;
}

__forceinline int RangeCount(const ECBase::ECDynArray<Vector3> &points)
{
    int first = (int)points.RawFirst();
    if (first == 0)
    {
        return 0;
    }
    return ((int)points.RawLast() - first) / 12;
}

__forceinline int WaypointCount(const ECBase::ECDynArray<Vector3> &waypoints)
{
    int first = (int)waypoints.RawFirst();
    int count;
    if (first == 0)
    {
        count = 0;
    }
    else
    {
        count = ((int)waypoints.RawLast() - first) / 12;
    }
    return count;
}

__forceinline int RecountWaypoints(const ECBase::ECDynArray<Vector3> &points)
{
    if (points.RawFirst() == 0)
        return 0;
    return ((int)points.RawLast() - (int)points.RawFirst()) / 12;
}

} // namespace

// From src/AI/0x00A49C70_Pathfinding_MapAbstraction_BlockOfCell.cpp
// FUNCTION: 0x00A49C70
int Pathfinding::MapAbstraction::BlockOfCell(int column, int row)
{
    if (column >= 0 && row >= 0 && column < grid->columns && row < grid->rows)
    {
        return column / blockSize + (row / blockSize) * blockColumns;
    }
    return -1;
}

// From src/AI/0x00A49CB0_Pathfinding_MapAbstraction_SuperBlockCells.cpp
// FUNCTION: 0x00A49CB0
int Pathfinding::MapAbstraction::SuperBlockCells()
{
    return blockSize + blockSize;
}

// From src/AI/0x00A49CC0_Pathfinding_MapAbstraction_EntranceCount.cpp
// FUNCTION: 0x00A49CC0
int Pathfinding::MapAbstraction::EntranceCount(int block)
{
    if (block >= 0 && block < blockRows * blockColumns)
    {
        if (!((unsigned)block < blocks.size()))
        {
            _invalid_parameter_noinfo();
        }
        return ((unsigned char *)Storage(blocks).first)[block * 4 + 2];
    }
    return -1;
}

// From src/AI/0x00A49D10_Pathfinding_MapAbstraction_ParentBlock.cpp
// FUNCTION: 0x00A49D10
int MapAbstraction::ParentBlock(int block)
{
    int *first = ((int *)Storage(blocks).first);
    int size;
    if (first == 0)
    {
        size = 0;
    }
    else
    {
        size = (int)(((int *)Storage(blocks).last) - first);
    }
    if (size == blockRows * blockColumns)
    {
        return -1;
    }
    int col = block % blockColumns;
    int row = block / blockColumns;
    return col / 2 + ((blockColumns + 1) / 2) * (row / 2);
}

// From src/AI/0x00A49D70_Pathfinding_MapAbstraction_GetMaskWordCount.cpp
// FUNCTION: 0x00A49D70
unsigned int Pathfinding::MapAbstraction::GetMaskWordCount()
{
    int *first = (int *)Storage(blocks).first;
    int size;
    if (first == 0)
    {
        size = 0;
    }
    else
    {
        size = (int)((int *)Storage(blocks).last - first);
    }
    if (size == blockColumns * blockRows)
    {
        return 0;
    }
    return (unsigned int)(((blockColumns + 1) / 2) * ((blockRows - 1) / 2) + 1 + (blockColumns - 1) / 2);
}

// From src/AI/0x00A49DC0_Pathfinding_MapAbstraction_BlockOffset.cpp
// FUNCTION: 0x00A49DC0
unsigned int Pathfinding::MapAbstraction::BlockOffset(unsigned int index)
{
    int *first = ((int *)Storage(blocks).first);
    int size = (first == 0) ? 0 : (int)(((int *)Storage(blocks).last) - first);
    if (first == 0 || index >= (unsigned int)size)
    {
        _invalid_parameter_noinfo();
    }
    unsigned int result = (unsigned short)((unsigned short *)((int *)Storage(blocks).first))[index * 2];
    if (index >= (unsigned int)wrapIndex)
    {
        result += 0x10000;
    }
    return result;
}

// From src/AI/0x00A49E30_Pathfinding_MapAbstraction_EntranceCell.cpp
// FUNCTION: 0x00A49E30
void Pathfinding::MapAbstraction::EntranceCell(int block, int entrance, int *outColumn, int *outRow)
{
    if (block >= 0 && block < blockRows * blockColumns)
    {
        unsigned int count = ((int *)Storage(blocks).first) == 0
                                 ? 0
                                 : (unsigned int)(((int *)Storage(blocks).last) - ((int *)Storage(blocks).first));
        if (!((unsigned int)block < count))
        {
            _invalid_parameter_noinfo();
        }
        if (entrance < (int)*((unsigned char *)((int *)Storage(blocks).first) + block * 4 + 2))
        {
            int off = (int)BlockOffset((unsigned int)block) + entrance * 2;
            int v = memory[(unsigned int)off];
            *outColumn = (block % blockColumns) * blockSize + v % blockSize;
            *outRow = (block / blockColumns) * blockSize + v / blockSize;
            return;
        }
    }
    *outColumn = -1;
    *outRow = -1;
}

// From src/AI/0x00A49F00_Pathfinding_MapAbstraction_ParentEntrance.cpp
// FUNCTION: 0x00A49F00
int Pathfinding::MapAbstraction::ParentEntrance(int block, int k)
{
    if (block != -1)
    {
        int *first = ((int *)Storage(blocks).first);
        int size;
        if (first == 0)
        {
            size = 0;
        }
        else
        {
            size = (int)(((int *)Storage(blocks).last) - first);
        }
        if (size != blockRows * blockColumns)
        {
            unsigned int idx = BlockOffset(block) - k - 1;
            return memory[idx];
        }
    }
    return -1;
}

// From src/AI/0x00A49F70_Pathfinding_MapAbstraction_SuperEntranceCell.cpp
// FUNCTION: 0x00A49F70
void Pathfinding::MapAbstraction::SuperEntranceCell(int block, int entrance, int *outColumn, int *outRow)
{
    int index = blockRows * blockColumns + block;
    int count = (((int *)Storage(blocks).first) == 0)
                    ? 0
                    : (((int)((int *)Storage(blocks).last) - (int)((int *)Storage(blocks).first)) >> 2);
    if (index >= count)
    {
        *outRow = 0;
        *outColumn = 0;
        return;
    }
    int half = (blockColumns + 1) / 2;
    int twice = entrance * 2;
    unsigned int idx1 = BlockOffset(index) + twice;
    *outColumn = (int)memory[idx1] >> 4;
    unsigned int idx2 = BlockOffset(index) + twice;
    *outRow = memory[idx2] & 0xf;
    int rem = block % half;
    int quot = block / half;
    int c1 = SuperBlockCells();
    int v = (c1 * *outColumn) / 16;
    int c2 = SuperBlockCells();
    *outColumn = v + c2 * rem;
    int c3 = SuperBlockCells();
    int w = (c3 * *outRow) / 16;
    int c4 = SuperBlockCells();
    *outRow = w + c4 * quot;
}

// From src/AI/0x00A4A080_Pathfinding_MapAbstraction_FindChildEntrance.cpp
// FUNCTION: 0x00A4A080
void Pathfinding::MapAbstraction::FindChildEntrance(int superBlock, int superEntrance, int *outBlock, int *outEntrance)
{
    int base = (blockColumns * (superBlock / ((blockColumns + 1) / 2)) + superBlock % ((blockColumns + 1) / 2)) * 2;
    int offsets[4] = {0, blockColumns, 1, blockColumns + 1};
    int count = 4;
    if (blockColumns % 2 == 1 && *outBlock % blockColumns == blockColumns - 1)
    {
        count = 2;
    }
    for (int i = 0; i < count; ++i)
    {
        for (int k = 0; k < EntranceCount(offsets[i] + base); ++k)
        {
            if (ParentEntrance(offsets[i] + base, k) == superEntrance)
            {
                *outBlock = offsets[i] + base;
                *outEntrance = k;
                return;
            }
        }
    }
    *outBlock = -1;
    *outEntrance = -1;
}

// From src/AI/0x00A4A190_Pathfinding_MapAbstraction_EdgesEnd.cpp
// FUNCTION: 0x00A4A190
int MapAbstraction::EdgesEnd(int block, int offset)
{
    int idx = (int)(BlockOffset(block) + 1 + offset * 2);
    unsigned char b = memory[idx];
    return b;
}

// From src/AI/0x00A4A1D0_Pathfinding_MapAbstraction_EdgesBegin.cpp
// FUNCTION: 0x00A4A1D0
int MapAbstraction::EdgesBegin(unsigned int index, unsigned int count)
{
    if (count == 0)
    {
        return 0;
    }
    unsigned int pos = BlockOffset(index) + count * 2 - 1;
    return memory[pos];
}

// From src/AI/0x00A4A260_Pathfinding_MapAbstraction_RestoreEntrancePlaces.cpp
// FUNCTION: 0x00A4A260
void Pathfinding::MapAbstraction::RestoreEntrancePlaces()
{
    while (!savedPlaces.empty())
    {
        unsigned int idx = savedPlaces.size() - 1;
        memory[BlockOffset(savedPlaces[idx].index) + savedPlaces[idx].entrance * 2] = savedPlaces[idx].place;
        savedPlaces.pop_back();
    }
}

// From
// src/AI/0x00A4A3B0_Pathfinding_MapAbstraction_RestoreSuperEntrancePlaces.cpp
// FUNCTION: 0x00A4A3B0
void Pathfinding::MapAbstraction::RestoreSuperEntrancePlaces()
{
    while (!savedSuperPlaces.empty())
    {
        unsigned int idx = savedSuperPlaces.size() - 1;
        memory[BlockOffset(savedSuperPlaces[idx].index) + savedSuperPlaces[idx].entrance * 2] =
            savedSuperPlaces[idx].place;
        savedSuperPlaces.pop_back();
    }
}

// From src/AI/0x00A4A540_Pathfinding_MapAbstraction_MapAbstraction.cpp
// FUNCTION: 0x00A4A540
Pathfinding::MapAbstraction::MapAbstraction(Grid *g, int sectorSize, const std::vector<void *> &sectors,
                                            const std::vector<unsigned char> &mem)
    : blockSize(sectorSize), grid((Grid *)g)
{
    blockColumns = (((Grid *)g)->columns - 1 + sectorSize) / sectorSize;
    blockRows = (((Grid *)g)->rows - 1 + sectorSize) / sectorSize;
    ((std::vector<void *> &)blocks).operator=(sectors);
    memory.operator=(mem);
    wrapIndex = 0x7fffffff;
    for (unsigned i = 1; i < blocks.size(); ++i)
    {
        void **current = &((std::vector<void *> &)blocks)[i];
        if ((unsigned short)(unsigned)*current < (unsigned short)(unsigned)((std::vector<void *> &)blocks)[i - 1])
        {
            wrapIndex = i;
            break;
        }
    }
}

// From src/AI/0x00A4A690_Pathfinding_MapAbstraction_MapAbstraction.cpp
// FUNCTION: 0x00A4A690
Pathfinding::MapAbstraction::MapAbstraction(const Grid *g, int bs, const Block *b, unsigned int n,
                                            const unsigned char *m, unsigned int mn)
    : blockSize(bs), grid(g)
{
    blockColumns = (g->columns + bs - 1) / bs;
    blockRows = (g->rows + bs - 1) / bs;
    blocks.resize(n);
    memcpy(&blocks[0], b, n * sizeof(Block));
    memory.resize(mn);
    memcpy(&memory[0], m, mn);
    wrapIndex = 0x7fffffff;
    for (unsigned int i = 1; i < blocks.size(); ++i)
    {
        if (blocks[i].offset < blocks[i - 1].offset)
        {
            wrapIndex = i;
            break;
        }
    }
}

// From src/AI/0x00A4A840_Pathfinding_MapAbstraction_OverrideEntrancePlace.cpp
// FUNCTION: 0x00A4A840
void Pathfinding::MapAbstraction::OverrideEntrancePlace(int block, int entrance, int column, int row)
{
    Pathfinding::SavedPlace place;
    place.index = block;
    place.entrance = entrance;
    place.place = memory[BlockOffset(block) + entrance * 2];
    memory[BlockOffset(block) + entrance * 2] = (unsigned char)(row % blockSize * blockSize + column % blockSize);
    savedPlaces.push_back(place);
}

// From
// src/AI/0x00A4A8E0_Pathfinding_MapAbstraction_OverrideSuperEntrancePlace.cpp
#define SuperBlockCells() (blockSize + blockSize)

// FUNCTION: 0x00A4A8E0
void Pathfinding::MapAbstraction::OverrideSuperEntrancePlace(int superBlock, int superEntrance, int column, int row)
{
    unsigned int index = blockRows * blockColumns + superBlock;
    Pathfinding::SavedPlace b;
    b.index = index;
    b.entrance = superEntrance;
    int twice = superEntrance * 2;
    b.place = memory[BlockOffset(index) + twice];
    savedSuperPlaces.push_back(b);

    int half = (blockColumns + 1) / 2;
    int q = superBlock / half;
    int r = superBlock % half;
    column -= r * SuperBlockCells();
    row -= q * SuperBlockCells();
    ToSub(column, row, &column, &row);
    memory[BlockOffset(index) + twice] = (unsigned char)((row & 0xf) | (column << 4));
}

#undef SuperBlockCells

// From src/AI/0x00A4A9F0_Pathfinding_MapAbstraction_Load.cpp
// FUNCTION: 0x00A4A9F0
Pathfinding::MapAbstraction *Pathfinding::MapAbstraction::Load(Gff4::StructReader *sr, Grid *param2)
{
    unsigned int count;
    ListRef a;
    Gff4::TemplateView bufA;
    Gff4::TemplateView bufB;
    sr->MakeListReader(&a, sr->GetTemplateView(&bufA)->FindFieldById(0xc18));
    if (a.ptr)
    {
        int off = a.index;
        if (off != -1)
        {
            unsigned int *__restrict base = a.ptr;
            sr->ReadList(&a, sr->GetTemplateView(&bufA)->FindFieldById(0xc17));
            if (a.ptr != 0)
            {
                unsigned int *res = a.ptr;
                const unsigned char *listBytes = (const unsigned char *)base;
                unsigned int *after = (unsigned int *)(listBytes + off + 4);
                unsigned int value = *(const unsigned int *)(listBytes + off);
                a.count = *res;
                unsigned int *next = res + 1;
                {
                    unsigned int dw = 0x10;
                    unsigned int *field = (unsigned int *)sr->GetTemplateView(&bufB)->FindFieldById(0xc16);
                    count = sr->ReadDword(field, &dw);
                }
                return new MapAbstraction(param2, count, (const Block *)next, a.count, (const unsigned char *)after,
                                          value);
            }
        }
    }
    return 0;
}

// FUNCTION: 0x00A4AB30
Pathfinding::AStarSearch::~AStarSearch() throw()
{
}

// From src/AI/0x00A4AB80_Pathfinding_MapAbstraction_Neighbours.cpp
// FUNCTION: 0x00A4AB80
void Pathfinding::MapAbstraction::Neighbours(int block, int k,
                                             std::vector<std::pair<unsigned short, unsigned short> > *volatile out)
{
    std::vector<unsigned int> *result = (std::vector<unsigned int> *)out;
    ((std::vector<Word> *)result)->resize(0, Word());
    if (block < 0 || block >= blockRows * blockColumns)
    {
        return;
    }
    if (k >= (int)*((unsigned char *)&blocks[block] + 2))
    {
        return;
    }
    unsigned int end = EdgesEnd(block, k);
    unsigned int i = EdgesBegin(block, k);
    for (; i < end; ++i)
    {
        unsigned int off = BlockOffset(block) + i + (unsigned int)*((unsigned char *)&blocks[block] + 2) * 2;
        unsigned char b = memory[off];
        signed char c = (signed char)(b & 0x1f);
        struct Pair
        {
            short lo;
            short hi;
        };
        Pair &v = *(Pair *)&out;
        v.hi = c;
        switch (b >> 5)
        {
        case 0:
            v.lo = (short)(block - blockColumns);
            result->push_back(*(unsigned int *)&out);
            break;
        case 1:
            v.lo = (short)(block + 1);
            result->push_back(*(unsigned int *)&out);
            break;
        case 2:
            v.lo = (short)(block + blockColumns);
            result->push_back(*(unsigned int *)&out);
            break;
        case 3:
            v.lo = (short)(block - 1);
            result->push_back(*(unsigned int *)&out);
            break;
        case 7:
            v.lo = (short)(block - blockColumns - 1);
            result->push_back(*(unsigned int *)&out);
            break;
        case 4:
            v.lo = (short)(block - blockColumns + 1);
            result->push_back(*(unsigned int *)&out);
            break;
        case 5:
            v.lo = (short)(block + blockColumns + 1);
            result->push_back(*(unsigned int *)&out);
            break;
        case 6:
            v.lo = (short)(block + blockColumns - 1);
            result->push_back(*(unsigned int *)&out);
            break;
        default:
            continue;
        }
    }
}

// From src/AI/0x00A4AD70_Pathfinding_MapAbstraction_SuperNeighbours.cpp
// FUNCTION: 0x00A4AD70
void Pathfinding::MapAbstraction::SuperNeighbours(int block, int entrance, std::vector<SuperPair> *out)
{
    int index = blockColumns * blockRows + block;
    out->resize(0, SuperPair());
    if (index >= blockColumns * blockRows)
    {
        Block *first = Storage(blocks).first;
        int count;
        if (first == 0)
        {
            count = 0;
        }
        else
        {
            count = (int)(Storage(blocks).last - first);
        }
        if ((int)index < count)
        {
            if (!((unsigned int)index < (unsigned int)checkedCount(first, Storage(blocks).last)))
            {
                _invalid_parameter_noinfo();
            }
            if (entrance < (int)Storage(blocks).first[index].entranceCount)
            {
                int end = EdgesEnd(index, entrance);
                unsigned int begin = (unsigned int)EdgesBegin(index, entrance);
                int superColumns = (blockColumns + 1) / 2;
                for (; begin < (unsigned int)end; ++begin)
                {
                    if (!((unsigned int)index <
                          (unsigned int)checkedCount(Storage(blocks).first, Storage(blocks).last)))
                    {
                        _invalid_parameter_noinfo();
                    }
                    Block *blockData = Storage(blocks).first + index;
                    unsigned int off = BlockOffset(index) + begin + (unsigned int)blockData->entranceCount * 2;
                    if (!(off < checkedBytes(Storage(memory).first, Storage(memory).last)))
                    {
                        _invalid_parameter_noinfo();
                    }
                    unsigned char edge = Storage(memory).first[off];
                    SuperPair entry;
                    short neighbourEntrance = (short)(char)(edge & 0x1f);

                    entry.lo = neighbourEntrance;
                    switch (edge >> 5)
                    {
                    case 0:
                        entry.hi = (short)(block - superColumns);
                        out->push_back(entry);
                        break;
                    case 1:
                        entry.hi = (short)(block + 1);
                        out->push_back(entry);
                        break;
                    case 2:
                        entry.hi = (short)(block + superColumns);
                        out->push_back(entry);
                        break;
                    case 3:
                        entry.hi = addBlock(block, -1);
                        out->push_back(entry);
                        break;
                    case 7:
                        entry.hi = (short)(block - (superColumns + 1));
                        out->push_back(entry);
                        break;
                    case 4:
                        entry.hi = addBlock(block, 1 - superColumns);
                        out->push_back(entry);
                        break;
                    case 5:
                        entry.hi = (short)(block + superColumns + 1);
                        out->push_back(entry);
                        break;
                    case 6:
                        entry.hi = (short)(block + superColumns - 1);
                        out->push_back(entry);
                        break;
                    default:
                        break;
                    }
                }
            }
        }
    }
}

// FUNCTION: 0x00A4B190
int Pathfinding::MapAbstraction::FloodFindRegion(int column, int row, int block)
{
    if (!const_cast<Grid *>(grid)->IsWalkableCell(row, column))
    {
        return -1;
    }

    floodVisited.clear();
    floodVisited.resize(blockSize * blockSize);

    int col0 = (column / blockSize) * blockSize;
    int row0 = (row / blockSize) * blockSize;
    unsigned int start = (row % blockSize) * blockSize + (column % blockSize);

    std::deque<unsigned int> queue;
    queue.push_back(start);
    floodVisited[start] = true;

    int left;
    while (!queue.empty())
    {
        unsigned int cur = queue.front();
        queue.pop_front();

        for (int i = 0; i < EntranceCount(block); ++i)
        {
            if (cur == (unsigned int)memory[BlockOffset(block) + i * 2])
            {
                unsigned int end = (unsigned int)EdgesEnd(block, i);
                unsigned int begin = (unsigned int)EdgesBegin(block, i);
                if (end - begin > 1)
                {
                    return i;
                }
                if (end - begin == 1)
                {
                    std::vector<std::pair<unsigned short, unsigned short> > neighbours;
                    Neighbours(block, i, &neighbours);
                    unsigned int nend = (unsigned int)EdgesEnd(neighbours[0].first, neighbours[0].second);
                    unsigned int nbegin = (unsigned int)EdgesBegin(neighbours[0].first, neighbours[0].second);
                    if (nend - nbegin > 1)
                    {
                        return i;
                    }
                }
            }
        }

        if ((int)cur + blockSize < blockSize * blockSize && !floodVisited[(int)cur + blockSize] &&
            (unsigned char)const_cast<Grid *>(grid)->CanStepCoarse(
                row0 + (int)cur / blockSize, col0 + (int)cur % blockSize, row0 + (int)cur / blockSize + 1,
                col0 + (int)cur % blockSize) != 0)
        {
            queue.push_back((int)cur + blockSize);
            floodVisited[(int)cur + blockSize] = true;
        }

        if ((int)cur - blockSize >= 0 && !floodVisited[(int)cur - blockSize] &&
            (unsigned char)const_cast<Grid *>(grid)->CanStepCoarse(
                row0 + (int)cur / blockSize, col0 + (int)cur % blockSize, row0 + (int)cur / blockSize - 1,
                col0 + (int)cur % blockSize) != 0)
        {
            queue.push_back((int)cur - blockSize);
            floodVisited[(int)cur - blockSize] = true;
        }

        if ((int)cur % blockSize > 0 && !floodVisited[(int)cur - 1] &&
            (unsigned char)const_cast<Grid *>(grid)->CanStepCoarse(
                row0 + (int)cur / blockSize, col0 + (int)cur % blockSize, row0 + (int)cur / blockSize,
                col0 + (int)cur % blockSize - 1) != 0)
        {
            queue.push_back(left = (int)cur - 1);
            floodVisited[(int)cur - 1] = true;
        }

        if ((int)cur % blockSize < blockSize - 1 && !floodVisited[(int)cur + 1] &&
            (unsigned char)const_cast<Grid *>(grid)->CanStepCoarse(
                row0 + (int)cur / blockSize, col0 + (int)cur % blockSize, row0 + (int)cur / blockSize,
                col0 + (int)cur % blockSize + 1) != 0)
        {
            queue.push_back((int)cur + 1);
            floodVisited[(int)cur + 1] = true;
        }
    }

    return -1;
}

// From src/AI/0x00A4BA20_Pathfinding_MapAbstraction_RegionOfCell.cpp
// FUNCTION: 0x00A4BA20
int MapAbstraction::RegionOfCell(int column, int row)
{
    int block = BlockOfCell(column, row);
    int count = EntranceCount(block);
    if (count >= -1)
    {
        if (count > 0)
        {
            if (count == 1)
            {
                return 0;
            }
        }
        else
        {
            return -1;
        }
    }
    return FloodFindRegion(column, row, block);
}

// FUNCTION: 0x00A4BA70
int Pathfinding::Pathfinder::ShouldCollapseTail(Path *s, Path **)
{
    int d = s->cornersCutThroughIndex - s->smoothingStartIndex;
    if (d > 5 || s->cornersCutThroughIndex == s->smoothedThroughIndex)
    {
        return true;
    }
    return false;
}
