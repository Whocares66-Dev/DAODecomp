#include "Elem16.h"  // verified class header (tools/adopt.py)
class FUN_009E1CF0_Class {
public:
    unsigned count, capacity;
    int unk08;
    Elem16** data;

    void FUN_009E1CF0(const Elem16& value);
};

class FUN_009E1D40_Class {
public:
    char pad0[0x14];
    FUN_009E1CF0_Class cells;
    char pad24[0x1C];
    Elem16 cell;

    __forceinline void SetCell(int x, int y)
    {
        if ((reinterpret_cast<int*>(&cell.list0)[0] - x) | (reinterpret_cast<int*>(&cell.list0)[1] - y)) {
            if (reinterpret_cast<int*>(&cell.list0)[2] | cell.d)
                cells.FUN_009E1CF0(cell);
            reinterpret_cast<int*>(&cell.list0)[0] = x;
            reinterpret_cast<int*>(&cell.list0)[1] = y;
            reinterpret_cast<int*>(&cell.list0)[2] = 0;
            cell.d = 0;
        }
    }

    void FUN_009E1D40(int y, int x1, int y1, int x2, int y2);
};

// Accumulates an edge segment's signed coverage and area across one row of cells.
// FUNCTION: 0x009E1D40
void FUN_009E1D40_Class::FUN_009E1D40(int y, int x1, int y1, int x2, int y2)
{
    enum { subpixelShift = 8, subpixelScale = 1 << subpixelShift, subpixelMask = subpixelScale - 1 };
    int x = x1 >> subpixelShift;
    int endX = x2 >> subpixelShift;
    int startFraction = x1 & subpixelMask;
    int endFraction = x2 & subpixelMask;

    if (y1 == y2) {
        SetCell(endX, y);
        return;
    }

    int delta;
    if (x == endX) {
        delta = y2 - y1;
        reinterpret_cast<int*>(&cell.list0)[2] += delta;
        cell.d += (startFraction + endFraction) * delta;
        return;
    }

    int numerator = (subpixelScale - startFraction) * (y2 - y1);
    int boundary = subpixelScale;
    int step = 1;
    int dx = x2 - x1;
    if (dx < 0) {
        numerator = startFraction * (y2 - y1);
        boundary = 0;
        step = -1;
        dx = -dx;
    }

    delta = numerator / dx;
    int remainder = numerator % dx;
    if (remainder < 0) {
        --delta;
        remainder += dx;
    }
    reinterpret_cast<int*>(&cell.list0)[2] += delta;
    cell.d += (startFraction + boundary) * delta;

    x += step;
    SetCell(x, y);
    y1 += delta;

    if (x != endX) {
        numerator = subpixelScale * (y2 - y1 + delta);
        int fullCellDelta = numerator / dx;
        int fullCellRemainder = numerator % dx;
        if (fullCellRemainder < 0) {
            --fullCellDelta;
            fullCellRemainder += dx;
        }

        remainder -= dx;
        do {
            delta = fullCellDelta;
            remainder += fullCellRemainder;
            if (remainder >= 0) {
                remainder -= dx;
                ++delta;
            }
            reinterpret_cast<int*>(&cell.list0)[2] += delta;
            cell.d += subpixelScale * delta;
            y1 += delta;
            x += step;
            SetCell(x, y);
        } while (x != endX);
    }

    delta = y2 - y1;
    reinterpret_cast<int*>(&cell.list0)[2] += delta;
    cell.d += (endFraction + subpixelScale - boundary) * delta;
}
