#include <xmmintrin.h>

namespace Math {
struct __declspec(align(16)) Vector4f {
    float x, y, z, w;
};
}

struct Vector3 {
    float x, y, z;
};

namespace Pathfinding {
struct MapAbstraction;

struct Grid {
    Vector3 base;                       // +0x00
    char pad0[0x10 - sizeof(Vector3)];
    Math::Vector4f normal;              // +0x10
    int columns;                        // +0x20
    int rows;                           // +0x24
    int lightSubsetColumns;             // +0x28
    int lightSubsetRows;                // +0x2C
    float cellSize;                     // +0x30
    float clearance;                    // +0x34
    float cellPadding;                  // +0x38
    unsigned char* cells;               // +0x3C
    short* heights;                     // +0x40
    unsigned char* soundData;           // +0x44
    unsigned char* lightSubsets8;       // +0x48
    unsigned short* lightSubsets16;     // +0x4C
    int lightSubsetShift;               // +0x50
    MapAbstraction* abstraction;        // +0x54
    bool ownsArrays;                    // +0x58
    bool unk59;                         // +0x59

    static float s_defaultCellSize;

    Grid();
};
}

float Pathfinding::Grid::s_defaultCellSize = 0.75f;

// FUNCTION: 0x00A48F00
Pathfinding::Grid::Grid()
{
    Math::Vector4f tmp;
    *(volatile float*)&tmp.w = 0.0f;
    float zero = tmp.w;
    _mm_load_ps((float*)&tmp);
    this->base.x = zero;
    this->base.y = zero;
    this->base.z = zero;
    this->normal.x = zero;
    this->normal.y = zero;
    this->normal.z = zero;
    volatile int* __restrict pc = &columns;
    *pc = 0;
    this->cellSize = s_defaultCellSize;
    this->rows = 0;
    this->clearance = 1.0f;
    this->cells = 0;
    this->heights = 0;
    this->cellPadding = 0.25f;
    this->soundData = 0;
    this->lightSubsets8 = 0;
    this->lightSubsets16 = 0;
    this->abstraction = 0;
    this->ownsArrays = false;
    this->unk59 = true;
}
