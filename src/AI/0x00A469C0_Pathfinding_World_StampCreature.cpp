#include <xmmintrin.h>
#include "Pathfinding/AreaGridMap.h"

namespace Pathfinding {

class Grid {
public:
    char pad0[0x20];
    int columns;
    int rows;
    char pad1[0x8];
    float cellSize;
    int ColumnOfPoint(float* point);
    int RowOfPoint(float* point);
    float* CellCentreXY(float* out, int row, int column);
    unsigned char CellKind(int row, int column);
    void AddRingCounter(int row, int column);
    void RemoveRingCounter(int row, int column);
    int CellRingCounter(int row, int column);
    void SetCellKind(int row, int column, unsigned char kind);
};

class World {
public:
    AreaGridMap* areaGrids;
    void StampCreature(bool lift, void* position, float radius, bool ghost, bool soft, void* record);
};

}

__declspec(align(16)) struct Float4 {
    float x, y, z, w;
};

// FUNCTION: 0x00A469C0
void Pathfinding::World::StampCreature(bool lift, void* position, float radius, bool ghost, bool soft, void* record)
{
    float radiusPadding = soft ? 0.5f : 1.0f;
    float* pos = (float*)position;
    unsigned char* bits = (unsigned char*)record;
    int* slot = (int*)areaGrids->Find(*(int*)((char*)pos + 0x20));
    if (slot == 0) {
        return;
    }
    Pathfinding::Grid* grid = (Pathfinding::Grid*)*slot;
    if (grid == 0 || grid->columns <= 0 || grid->rows <= 0) {
        return;
    }
    float cellSize = grid->cellSize;
    double dr = radiusPadding + (double)radius;
    Float4 lo;
    Float4 hi;
    lo.x = (float)(pos[0] - dr);
    lo.y = (float)(pos[1] - dr);
    lo.z = 0.0f;
    hi.x = (float)(pos[0] + dr);
    hi.y = (float)(pos[1] + dr);
    hi.z = 0.0f;
    int minCol = grid->ColumnOfPoint((float*)&lo);
    int minRow = grid->RowOfPoint((float*)&lo);
    int maxCol = grid->ColumnOfPoint((float*)&hi);
    int maxRow = grid->RowOfPoint((float*)&hi);
    int cCol = grid->ColumnOfPoint(pos);
    int cRow = grid->RowOfPoint(pos);
    int idx = -1;

    float r2 = radius * radius;
    float sq = (float)(dr * dr);
    float thr = (float)(cellSize * cellSize * 0.5);
    int lastCol = -1;
    int lastRow = -1;
    float zero = 0.0f;
    for (int row = minRow; row <= maxRow; ++row) {
        for (int col = minCol; col <= maxCol; ++col) {
            bool isRing = false;
            if (row == cRow && col == cCol) {
                goto cell;
            }
            {
                Float4 c;
                grid->CellCentreXY((float*)&c, row, col);
                __m128 dv = _mm_sub_ps(_mm_load_ps((float*)&c), _mm_load_ps(pos));
                Float4 d;
                _mm_store_ps((float*)&d, dv);
                float distanceSquared = d.x * d.x + d.y * d.y + zero * zero;
                if (!(distanceSquared > r2) || distanceSquared - r2 < thr) {
                    goto cell;
                }
                if (!(distanceSquared > sq) && !ghost) {
                    isRing = true;
                    goto cell;
                }
                continue;
            }
cell:
            if (row != lastRow || col != lastCol) {
                lastRow = row;
                lastCol = col;
                int kind = grid->CellKind(row, col);
                idx = idx + 1;
                if (!lift) {
                    if (kind < 7 && kind != 6 && (!isRing || (unsigned)grid->CellRingCounter(row, col) < 3u)) {
                        bits[idx >> 3] = (unsigned char)(bits[idx >> 3] | (1 << (idx & 7)));
                        if (isRing || soft) {
                            grid->AddRingCounter(row, col);
                        } else {
                            grid->SetCellKind(row, col, !ghost + 5);
                        }
                    }
                } else {
                    unsigned char stamped = bits[idx >> 3] & 1;
                    bits[idx >> 3] >>= 1;
                    if (stamped) {
                        if (isRing || soft) {
                            grid->RemoveRingCounter(row, col);
                        } else if (kind == 6 || kind == 5) {
                            grid->SetCellKind(row, col, 1);
                        }
                    }

                }
            }
        }
    }
}
