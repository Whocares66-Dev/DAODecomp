// The original translation unit of the SearchEnvironment GetSuccessors/SetRouteMask functions (0x00A45CD0..0x00A46590).

#include "PCH/AIPCH.h"
#define PATHFINDING_MAP_ABSTRACTION_SEARCH_ENVIRONMENT_IMPLEMENTATION
#include "Pathfinding/MapAbstraction.h"
#include "Pathfinding/MapAbstractionSearchEnvironment.h"
#include "Pathfinding/MapSuperAbstractionSearchEnvironment.h"
#include "Pathfinding/MapSearchEnvironment.h"
#include "Pathfinding/World.h"
#include <deque>
#include <vector>

void __cdecl _invalid_parameter_noinfo();

using namespace Pathfinding;

namespace Pathfinding
{
struct RouteVectorAccess : std::vector<unsigned int>
{
    bool Empty() const
    {
        return (_Myfirst == 0 ? 0 : _Mylast - _Myfirst) == 0;
    }
    unsigned int &At(unsigned int i)
    {
        if (!(i < (unsigned int)(_Myfirst == 0 ? 0 : _Mylast - _Myfirst)))
            _invalid_parameter_noinfo();
        return _Myfirst[i];
    }
    void Push(const unsigned int &val)
    {
        if ((unsigned int)(_Myfirst == 0 ? 0 : _Mylast - _Myfirst) < capacity())
            _Mylast = _Ufill(_Mylast, 1, val);
        else
            insert(end(), val);
    }
};

} // namespace Pathfinding

// FUNCTION: 0x00A45CD0
int Pathfinding::MapAbstraction::HasSecondLevel()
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
    return (size != blockRows * blockColumns) ? 1 : 0;
}

// FUNCTION: 0x00A45D10
void Pathfinding::MapSuperAbstractionSearchEnvironment::GetSuccessors(unsigned int node, void *outNodes)
{
    std::vector<SuperPair> nbrs;
    ((MapAbstraction *)field_0x8)->SuperNeighbours(node >> 16, node & 0xffff, &nbrs);
    std::vector<unsigned int> *out = (std::vector<unsigned int> *)outNodes;
    for (unsigned int i = 0; i < nbrs.size(); i++)
    {
        const SuperPair &v = nbrs[i];
        unsigned int l = nbrs[i].lo;
        node = ((unsigned int)v.hi << 16) | l;
        out->push_back(node);
    }
}

// FUNCTION: 0x00A45E40
Pathfinding::MapAbstractionSearchEnvironment::MapAbstractionSearchEnvironment(void *abstraction, void *grid)
    : abstraction(static_cast<MapAbstraction *>(abstraction)), grid(static_cast<Grid *>(grid))
{
}

// The original destructor omits the derived vptr store.
// Apply novtable after compiling the constructor, which initializes that vptr.

namespace Pathfinding
{
class __declspec(novtable) MapAbstractionSearchEnvironment;

}

// FUNCTION: 0x00A45EA0
Pathfinding::MapAbstractionSearchEnvironment::~MapAbstractionSearchEnvironment()
{
}

// FUNCTION: 0x00A45F20
void Pathfinding::MapAbstractionSearchEnvironment::GetSuccessors(unsigned int node, void *outNodes)
{
    std::vector<unsigned int> *out = static_cast<std::vector<unsigned int> *>(outNodes);
    std::vector<std::pair<unsigned short, unsigned short> > cand;
    MapAbstraction *abstraction = this->abstraction;
    abstraction->Neighbours(node >> 16, node & 0xffff, &cand);
    for (unsigned int i = 0; i < cand.size(); ++i)
    {
        if (!((RouteVectorAccess &)routeMask).Empty() && !this->abstraction->IsRoot())
        {
            int pe = this->abstraction->ParentEntrance(cand[i].first, cand[i].second);
            int pb = this->abstraction->ParentBlock(cand[i].first);
            if (((RouteVectorAccess &)routeMask).At(pb) & (1u << pe))
            {
                node = (cand[i].first << 16) | cand[i].second;
                out->push_back(node);
            }
        }
        else
        {
            node = (cand[i].first << 16) | cand[i].second;
            out->push_back(node);
        }
    }
}

