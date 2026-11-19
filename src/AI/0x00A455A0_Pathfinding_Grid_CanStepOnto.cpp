// Candidate for 0x00A455A0 Pathfinding::Grid::CanStepOnto. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Pathfinding {
struct Grid {
    unsigned char CellKind(unsigned row, unsigned column);
    bool CanStepOnto(unsigned row, unsigned column);
};
}

// FUNCTION: 0x00A455A0
bool Pathfinding::Grid::CanStepOnto(unsigned row, unsigned column)
{
    unsigned char kind = CellKind(row, column);
    return kind < 8;
}
