#include <xmmintrin.h>
#include "Pathfinding/AreaGridMap.h"  // verified class header (tools/adopt.py)

namespace Pathfinding {

class Grid {
public:
    unsigned char CellKind(int row, int column);
    int RowOfPoint(float* point);
    int ColumnOfPoint(float* point);
    float* CellPosition(float* out, int row, int column, bool useTrace, void* area);
    char pad0[0x20];
    int columns;
    int rows;
    static float s_infinityClear;
};



class World {
public:
    AreaGridMap* areaGrids;
    bool TriangleClear(int areaId, float* p0, void* p1, void* p2);
};

}

namespace Geometry {
bool __cdecl PointInTriangle(void* p, void* a, void* b, void* c);
}

__declspec(align(16)) struct Vec4f {
    float x, y, z, w;
};

// FUNCTION: 0x00A471E0
bool Pathfinding::World::TriangleClear(int areaId, float* p0, void* p1, void* p2)
{
    int* slot = (int*)areaGrids->Find(areaId);
    if (slot == 0) {
        return false;
    }
    Pathfinding::Grid* grid = (Pathfinding::Grid*)*slot;
    if (grid == 0) {
        return false;
    }
    if (!(0 < grid->columns) || !(0 < grid->rows)) {
        return false;
    }
    Vec4f mnv;
    mnv.x = p0[0];
    mnv.y = p0[1];
    mnv.z = p0[2];
    _mm_store_ps(&mnv.x, _mm_min_ps(_mm_min_ps(*(__m128*)&mnv, *(__m128*)p1), *(__m128*)p2));
    Vec4f mxv;
    mxv.x = p0[0];
    mxv.y = p0[1];
    mxv.z = p0[2];
    _mm_store_ps(&mxv.x, _mm_max_ps(_mm_max_ps(*(__m128*)&mxv, *(__m128*)p1), *(__m128*)p2));

    if (mnv.x < Pathfinding::Grid::s_infinityClear && mxv.x > -Pathfinding::Grid::s_infinityClear) {
        Vec4f pt;
        pt.z = 0.0f;
        pt.x = mxv.x;
        pt.y = mnv.y;
        int row = grid->RowOfPoint(&pt.x);
        int rowMax = grid->RowOfPoint(&mxv.x);
        int colMax = grid->ColumnOfPoint(&mnv.x);
        int colMin = grid->ColumnOfPoint(&pt.x);
        for (int rowIndex = row; rowIndex <= rowMax; ++rowIndex) {
            for (int column = colMax; column <= colMin; ++column) {
                unsigned char kind = grid->CellKind(rowIndex, column);
                if (kind >= 8 || kind == 7) {
                    Vec4f buf;
                    float* r = grid->CellPosition(&buf.x, rowIndex, column, false, 0);
                    _mm_store_ps(&pt.x, *(__m128*)r);
                    if (Geometry::PointInTriangle(&pt, p0, p1, p2)) return false;
                }
            }
        }
    }
    return true;
}
