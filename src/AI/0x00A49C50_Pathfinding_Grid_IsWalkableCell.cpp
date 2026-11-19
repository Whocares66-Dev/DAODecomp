// Candidate for 0x00A49C50 Pathfinding::Grid::IsWalkableCell. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Pathfinding {
class Grid {
public:
    unsigned char CellKind(int row, int column);
    bool IsWalkableCell(int row, int column);
};
}

// FUNCTION: 0x00A49C50
bool Pathfinding::Grid::IsWalkableCell(int row, int column)
{
    unsigned char kind = CellKind(row, column);
    return kind < 9;
}
