#include "Pathfinding/FineSearchBase.h"  // verified class header (tools/adopt.py)
namespace ECMemory {
void operator_delete(void* p) throw();
}

namespace Pathfinding {

class AStarSearch {
public:
    ~AStarSearch() throw();
    char pad0[0x50];
};

class AbstractSearch : public AStarSearch {
public:
    ~AbstractSearch() {
        if (neighbours.first != 0) {
            ECMemory::operator_delete(neighbours.first);
        }
        neighbours.first = 0;
        neighbours.last = 0;
        neighbours.end = 0;
    }
    int unk50;
    std::vector<unsigned int> neighbours;
};

class FineSearch : public FineSearchBase {
public:
    ~FineSearch() {
        if (successors.first != 0) {
            ECMemory::operator_delete(successors.first);
        }
        successors.first = 0;
        successors.last = 0;
        successors.end = 0;
    }
    int unk3C[3];
    std::vector<unsigned> successors;
};

class Pathfinder {
public:
    ~Pathfinder();
    AbstractSearch abstractSearch;
    FineSearch fineSearch;
    int unkBc;
    unsigned char moverClass;
    float moverSize;
    float smoothingSize;
    void* timer;
    float timeLimit;
    int unkD4;
    void* areaGrid;
};

}

// FUNCTION: 0x00A4E120
Pathfinding::Pathfinder::~Pathfinder() {
}
