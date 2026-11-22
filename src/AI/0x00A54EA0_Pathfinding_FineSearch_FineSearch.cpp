// Candidate for 0x00A54EA0 Pathfinding::FineSearch::FineSearch.

#include "Pathfinding/FineSearchBase.h"

namespace Pathfinding {
class FineSearch : public FineSearchBase {
public:
    FineSearch();
    int expansions;
    unsigned keptNode;
    float keptH;
    std::vector<unsigned> successors;
};
}

// FUNCTION: 0x00A54EA0
Pathfinding::FineSearch::FineSearch()
    : Pathfinding::FineSearchBase()
{ try { successors.first = 0; successors.last = 0; successors.end = 0; } catch (...) { throw; } }
