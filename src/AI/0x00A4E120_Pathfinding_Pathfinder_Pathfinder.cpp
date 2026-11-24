void __cdecl operator delete(void*) throw();
#include <vector>
#define DAO_PATHFINDING_VECTOR_DEFINED // Use VC8 vector instead of the legacy AbstractSearch stand-in.
#include "Pathfinding/AbstractSearch.h"  // verified class header (tools/adopt.py)
#include "Pathfinding/FineSearchBase.h"  // verified class header (tools/adopt.py)
namespace ECMemory {
}

namespace Pathfinding {

class FineSearch : public FineSearchBase {
public:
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
