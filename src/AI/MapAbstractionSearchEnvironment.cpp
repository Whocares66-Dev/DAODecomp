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

// From src/AI/0x00A457E0_Pathfinding_MapAbstractionSearchEnvironment_Cost.cpp
// FUNCTION: 0x00A457E0
float Pathfinding::MapAbstractionSearchEnvironment::Cost(unsigned int param_2, unsigned int param_3,
                                                         unsigned int param_4)
{
    float local_10;
    int local_14;
    int local_4;
    int local_8;
    abstraction->EntranceCell(param_2 >> 16, param_2 & 0xffff, &local_8, &local_4);
    int block = param_3 >> 16;
    abstraction->EntranceCell(block, param_3 & 0xffff, (int *)&param_2, &local_14);

    int a = local_8 > (int)param_2 ? local_8 - (int)param_2 : (int)param_2 - local_8;
    int b = local_4 > local_14 ? local_4 - local_14 : local_14 - local_4;
    if (a > b)
    {
        a = a - b;
        local_10 = (float)b * 1.4142135381698608 + (float)a;
    }
    else
    {
        b = b - a;
        local_10 = (float)a * 1.4142135381698608 + (float)b;
    }

    if (param_3 == param_4 || local_10 == 0.0f)
        return local_10;
    {
        {
            unsigned char uVar1 = grid->CellKind(local_14, param_2);
            int cnt = abstraction->EntranceCount(block);
            if (cnt != 1)
            {
                local_10 = local_10 + 1.0;
            }
            if (grid->CellCounter(local_14, param_2) != 0)
            {
                param_3 = abstraction->blockSize * 2;
                local_10 = (float)(int)param_3 + local_10;
            }
            if (grid != 0)
            {
                unsigned char kind = grid->CellKind(local_14, param_2);
                bool penalty = false;
                if (kind >= 8 || uVar1 == 6)
                {
                    penalty = true;
                }
                else
                {
                    int ring = grid->CellRingCounter(local_14, param_2);
                    if (ring != 0)
                    {
                        penalty = true;
                    }
                    else if ((unsigned char)wide != ring)
                    {
                        bool ok =
                            grid->CanStepOnto(local_14 + 1, param_2) && grid->CanStepOnto(local_14 - 1, param_2) &&
                            grid->CanStepOnto(local_14, param_2 + 1) && grid->CanStepOnto(local_14, param_2 - 1) &&
                            grid->CanStepOnto(local_14 + 1, param_2 + 1) &&
                            grid->CanStepOnto(local_14 + 1, param_2 - 1) &&
                            grid->CanStepOnto(local_14 - 1, param_2 + 1) &&
                            grid->CanStepOnto(local_14 - 1, param_2 - 1);
                        if (!ok)
                            penalty = true;
                    }
                }
                if (penalty)
                {
                    *(volatile unsigned int *)&param_3 = abstraction->blockSize * 2;
                    local_10 = (float)(int)param_3 + local_10;
                }
            }
        }
    }
    return local_10;
}

// From
// src/AI/0x00A45E40_Pathfinding_MapAbstractionSearchEnvironment_MapAbstractionSearchEnvironment.cpp
// FUNCTION: 0x00A45E40
Pathfinding::MapAbstractionSearchEnvironment::MapAbstractionSearchEnvironment(void *abstraction, void *grid)
    : abstraction(static_cast<MapAbstraction *>(abstraction)), grid(static_cast<Grid *>(grid))
{
}

// The original destructor omits the derived vptr store after LTCG.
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
