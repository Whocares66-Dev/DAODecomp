#include "Pathfinding/MapAbstractionBuilder.h"


using namespace Pathfinding;

// FUNCTION: 0x00A4E5B0
int MapAbstractionBuilder::ParentBlock(int block)
{
    int col = block % blocksX;
    int row = block / blocksX;
    return col / 2 + ((blocksX + 1) / 2) * (row / 2);
}
