#define __forceinline __declspec(noinline)
#include "Quaternion.h"
#undef __forceinline
#include <xmmintrin.h>
namespace Math { class Vector4f; }
// the placeable as this function sees it; the bytes between are padding (include/CCPlaceable.h has the class, whose
// Math::Vector4f members and FixedArray change this function's x87 scheduling: it stays on this view)
class CCPlaceable {
public:
    bool Covers(float* point);
    char pad0[0x120];
    float position[4];
    float orientation[4];
    char pad140[0x658 - 0x140];
    unsigned short state;
    char pad65A[0x690 - 0x65A];
    int** walkPatches;
    unsigned int walkPatchCount;
};
namespace Core { class PointerArray { public: void Free() throw(); }; }
namespace ECBase {
template<class T> class ECStaticArray : public Core::PointerArray {
public:
    void* data; unsigned count;
    ECStaticArray(unsigned count);
    ~ECStaticArray() throw() { Free(); }
    T* At(unsigned index);
};
}
__forceinline void Decrement(int& n) { n += -1; }
__forceinline int Last(int n) { Decrement(n); return n; }
__forceinline int LastAgain(int n) { return Last(n); }
__forceinline int LastThird(int n) { return LastAgain(n); }
namespace Pathfinding {
class Grid {
public:
    char pad0[0x20]; unsigned columns; unsigned rows; char pad1[8]; float cellSize;
    Math::Vector4f* CellPosition(Math::Vector4f* out, int row, int column, bool useTrace, void* area);
};
}
namespace Geometry { bool PointInPolygon2D(float*, void*); }
#pragma inline_depth(0)  // Vector3::UnitY is a call here, as in the exe
struct RotationFrame { Quaternion quat; __declspec(align(16)) Vector3 rot; __forceinline RotationFrame(Vector3* up) : quat(Quaternion::FromTo(Vector3::UnitY(), up)) {} };
// FUNCTION: 0x0074DC40
bool CCPlaceable::Covers(float* point) {
    unsigned count = *(volatile unsigned*)&walkPatchCount;
    if (state < count) {
        Pathfinding::Grid*** slot = (Pathfinding::Grid***)&walkPatches[state];
        Pathfinding::Grid** entry = *slot;
        if (entry) {
            Pathfinding::Grid* grid = *entry;
            if (grid && grid->rows && grid->columns) {
                ECBase::ECStaticArray<Math::Vector4f> pts(4);
                __declspec(align(16)) Math::Vector4f tmp;
                __m128* s = (__m128*)grid->CellPosition(&tmp,0,0,false,0);
                *(__m128*)pts.At(0) = *s;
                s = (__m128*)grid->CellPosition(&tmp,0,LastThird(grid->columns),false,0);
                *(__m128*)pts.At(1) = *s;
                s = (__m128*)grid->CellPosition(&tmp,LastThird(grid->rows),LastThird(grid->columns),false,0);
                *(__m128*)pts.At(2) = *s;
                s = (__m128*)grid->CellPosition(&tmp,LastThird(grid->rows),0,false,0);
                *(__m128*)pts.At(3) = *s;
                float half = grid->cellSize * 0.5;
                pts.At(0)->x -= half; pts.At(0)->y -= half;
                pts.At(1)->x += half; pts.At(1)->y -= half;
                pts.At(2)->x += half; float& y = pts.At(2)->y; y = (volatile float&)y + half;
                pts.At(3)->x -= half; float& y3 = pts.At(3)->y; y3 = (volatile float&)y3 + half;
                RotationFrame frame((Vector3*)orientation);
                *(__m128*)&tmp = _mm_add_ps(*(__m128*)Quaternion::RotateVector(&frame.rot,&frame.quat,(Vector3*)pts.At(0)),*(__m128*)position); *(__m128*)pts.At(0) = *(__m128*)&tmp;
                *(__m128*)&tmp = _mm_add_ps(*(__m128*)position,*(__m128*)Quaternion::RotateVector(&frame.rot,&frame.quat,(Vector3*)pts.At(1))); *(__m128*)pts.At(1) = *(__m128*)&tmp;
                *(__m128*)&tmp = _mm_add_ps(*(__m128*)Quaternion::RotateVector(&frame.rot,&frame.quat,(Vector3*)pts.At(2)),*(__m128*)position); *(__m128*)pts.At(2) = *(__m128*)&tmp;
                *(__m128*)&tmp = _mm_add_ps(*(__m128*)position,*(__m128*)Quaternion::RotateVector(&frame.rot,&frame.quat,(Vector3*)pts.At(3))); *(__m128*)pts.At(3) = *(__m128*)&tmp;
                return Geometry::PointInPolygon2D(point,&pts);
            }
        }
    }
    return false;
}