// FUNCTION: 0x00A461A0
void Pathfinding::MapSearchEnvironment::GetSuccessors(unsigned node, void *outNodes)
{

    std::vector<unsigned> *out = (std::vector<unsigned> *)outNodes;
    int col = node >> 16;
    int row = node & 65535;
    int toRow, toCol;
    bool east = false, west = false, south = false, eastDoor = false, westDoor = false, southDoor = false,
         northDoor = false;
    toRow = row;
    toCol = col + 1;
    if (((Grid *)field_0xC)->CanStep(row, col, toRow, toCol) &&
        (!field_0x4 || !((Grid *)field_0xC)->CellRingCounter(toRow, toCol)))
    {
        east = true;
        node = ((col + 1) << 16) | row;
        out->push_back(node);
        if (((Grid *)field_0xC)->CellKind(toRow, toCol) == 7)
            eastDoor = true;
    }
    toRow = row;
    toCol = col - 1;
    if (((Grid *)field_0xC)->CanStep(row, col, toRow, toCol) &&
        (!field_0x4 || !((Grid *)field_0xC)->CellRingCounter(toRow, toCol)))
    {
        west = true;
        node = ((col - 1) << 16) | row;
        out->push_back(node);
        if (((Grid *)field_0xC)->CellKind(toRow, toCol) == 7)
            westDoor = true;
    }
    toRow = row + 1;
    toCol = col;
    if (((Grid *)field_0xC)->CanStep(row, col, toRow, toCol) &&
        (!field_0x4 || !((Grid *)field_0xC)->CellRingCounter(toRow, toCol)))
    {
        node = (col << 16) | (row + 1);
        south = true;
        out->push_back(node);
        if (((Grid *)field_0xC)->CellKind(toRow, toCol) == 7)
            southDoor = true;
    }
    toRow = row - 1;
    toCol = col;
    if (((Grid *)field_0xC)->CanStep(row, col, toRow, toCol) &&
        (!field_0x4 || !((Grid *)field_0xC)->CellRingCounter(toRow, toCol)))
    {
        node = (col << 16) | (row - 1);
        out->push_back(node);
        if (((Grid *)field_0xC)->CellKind(row - 1, col) == 7)
            northDoor = true;
        toRow = row - 1;
        toCol = col - 1;
        if (west && !northDoor && !westDoor && ((Grid *)field_0xC)->CanStep(row, col, toRow, toCol) &&
            (!field_0x4 || !((Grid *)field_0xC)->CellRingCounter(toRow, toCol)))
        {
            node = ((col - 1) << 16) | (row - 1);
            out->push_back(node);
        }
        toRow = row - 1;
        toCol = col + 1;
        if (east && !northDoor && !eastDoor && ((Grid *)field_0xC)->CanStep(row, col, toRow, toCol) &&
            (!field_0x4 || !((Grid *)field_0xC)->CellRingCounter(toRow, toCol)))
        {
            node = ((col + 1) << 16) | (row - 1);
            out->push_back(node);
        }
    }
    if (south)
    {
        toRow = row + 1;
        toCol = col - 1;
        if (west && !southDoor && !westDoor && ((Grid *)field_0xC)->CanStep(row, col, toRow, toCol) &&
            (!field_0x4 || !((Grid *)field_0xC)->CellRingCounter(toRow, toCol)))
        {
            node = ((col - 1) << 16) | (row + 1);
            out->push_back(node);
        }
        toRow = row + 1;
        toCol = col + 1;
        if (east && !southDoor && !eastDoor && ((Grid *)field_0xC)->CanStep(row, col, toRow, toCol) &&
            (!field_0x4 || !((Grid *)field_0xC)->CellRingCounter(toRow, toCol)))
        {
            node = ((col + 1) << 16) | (row + 1);
            out->push_back(node);
        }
    }
}

// FUNCTION: 0x00A464D0
void Pathfinding::MapAbstractionSearchEnvironment::SetRouteMask(std::vector<unsigned int> *route)
{
    std::vector<unsigned int> *mask = &routeMask;
    mask->resize(0, 0);
    unsigned int words = abstraction->GetMaskWordCount();
    mask->resize(words, 0);
    for (unsigned int i = 0; i < route->size(); ++i)
    {
        unsigned short node = (unsigned short)(((RouteVectorAccess *)route)->At(i) >> 16);
        unsigned int *p = &((RouteVectorAccess *)mask)->At(node);
        unsigned int bit = 1u << (unsigned char)((RouteVectorAccess *)route)->At(i);
        *p = *p | bit;
    }
}
