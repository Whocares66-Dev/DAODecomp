#pragma once

#include "MinimapRenderOperation.h"

class MinimapRefreshOperation;

class ExploredAreaMap {
public:
    union {
        char pad0[0x10];
        struct { float left, bottom, right, top; };
    };
    unsigned char* bits;
    int bitsSize;
    int IsCellInGrid(const int* cell);
    void MakeCurrent();  // 0x007C9DE0 (CCArea::SetCurrent 0x006881A4: no arguments, ecx = the map)
    void MarkPosition(const float* position);  // 0x007C9D20 (CCArea::SetCurrent 0x006881C4: the creature's position pushed)
    void CellToBit(const int* cell, int* outByte, int* outBit);
    int width;
    int height;
    volatile int lastCellX;
    int lastCellY;
    MinimapRenderOperation* renderOperation;
    MinimapRefreshOperation* refreshOperation;
    ExploredAreaMap();
    bool IsCellExplored(const int* cell);
    void CellToClip(const int* cell, float* clip);
    void RequestMaskRepaint();
};

class MinimapRefreshOperation : public MinimapRenderOperation {
public:
    virtual void Execute();  // override slot 1, matched, 0x007C9C60
    virtual void Restore();  // override slot 2, matched, 0x007C9DD0
    float brushScale;  // +0x30 own, 4 files
    ExploredAreaMap* exploredMap;  // +0x34 own, 4 files
    char pad_0038[0x8];  // +0x38 to the end, unproven
    MinimapRefreshOperation() : exploredMap(0) {}
};

