#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
namespace Pathfinding {
struct Grid {
    char pad0[0x20];
    int columns;
    int rows;
    char pad1[0x14];
    unsigned char* cells;
    int CellRingCounter(int row, int col);
};
}

// FUNCTION: 0x00A49240
int Pathfinding::Grid::CellRingCounter(int row, int col)
{
    unsigned char* data = cells;
    int result = 0;
    if (data != 0 && row < rows && col < columns && row >= 0 && col >= 0) {
        row = columns * row + col;
        _ReadWriteBarrier();
        unsigned char value = data[row];
        result = (value & 0xc0) > 0x40 ? 1 : value >> 6;
    }
    return result;
}
