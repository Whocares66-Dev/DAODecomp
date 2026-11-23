#pragma once
#include <Pathfinding/SearchEnvironment.h>

namespace Pathfinding {
class Grid {
public:
    unsigned char CellKind(int row, int column);
    int CellCounter(int row, int column);
    int CellRingCounter(int row, int col);
    bool CanStep(unsigned fromRow, unsigned fromColumn, unsigned toRow, unsigned toColumn);
};
class Pathfinder { public: char pad0[0xC0]; char flag0C0; };
class MapSearchEnvironment : public SearchEnvironment {
public:
    MapSearchEnvironment(Grid* grid, Pathfinder* pathfinder);
    virtual ~MapSearchEnvironment();
    virtual void GetSuccessors(unsigned int node, void* outNodes);
    virtual float Cost(unsigned int from, unsigned int to, unsigned int goal);
    virtual bool IsDoorCell(unsigned int node);
    void* field_0x8;
    Grid* field_0xC;
    Pathfinder* pathfinder;
};
}
