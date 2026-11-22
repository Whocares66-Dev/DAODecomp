#include "Pathfinding/SearchEnvironment.h"
namespace Pathfinding {
class Grid {
public:
    unsigned char CellKind(int row, int column);
    int CellCounter(int row, int column);
    int CellRingCounter(int row, int col);
};
class Pathfinder { public: char pad0[0xC0]; char flag0C0; };
class MapSearchEnvironment : public SearchEnvironment {
public:
    virtual ~MapSearchEnvironment();
    virtual void GetSuccessors(unsigned int node, void* outNodes);
    virtual float Cost(unsigned int from, unsigned int to, unsigned int goal);
    virtual bool IsDoorCell(unsigned int node);
    Pathfinder* pathfinder;
};
}
// FUNCTION: 0x00A45AA0
float Pathfinding::MapSearchEnvironment::Cost(unsigned int from, unsigned int to, unsigned int goal)
{
    static float s_cellFlagCostWeight = 3.0f;
    int a = (int)(from >> 0x10);
    int b = (int)(to >> 0x10);
    int c = (int)(from & 0xffff);
    int d = (int)(to & 0xffff);
    int iVar5;
    int iVar7;
    float cost;
    if (a > b) iVar5 = a - b; else iVar5 = b - a;
    if (c > d) iVar7 = c - d; else iVar7 = d - c;
    if (iVar5 > iVar7) {
        int iVar8 = iVar5 - iVar7;
        cost = (float)iVar7 * 1.5 + (float)iVar8;
    } else {
        int iVar8 = iVar7 - iVar5;
        cost = (float)iVar5 * 1.5 + (float)iVar8;
    }
    double result = cost;
    if (!*(bool*)&field_0x8 && to != goal && result != 0.0f) {
        unsigned char k = ((Grid*)field_0xC)->CellKind(d, b);
        Pathfinder* p = pathfinder;
        if (p == 0 || p->flag0C0 == 0) {
            if (k == 6) cost += 7.0;
            if (((Grid*)field_0xC)->CellRingCounter(d, b) != 0)
                cost = (float)((Grid*)field_0xC)->CellRingCounter(d, b) * s_cellFlagCostWeight + cost;
        } else if (k == 5) {
            cost += 7.0;
            goto done;
        }
        if (k == 7) cost += 8.0;
    done:
        if (((Grid*)field_0xC)->CellKind(d + 1, b + 1) >= 8) cost += 1.0;
        if (((Grid*)field_0xC)->CellKind(d - 1, b - 1) >= 8) cost += 1.0;
        if (((Grid*)field_0xC)->CellKind(d + 1, b - 1) >= 8) cost += 1.0;
        if (((Grid*)field_0xC)->CellKind(d - 1, b + 1) >= 8) cost += 1.0;
        if (((Grid*)field_0xC)->CellKind(d + 1, b + 1) == 7 ||
            ((Grid*)field_0xC)->CellKind(d - 1, b - 1) == 7 ||
            ((Grid*)field_0xC)->CellKind(d + 1, b - 1) == 7 ||
            ((Grid*)field_0xC)->CellKind(d - 1, b + 1) == 7) cost += 1.0;
        if (((Grid*)field_0xC)->CellCounter(d, b) != 0) cost += 2.0;
        return cost;
    }
    return cost;
}
