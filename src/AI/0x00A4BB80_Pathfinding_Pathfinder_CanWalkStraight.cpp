#include <math.h>
#include <xmmintrin.h>

namespace Math {
struct Vector4f {
    float x, y, z, w;
};
}

namespace Pathfinding {
using Math::Vector4f;

class Grid {
public:
    char pad0[0x30];
    float cellSize;
    int RowOfPoint(float* point);
    int ColumnOfPoint(float* point);
    unsigned char CellKind(int row, int column);
    int CellCounter(int row, int column);
    float CellHeightDifference(int row1, int column1, int row2, int column2);
};

struct AreaGridEntry {
    Grid* grid;
};

class Pathfinder {
public:
    char pad0[0xBC];
    int unkBc;
    unsigned char moverClass;
    float moverSize;
    float smoothingSize;
    void* timer;
    float timeLimit;
    int unkD4;
    AreaGridEntry* areaGrid;
    bool CanWalkStraight(const float* from, const float* to, char flagA, char ignoreCounter);
};

}

struct Vector3 {
    float x,y,z;
    static Vector3* Normalized(Vector3* out, const Vector3* v);
};

__forceinline float Length(Math::Vector4f v) { __declspec(align(16)) Math::Vector4f t; *(__m128*)&t=*(__m128*)&v; return sqrtf(t.x*t.x+t.y*t.y+t.z*t.z); }

__forceinline void CopyCoordinates(Math::Vector4f& out, const float* p)
{
    out.x = p[0];
    out.y = p[1];
    out.z = p[2];
}

// FUNCTION: 0x00A4BB80
bool Pathfinding::Pathfinder::CanWalkStraight(const float* from, const float* to, char flagA, char ignoreCounter)
{
    __declspec(align(16)) Vector4f cur;
    __declspec(align(16)) Vector4f fromV;
    __declspec(align(16)) Vector4f toV;
    CopyCoordinates(fromV, from);
    *(__m128*)&cur = *(__m128*)&fromV;
    CopyCoordinates(toV, to);

    __declspec(align(16)) union { Vector4f delta; int ring[8]; } temporary;
    Vector4f& d = temporary.delta;
    *(__m128*)&d = _mm_sub_ps(*(__m128*)&toV, *(__m128*)&cur);
    volatile float len = Length(d);
    if (areaGrid == 0) {
        return false;
    }
    Grid* g = areaGrid->grid;
    bool smallEnough = true;
    if (!(moverSize > g->cellSize)) smallEnough = false;
    float cell = g->cellSize;
    float half = cell * 0.5;
    __declspec(align(16)) Vector4f n;
    *(__m128*)&n = *(__m128*)&d;
    float step = half / len;
    n.z = 0.0f;
    Vector3* dir = Vector3::Normalized((Vector3*)&d, (const Vector3*)&n);
    Vector4f& sv = n;
    sv.x = half * dir->x;
    sv.y = dir->y * half;
    sv.z = half * dir->z;


    int row = g->RowOfPoint((float*)&cur);
    int col = g->ColumnOfPoint((float*)&cur);
    float acc = 0.0f;
    int prevRow = row;
    int prevCol = col;
    int cnt = 0;
    int cells[9];
    cells[0] = 0;
    cells[1] = 0;
    cells[2] = 0;
    cells[3] = 0;
    cells[4] = 0;
    cells[5] = 0;
    cells[6] = 0;
    cells[7] = 0;
    cells[8] = 0;

    while (acc <= 1.0f) {
        if (ignoreCounter == 0) {
            if (g->CellCounter(row, col) != 0) return false;
        }
        for (int a = -1; a <= 1; ++a) {
            for (int b = -1; b <= 1; ++b) {
                unsigned char kind = g->CellKind(row + a, b + col);
                if (kind < 8 && kind != 7) {
                    if (kind == 6) {
                        if (moverClass == 0) {
                            if (flagA == 0) goto blocked;
                        }
                    } else if (kind == 5 && moverClass != 0) {
                        if (flagA == 0) goto blocked;
                    }
                } else {
blocked:
                    if (smallEnough) return false;
                    if (a == 0 && b == 0) return false;
                    cells[b + a * 3 + 4] = cells[b + a * 3 + 4] + 1;
                    cnt = cnt + 1;
                }
            }
        }
        float hd = g->CellHeightDifference(prevRow, prevCol, row, col);
        if (hd > 0.5f) return false;

    
        prevRow = row;
        prevCol = col;
        *(__m128*)&cur = _mm_add_ps(*(__m128*)&sv, *(__m128*)&cur);
        row = g->RowOfPoint((float*)&cur);
        col = g->ColumnOfPoint((float*)&cur);
        acc = acc + step;
    }

    if (cnt != 0) {
        int* ring = temporary.ring;
        ring[0] = 0;
        ring[1] = 1;
        ring[2] = 2;
        ring[3] = 5;
        ring[4] = 8;
        ring[5] = 7;
        ring[6] = 6;
        ring[7] = 3;

        int run = 0;
        for (int i = 0; i < 12; ++i) {
            int idx = ring[i % 8];
            if (cells[idx] == 0) {
                run = run + 1;
                if (run > 3) return false;
            } else {
                run = 0;
            }
        }
    }
    return true;
}
