namespace Pathfinding {
class Grid {
public:
    char CellKind(int x, int y);
};

class MapSearchEnvironment {
public:
    bool IsDoorCell(unsigned int node);

    char pad0[0xC];
    Grid* grid;
};
}

// FUNCTION: 0x00A45570
bool Pathfinding::MapSearchEnvironment::IsDoorCell(unsigned int node)
{
    char cVar1 = grid->CellKind(node & 0xffff, node >> 0x10);
    return cVar1 == 7;
}
