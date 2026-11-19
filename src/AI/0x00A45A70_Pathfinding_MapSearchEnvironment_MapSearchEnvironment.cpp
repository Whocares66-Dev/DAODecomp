// Candidate for 0x00A45A70 Pathfinding::MapSearchEnvironment::MapSearchEnvironment. Check: python tools/daocheck.py <this file>

namespace Pathfinding {
class Grid;
class Pathfinder;

class SearchEnvironment {
public:
    virtual ~SearchEnvironment();
    virtual void GetSuccessors() = 0;
    virtual float Cost(unsigned int from, unsigned int to, unsigned int goal) = 0;
    virtual bool IsDoorCell(unsigned int node) = 0;
};

class MapSearchEnvironment : public SearchEnvironment {
public:
    MapSearchEnvironment(Grid* grid, Pathfinder* pathfinder);
    virtual ~MapSearchEnvironment();
    virtual void GetSuccessors();
    virtual float Cost(unsigned int from, unsigned int to, unsigned int goal);
    virtual bool IsDoorCell(unsigned int node);

    bool ringFilter;
    bool unk5[3];
    bool penaltiesOff;
    Grid* grid;
    Pathfinder* pathfinder;
};
}

// FUNCTION: 0x00A45A70
Pathfinding::MapSearchEnvironment::MapSearchEnvironment(Pathfinding::Grid* grid, Pathfinding::Pathfinder* pathfinder)
{
    ringFilter = false;
    penaltiesOff = false;
    this->grid = grid;
    this->pathfinder = pathfinder;
}
