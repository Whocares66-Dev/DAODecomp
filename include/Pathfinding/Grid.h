#pragma once
#include <stddef.h>
#include "Math/Vector4f.h"

class CCArea;
namespace Graphics
{
class ISceneInstance;
}

namespace Pathfinding
{
class MapAbstraction;

// The pathfinding cell grid of an area: sizeof 0x60 (structs.csv), constructor
// 0x00A48F00.
class Grid
{
  public:
    Grid();                                        // 0x00A48F00
    ~Grid();                                       // 0x00A49800
    void AddPlaceableCounter(int row, int column); // 0x00A490B0
    void AddRingCounter(int row, int column);      // 0x00A491A0
    bool CanStep(unsigned fromRow, unsigned fromColumn, unsigned toRow,
                 unsigned toColumn);                                 // 0x00A455C0
    int CanStepCoarse(int row1, int column1, int row2, int column2); // 0x00A49BF0
    bool CanStepOnto(unsigned row, unsigned column);                 // 0x00A455A0
    float *CellCentreXY(float *out, int row, int column);            // 0x00A493B0
    int CellCounter(int row, int column);                            // 0x00A49160
    float CellHeight(int row, int column);                           // 0x00A492D0
    float CellHeightDifference(int row1, int column1, int row2,
                               int column2);     // 0x00A49320
    unsigned char CellKind(int row, int column); // 0x00A49070
    float *CellPosition(float *out, int row, int column, bool useTrace,
                        Graphics::ISceneInstance *scene);                // 0x00A49B70
    int CellRingCounter(int row, int col);            // 0x00A49240
    unsigned char CellSoundData(int row, int column); // 0x00A49290
    int ColumnOfPoint(const float *point);                  // 0x00A49440
    bool FindSubsetShift(unsigned int count, int rows, int columns,
                         int *outShift);     // 0x00A48FB0
    int GetLightSubset(int row, int column); // 0x00A49010
    bool HasOpenCellInBox(Math::Vector4f *boxMin, Math::Vector4f *boxMax, float margin,
                          float heightTolerance);     // 0x00A49590
    bool IsWalkableCell(int row, int column);         // 0x00A49C50
    void RemovePlaceableCounter(int row, int column); // 0x00A49110
    void RemoveRingCounter(int row, int column);      // 0x00A491F0
    int RowOfPoint(const float *point);                     // 0x00A49410
    void SetAbstraction(MapAbstraction *mapAbstraction);       // 0x00A497C0
    void SetArrays(unsigned char *cells, short *heights, unsigned char *soundData, unsigned char *lightSubsets8,
                   unsigned short *lightSubsets16,
                   unsigned int lightCount);                   // 0x00A49470
    void SetCellKind(int row, int column, unsigned char kind); // 0x00A49550
    void SetNormal(Math::Vector4f *normal);                    // 0x00A48F70

    bool TraceGround(float *position, Graphics::ISceneInstance *scene, unsigned char * flags); // 0x00A49890

    static const float s_defaultCellSize; // 0x00B59310
    static float s_infinityClear;         // 0x00C4C0C0, +infinity copied by the startup
                                          // initialiser 0x00AD48A0

    float originX; // +0x0
    float originY; // +0x4
    float baseZ;   // +0x8
    char pad_000C[0x4];
    Math::Vector4f normal;          // +0x10
    int columns;                    // +0x20
    int rows;                       // +0x24
    int lightSubsetColumns;         // +0x28
    int lightSubsetRows;            // +0x2C
    float cellSize;                 // +0x30
    float clearance;                // +0x34
    float cellPadding;              // +0x38
    unsigned char *cells;           // +0x3C
    short *heights;                 // +0x40
    unsigned char *soundData;       // +0x44
    unsigned char *lightSubsets8;   // +0x48
    unsigned short *lightSubsets16; // +0x4C
    int lightSubsetShift;           // +0x50
    MapAbstraction *abstraction;    // +0x54
    bool ownsArrays;                // +0x58
    bool ownsAbstraction;           // +0x59
    char pad_005A[0x6];
};
typedef char chk_Grid_size[sizeof(Grid) == 0x60 ? 1 : -1];
typedef char chk_Grid_normal[offsetof(Grid, normal) == 0x10 ? 1 : -1];
typedef char chk_Grid_columns[offsetof(Grid, columns) == 0x20 ? 1 : -1];
typedef char chk_Grid_abstraction[offsetof(Grid, abstraction) == 0x54 ? 1 : -1];
} // namespace Pathfinding
