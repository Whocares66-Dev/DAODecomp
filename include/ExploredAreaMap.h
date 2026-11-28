#pragma once
#include <stddef.h>

class MinimapRenderOperation;
class MinimapRefreshOperation;

// ExploredAreaMap: fog-of-war bitmap for the current area's minimap (CCArea
// +0x4F8). Size 0x30 (CCArea::Load 0x0068B9DD pushes 0x30 before operator new;
// structs.csv). No virtual functions.
class ExploredAreaMap
{
  public:
    ExploredAreaMap();                                                                // 0x007C9890
    ~ExploredAreaMap();                                                               // 0x007C9940
    void Init(float p1, float p2, float p3, float p4);                                // 0x007C9580
    void SetBits(void *data, unsigned int size);                                      // 0x007C9620
    void OrBits(void *data, unsigned int size);                                       // 0x007C9640
    void *GetBits(unsigned int *outSize);                                             // 0x007C9680
    int IsCellInGrid(const int *cell);                                                // 0x007C9690
    void CellToBit(const int *cell, int *outByte, int *outBit);                       // 0x007C96C0
    void CellToClip(const int *cell, float *clip);                                    // 0x007C9700
    __declspec(noalias) void WorldToCell(const float *worldXY, int *__restrict cell); // 0x007C9740
    void CellToWorld(const int *cell, float *outXY);                                  // 0x007C9800
    void MarkCell(const int *cell);                                                   // 0x007C99C0
    bool IsCellExplored(const int *cell);                                             // 0x007C9A00
    bool NoExploredCellNear(const float *position);                                   // 0x007C9A50
    void UpdateMapNoteVisible(unsigned int objectId);                                 // 0x007C9BF0
    void MarkPosition(const float *position);                                         // 0x007C9D20
    void RequestMaskRepaint();                                                        // 0x007C9D70
    void MakeCurrent();                                                               // 0x007C9DE0
    void SetAllExplored(unsigned char explored);                                      // 0x007C9E00
    void UpdateMapNoteVisibility();                                                   // 0x007C9E30

    static ExploredAreaMap *s_current;   // 0x00C38DEC
    static float s_noExploredCellRadius; // 0x00C38DF4
    static float s_exploreRadius;        // 0x00C38DF0

    float left;                                // +0x00
    float bottom;                              // +0x04
    float right;                               // +0x08
    float top;                                 // +0x0C
    unsigned char *bits;                       // +0x10
    int bitsSize;                              // +0x14
    int width;                                 // +0x18
    int height;                                // +0x1C
    int lastCellX;                             // +0x20
    int lastCellY;                             // +0x24
    MinimapRenderOperation *renderOperation;   // +0x28
    MinimapRefreshOperation *refreshOperation; // +0x2C
};

typedef char ExploredAreaMap_size[sizeof(ExploredAreaMap) == 0x30 ? 1 : -1];
