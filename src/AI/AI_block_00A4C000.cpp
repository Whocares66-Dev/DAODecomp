#include <math.h>

namespace Pathfinding {
int __stdcall IsFartherThan2D(float* a, float* b, float r);
}

namespace Pathfinding {
float __stdcall OctileDistance2D(float* a, float* b);
}

namespace Pathfinding {

struct SearchState {
    int pad0[0x1d];
    int begin;
    int end;
    char pad1[16];
    char done;
};

struct PathSearch {
    char pad0[1];
    char flag1;
    char pad1[0x2e];
    int unk30;
    int pad2[2];
    int unk3C;
};

class Pathfinder {
public:
    static bool __stdcall IsSmoothingDone(PathSearch* pathSearch, SearchState** pathSearchHolder);
};

}

__forceinline int SmoothingCount(Pathfinding::SearchState* st) {
    int begin = st->begin;
    int n = begin;
    if (begin != 0) {
        n = (st->end - begin) / 12;
    }
    return n - 1;
}

namespace Pathfinding {
class MapAbstractionBuilder {
public:
    char pad0[0x30];
    int unk30;
    unsigned char EncodeEdgeByte(int* record);
};
}

using namespace Pathfinding;

// From src/AI/0x00A4C020_Pathfinding_IsFartherThan2D.cpp
// FUNCTION: 0x00A4C020
int __stdcall Pathfinding::IsFartherThan2D(float* a, float* b, float r)
{
    float dx = fabsf(a[0] - b[0]);
    float dy = fabsf(a[1] - b[1]);
    if (dx * dx + dy * dy > r * r)
        return 1;
    return 0;
}

// From src/AI/0x00A4C090_Pathfinding_OctileDistance2D.cpp
// FUNCTION: 0x00A4C090
float __stdcall Pathfinding::OctileDistance2D(float* a, float* b)
{
    static unsigned s_guard;
    static float s_sqrt2;
    if ((s_guard & 1) == 0) {
        s_guard |= 1;
        volatile float t = (float)sqrt(2.0);
        s_sqrt2 = t;
    }
    float dx = fabs(a[0] - b[0]);
    float dy = fabs(a[1] - b[1]);
    if (dx > dy)
        return (dx - dy) + dy * s_sqrt2;
    return (dy - dx) + s_sqrt2 * dx;
}

// From src/AI/0x00A4C4A0_Pathfinding_Pathfinder_IsSmoothingDone.cpp
// FUNCTION: 0x00A4C4A0
bool __stdcall Pathfinding::Pathfinder::IsSmoothingDone(PathSearch* pathSearch, SearchState** pathSearchHolder) {
    if (pathSearch->flag1 != 0) {
        SearchState* st = *pathSearchHolder;
        if (st->done == 0) {
            int n = *(volatile int*)&st->begin;
            if (n == 0) n = 0; else n = (st->end - n) / 12;
            if (pathSearch->unk30 >= n - 1) {
                n = *(volatile int*)&st->begin;
                if (n == 0) n = 0; else n = (st->end - n) / 12;
                if (pathSearch->unk3C >= n - 1) {
                    return true;
                }
            }
        } else {
            return true;
        }
    }
    return false;
}

// From src/AI/0x00A4E420_Pathfinding_MapAbstractionBuilder_EncodeEdgeByte.cpp
// FUNCTION: 0x00A4E420
unsigned char MapAbstractionBuilder::EncodeEdgeByte(int* record)
{
    int d = record[0] - record[2];
    if (d == 1)
        return (unsigned char)(record[3] | 0x60);
    if (d == -1)
        return (unsigned char)(record[3] | 0x20);
    if (d == unk30)
        return (unsigned char)record[3];
    if (d == -unk30)
        return (unsigned char)(record[3] | 0x40);
    if (d == unk30 + 1)
        return (unsigned char)(record[3] | 0xe0);
    if (d == unk30 - 1)
        return (unsigned char)(record[3] | 0x80);
    if (d == 1 - unk30)
        return (unsigned char)(record[3] | 0xc0);
    if (d == -1 - unk30)
        return (unsigned char)(record[3] | 0xa0);
    return 0;
}
