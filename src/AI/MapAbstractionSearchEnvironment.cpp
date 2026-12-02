#define PATHFINDING_MAP_ABSTRACTION_SEARCH_ENVIRONMENT_IMPLEMENTATION
#include "Pathfinding/MapAbstractionSearchEnvironment.h"
namespace std
{
template <> unsigned int vector<unsigned int>::size() const;
template <> void vector<unsigned int>::resize(unsigned int, unsigned int);
} // namespace std
namespace Pathfinding
{
// Preserve the checked inline operations while size() remains an external call.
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

// From
// src/AI/0x00A45E40_Pathfinding_MapAbstractionSearchEnvironment_MapAbstractionSearchEnvironment.cpp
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

// From
// src/AI/0x00A45EA0_Pathfinding_MapAbstractionSearchEnvironment_MapAbstractionSearchEnvironment.cpp
// FUNCTION: 0x00A45EA0
Pathfinding::MapAbstractionSearchEnvironment::~MapAbstractionSearchEnvironment()
{
}

// From
// src/AI/0x00A45F20_Pathfinding_MapAbstractionSearchEnvironment_GetSuccessors.cpp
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
                ((RouteVectorAccess *)out)->Push(node);
            }
        }
        else
        {
            node = (cand[i].first << 16) | cand[i].second;
            ((RouteVectorAccess *)out)->Push(node);
        }
    }
}

// From
// src/AI/0x00A464D0_Pathfinding_MapAbstractionSearchEnvironment_SetRouteMask.cpp
// FUNCTION: 0x00A464D0
void Pathfinding::MapAbstractionSearchEnvironment::SetRouteMask(std::vector<unsigned int> *route)
{
    std::vector<unsigned int> *mask = &routeMask;
    mask->resize(0, 0);
    unsigned int words = abstraction->GetMaskWordCount();
    mask->resize(words, 0);
    unsigned int i = 0;
    if (route->size() > 0)
    {
        do
        {
            unsigned short node = (unsigned short)(((RouteVectorAccess *)route)->At(i) >> 16);
            unsigned int *p = &((RouteVectorAccess *)mask)->At(node);
            unsigned int bit = 1u << (unsigned char)((RouteVectorAccess *)route)->At(i);
            i = i + 1;
            *p = *p | bit;
        } while (i < route->size());
    }
}
