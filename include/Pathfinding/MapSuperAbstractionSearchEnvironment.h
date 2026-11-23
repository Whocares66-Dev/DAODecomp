#pragma once
#include "Pathfinding/MapAbstraction.h"
namespace Pathfinding {
class SearchEnvironment {
public:
    SearchEnvironment() : field_0x4(false) {}
    virtual ~SearchEnvironment();
    virtual void GetSuccessors(unsigned int node, void* outNodes) = 0;
    virtual float Cost(unsigned int from, unsigned int to, unsigned int goal) = 0;
    virtual bool IsDoorCell(unsigned int node) = 0;
    bool field_0x4;
    MapAbstraction* field_0x8;
    Grid* field_0xC;
};
class MapSuperAbstractionSearchEnvironment : public SearchEnvironment {
public:
    MapSuperAbstractionSearchEnvironment(MapAbstraction* abstraction, Grid* grid);
    virtual void GetSuccessors(unsigned int node, void* outNodes);
    virtual float Cost(unsigned a, unsigned b, unsigned c);
    virtual bool IsDoorCell(unsigned int node);
};
}
