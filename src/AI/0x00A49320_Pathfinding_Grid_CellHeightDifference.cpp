#include <stdlib.h>

namespace Pathfinding {
class Grid {
public:
    char pad0[0x20];
    int columns;  // +0x20
    int rows;     // +0x24
    char pad1[0x18];
    short* heights;  // +0x40
    float CellHeightDifference(int row1, int column1, int row2, int column2);
};
}

extern float DAT_00C4C0D0;

// FUNCTION: 0x00A49320
float Pathfinding::Grid::CellHeightDifference(int row1, int column1, int row2, int column2)
{
    float result = DAT_00C4C0D0;
    if (heights != 0 && row1 < rows && column1 < columns && row1 >= 0 && column1 >= 0 &&
        row2 < rows && column2 < columns && row2 >= 0 && column2 >= 0) {
        int diff = (int)heights[columns * row1 + column1] - (int)heights[columns * row2 + column2];
        int absDiff = abs(diff);
        result = (float)(absDiff * 0.0625);
    }
    return result;
}
