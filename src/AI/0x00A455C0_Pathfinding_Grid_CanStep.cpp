namespace Pathfinding
{
struct Grid
{
    char pad0[0x20];
    int columns; // +0x20
    unsigned char CellKind(unsigned row, unsigned column);
    float CellHeightDifference(unsigned fromRow, unsigned fromColumn, unsigned toRow, unsigned toColumn);
    int CanStep(unsigned fromRow, unsigned fromColumn, unsigned toRow, unsigned toColumn);
};
} // namespace Pathfinding

// FUNCTION: 0x00A455C0
int Pathfinding::Grid::CanStep(unsigned fromRow, unsigned fromColumn, unsigned toRow, unsigned toColumn)
{
    unsigned char kind = CellKind(fromRow, fromColumn);
    if (kind < 9)
    {
        kind = CellKind(toRow, toColumn);
        if (kind < 8)
        {
            float h = CellHeightDifference(fromRow, fromColumn, toRow, toColumn);
            if (h <= 0.5f)
            {
                return 1;
            }
        }
    }
    return 0;
}
