#include "Pathfinding/FineSearch.h"
#include "Pathfinding/SearchEnvironment.h"

// FUNCTION: 0x00A552E0
void Pathfinding::FineSearch::PushOpenNode(unsigned parent, unsigned node, SearchEnvironment *cost, unsigned goal)
{
    unsigned n = node;
    FineSearch *self = this;
    unsigned *parentW = &self->NodeWordRef(parent);
    unsigned *w = &self->NodeWordRef(n);
    float h = cost->Cost(n, goal, goal);
    unsigned code = ((((n >> 16) - (parent >> 16)) * 3 - (parent & 0xffff)) + 4 + n) << 26;
    *w = (*w & 0xc3ffffff) | (code & 0x3c000000);
    float turn;
    unsigned pc = ((*parentW >> 26) & 0xf);
    unsigned nc = ((*w >> 26) & 0xf);
    unsigned bend = nc;
    if (pc == nc)
        bend = 0;
    else if (!pc)
        bend = pc;
    turn = bend == 0 ? 0.0f : 1.0f;
    unsigned gp = *parentW & 0x1fff;
    float gh = (float)gp * 0.5f;
    float c = cost->Cost(parent, n, goal);
    float g = c + gh + turn;
    unsigned gq = (unsigned)(g * 2.0f);
    if (gq >= 0x1000)
    {
        gq = 0xfff;
    }
    *w = (*w & 0xffffe000) | (gq & 0x1fff);
    unsigned hq = (unsigned)(h * 2.0f);
    if (hq >= 0x1000)
    {
        hq = 0xfff;
    }
    *w = ((hq & 0x1fff) | 0xfffe0000) << 13 | (*w & 0xfc001fff);
    self->HeapPush(n, w);
    if (h < self->keptH)
    {
        self->keptNode = n;
        self->keptH = h;
    }
}
