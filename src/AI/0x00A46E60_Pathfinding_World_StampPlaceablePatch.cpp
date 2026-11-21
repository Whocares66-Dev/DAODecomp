// Candidate for 0x00A46E60 Pathfinding::World::StampPlaceablePatch

#include <xmmintrin.h>
#include "Pathfinding/AreaGridMap.h"  // verified class header (tools/adopt.py)

struct __declspec(align(16)) Vec4 { float x, y, z, w; };
struct Quat4 { float x, y, z, w; };

class Vector3 {
public:
    static void* UnitY();
};

class Quaternion {
public:
    static Vec4* FromTo(Vec4* out, void* from, void* to);
    static void RotateVector(Vec4* out, Quat4* q, Vec4* v);
};

namespace Pathfinding {

class Grid {
public:
    char pad0[0x20];
    int columns;
    int rows;
    int RowOfPoint(Vec4* point);
    int ColumnOfPoint(Vec4* point);
    void AddPlaceableCounter(int row, int column);
    void RemovePlaceableCounter(int row, int column);
    Vec4* CellPosition(Vec4* out, int row, int column, bool useTrace, void* area);
};



class World {
public:
    AreaGridMap* areaGrids;
    void StampPlaceablePatch(int a1, int areaId, void* position, void* orientation, void* patch, int mode);
};

}

// FUNCTION: 0x00A46E60
void Pathfinding::World::StampPlaceablePatch(int a1, int areaId, void* position, void* orientation, void* patch, int mode)
{
    int found = areaGrids->Find(areaId);
    if (found == 0) return;
    Grid* grid = *(Grid**)found;
    if (grid == 0) return;
    if (grid->columns <= 0) return;
    if (grid->rows <= 0) return;

    Quat4 q;
    q.x = 0; q.y = 0; q.z = 0; q.w = 1;
    Vec4 rot;
    Vec4* f = Quaternion::FromTo(&rot, Vector3::UnitY(), orientation);
    q.x = f->x; q.y = f->y; q.z = f->z; q.w = f->w;

    Grid* patchGrid = (Grid*)patch;
    int j = 0;
    int i = 0;
    if (patchGrid->columns > 0) {
        do {
            j = 0;
            if (patchGrid->rows > 0) {
                do {
                    Vec4 cell;
                    Vec4* pc = patchGrid->CellPosition(&cell, j, i, false, 0);
                    Quaternion::RotateVector(&rot, &q, pc);
                    *(__m128*)&rot = _mm_add_ps(*(__m128*)position, *(__m128*)&rot);
                    int row = grid->RowOfPoint(&rot);
                    int column = grid->ColumnOfPoint(&rot);
                    switch (mode) {
                    case 0:
                        grid->AddPlaceableCounter(row, column);
                        break;
                    case 1:
                        grid->RemovePlaceableCounter(row, column);
                        break;
                    }
                    ++j;
                } while (j < patchGrid->rows);
            }
            ++i;
        } while (i < patchGrid->columns);
    }
}
