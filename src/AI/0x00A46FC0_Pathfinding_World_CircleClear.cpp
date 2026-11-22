#include <math.h>
#include <xmmintrin.h>
#include "Pathfinding/AreaGridMap.h"

namespace Geometry {
struct Vec4f {
    float x, y, z, w;
};
int PointWithinRadius2D(const Vec4f* a, const Vec4f* b, float r);
}

namespace Pathfinding {

class Grid {
public:
    static float s_infinityClear;
    char pad0[0x20];
    int columns;
    int rows;
    char pad1[0x8];
    float cellSize;
    unsigned char CellKind(int row, int column);
    int CellCounter(int row, int column);
    int RowOfPoint(float* point);
    int ColumnOfPoint(float* point);
    float* CellPosition(float* out, int row, int column, bool useTrace, void* area);
};



class World {
public:
    AreaGridMap* areaGrids;
    bool CircleClear(int areaId, void* position, float radius, bool flagA, bool flagB);
};

}

// FUNCTION: 0x00A46FC0
bool Pathfinding::World::CircleClear(int areaId, void* position, float radius, bool flagA, bool flagB)
{
    void* volatile spill = position;
    float* pos = (float*)position;
    int found = areaGrids->Find(areaId);
    if (found == 0) {
        return false;
    }
    Pathfinding::Grid* grid = *(Pathfinding::Grid**)found;
    if (grid == 0 || grid->columns <= 0 || grid->rows <= 0) {
        return false;
    }
    struct { int rowMax; float cellSize; } limits;
    limits.cellSize = grid->cellSize;

    struct Box3 {
        float x, y, z, w;
    };
    struct Bounds { Box3 lo, hi; } bounds;

    bounds.lo.x = pos[0] - radius;
    bounds.lo.y = pos[1] - radius;
    bounds.lo.z = pos[2];
    bounds.hi.x = pos[0] + radius;
    bounds.hi.y = radius + pos[1];
    bounds.hi.z = pos[2];

    if (bounds.lo.x < Grid::s_infinityClear && bounds.hi.x > -Grid::s_infinityClear) {
        __declspec(align(16)) Geometry::Vec4f cell;
        cell.z = 0.0f;
        cell.x = bounds.hi.x;
        cell.y = bounds.lo.y;
        int row = grid->RowOfPoint((float*)&bounds.lo);
        limits.rowMax = grid->RowOfPoint((float*)&bounds.hi);
        int colMin = grid->ColumnOfPoint((float*)&bounds.lo);
        int colMax = grid->ColumnOfPoint((float*)&bounds.hi);

        for (; row <= limits.rowMax; ++row) {
            for (int col = colMin; col <= colMax; ++col) {
                unsigned char kind = grid->CellKind(row, col);
                if (kind >= 8 || kind == 7 || (flagA && kind == 6) || (flagB && grid->CellCounter(row, col) > 0)) {
                    __declspec(align(16)) Geometry::Vec4f delta;
                    __declspec(align(16)) Geometry::Vec4f tmp;

                    *(__m128*)&cell = *(__m128*)grid->CellPosition((float*)&tmp, row, col, false, 0);
                    if ((char)Geometry::PointWithinRadius2D(&cell, (Geometry::Vec4f*)spill, radius)) {
                        return false;
                    }
                    *(__m128*)&delta = _mm_sub_ps(*(__m128*)&cell, *(__m128*)spill);
                    float dx = ((float*)&delta)[0];
                    float dy = ((float*)&delta)[1];
                    float zero = 0.0f;
                    float d2 = (dy * dy + dx * dx) + zero * zero;
                    float dist = (float)sqrt((double)d2);
                    if (dist < limits.cellSize) {
                        return false;
                    }
                }
            }
        }
    }
    return true;
}









