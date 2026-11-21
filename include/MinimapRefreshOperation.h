#pragma once

namespace GUI {
class GUIMap {
public:
    void SetBrushScale(float scale);
    void BeginMaskRender(bool clear);
    void StampBrush(float* pos);
    void EndMaskRender();
};
}

class ExploredAreaMap {
public:
    char pad0[0x10];
    unsigned char* bits;
    int bitsSize;
    int IsCellInGrid(const int* cell);
    void CellToBit(const int* cell, int* outByte, int* outBit);
    int width;
    int height;
    bool IsCellExplored(const int* cell);
    void CellToClip(const int* cell, float* clip);
    void RequestMaskRepaint();
};

class IGameRenderOperation {
public:
    virtual ~IGameRenderOperation();
    virtual void Execute() = 0;
    virtual void Restore() = 0;
};

class MinimapRenderOperation : public IGameRenderOperation {
public:
    virtual void Execute();
    virtual void Restore();
    unsigned char pending;
    char pad1[0x20 - 0x5];
    GUI::GUIMap* guiMap;
    char pad2[0x30 - 0x24];
};

class MinimapRefreshOperation : public MinimapRenderOperation {
public:
    virtual void Execute();  // override slot 1, matched, 0x007C9C60
    virtual void Restore();  // override slot 2, matched, 0x007C9DD0
    float brushScale;  // +0x30 own, 4 files
    ExploredAreaMap* exploredMap;  // +0x34 own, 4 files
    char pad_0038[0x8];  // +0x38 to the end, unproven
};

