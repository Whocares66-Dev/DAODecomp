#include <xmmintrin.h>
#include "Pathfinding/AreaGridMap.h"

namespace Pathfinding {

class Grid {
public:
    float* CellPosition(float* out, int row, int column, bool useTrace, void* area);
    int RowOfPoint(float* point);
    int ColumnOfPoint(float* point);
    unsigned char CellKind(int row, int column);
    void SetCellKind(int row, int column, unsigned char kind);
    char pad0[0x20];
    int unk20;
    int unk24;
};

class World {
public:
    void StampPatch(int a1, unsigned int areaId, void* position, void* facing, Grid* extra, int mode);
    AreaGridMap* areaGrids;
};

}

class Vector3 {
public:
    static void* UnitY();
};

class Quaternion {
public:
    static float* FromTo(float* out, void* from, void* to);
    static void RotateVector(float* out, float* q, float* v);
};

struct StampVec4 {
    float x, y, z, w;
    StampVec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
};

// FUNCTION: 0x00A46CC0
void Pathfinding::World::StampPatch(int a1, unsigned int areaId, void* position, void* facing, Pathfinding::Grid* extra, int mode)
{
    float* pv = (float*)position;
    int* slot = (int*)areaGrids->Find((int)areaId);
    if (slot == 0) {
        return;
    }
    Pathfinding::Grid* g = (Pathfinding::Grid*)*slot;
    if (g == 0 || g->unk20 <= 0 || g->unk24 <= 0) {
        return;
    }
    float tmp[4];
    __declspec(align(16)) float sum[4];
    StampVec4 dir(0.0f, 0.0f, 0.0f, 1.0f);
    float* qp = Quaternion::FromTo(sum, Vector3::UnitY(), facing);
    dir.x = qp[0];
    dir.y = qp[1];
    int outer = 0;
    dir.z = qp[2];
    dir.w = qp[3];
    if (extra->unk20 > 0) {
        int inner = 0;

        do {
            inner = 0;
            if (extra->unk24 > 0) {
                do {
                    float* pos = extra->CellPosition(tmp, inner, outer, false, 0);

                    Quaternion::RotateVector(sum, (float*)&dir, pos);
                    *(__m128*)sum = _mm_add_ps(*(__m128*)pv, *(__m128*)sum);
                    int row = g->RowOfPoint(sum);
                    int column = g->ColumnOfPoint(sum);
                    switch (mode) {
                    case 0:
                        if (g->CellKind(row, column) < 8) {
                            g->SetCellKind(row, column, extra->CellKind(inner, outer));
                        }
                        break;
                    case 1:
                        if (g->CellKind(row, column) != 8) {
                            if (g->CellKind(row, column) != 7) {
                                break;
                            }
                        }
                        g->SetCellKind(row, column, 1);
                        break;
                    }
                    ++inner;
                } while (inner < extra->unk24);
            }
            ++outer;
        } while (outer < extra->unk20);
    }
}




