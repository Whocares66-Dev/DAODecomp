#pragma once
#include "Pathfinding/MapAbstraction.h"
namespace Pathfinding {
class SearchEnvironment {
public:
    SearchEnvironment() : wide(false) {}
    virtual ~SearchEnvironment() {}
    virtual void GetSuccessors(unsigned int, std::vector<unsigned int>*) = 0;
    virtual float Cost(unsigned int, unsigned int, unsigned int) = 0;
    virtual bool IsDoorCell(unsigned int) = 0;
    bool wide;
};
class MapAbstractionSearchEnvironment : public SearchEnvironment {
public:
    MapAbstractionSearchEnvironment(void* abstraction, void* grid);
    virtual ~MapAbstractionSearchEnvironment();
    virtual void GetSuccessors(unsigned int node, std::vector<unsigned int>* out);
    virtual float Cost(unsigned int, unsigned int, unsigned int);
    virtual bool IsDoorCell(unsigned int);
    void SetRouteMask(std::vector<unsigned int>* route);
    MapAbstraction* abstraction;
    Grid* grid;
    std::vector<unsigned int> routeMask;
};
}


