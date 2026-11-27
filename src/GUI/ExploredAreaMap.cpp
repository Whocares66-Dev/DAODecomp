#include "ExploredAreaMap.h"
#include "CCObject.h"
#include "CClientExoApp.h"
#include "Eclipse/IGraphicsInternal.h"
#include "MinimapRenderOperation.h"
#include <string.h>

extern Eclipse::IGraphicsInternal* g_graphics;

// FUNCTION: 0x007C9580
void ExploredAreaMap::Init(float p1, float p2, float p3, float p4)
{
    left = p1;
    bottom = p4;
    lastCellX = -1;
    lastCellY = -1;
    right = p3;
    top = p2;
    width = (int)((p3 - p1) / 6.0);
    height = (int)((p2 - p4) / 6.0);
    bitsSize = (width * height) / 8 + 1;
    if (bits != 0) {
        delete[] bits;
        bits = 0;
    }
    bits = new unsigned char[bitsSize];
    memset(bits, 0, bitsSize);
}

// FUNCTION: 0x007C9620
void ExploredAreaMap::SetBits(void* data, unsigned int size)
{
    if ((int)size == bitsSize) {
        memcpy(bits, data, size);
    }
}

// FUNCTION: 0x007C9640
void ExploredAreaMap::OrBits(void* data, unsigned int size)
{
    if (size == bitsSize) {
        int i = 0;
        if ((int)size > 0) {
            do {
                bits[i] = bits[i] | *(unsigned char*)((int)data + i);
                i = i + 1;
            } while (i < (int)size);
        }
    }
}

// FUNCTION: 0x007C9680
void* ExploredAreaMap::GetBits(unsigned int* outSize)
{
    *outSize = bitsSize;
    return bits;
}

// FUNCTION: 0x007C9690
int ExploredAreaMap::IsCellInGrid(const int* cell)
{
    if (cell[0] >= 0 && cell[1] >= 0 && cell[0] < width && cell[1] < height) {
        return 1;
    }
    return 0;
}

// FUNCTION: 0x007C96C0
void ExploredAreaMap::CellToBit(const int* cell, int* outByte, int* outBit)
{
    int v = cell[1] * width + cell[0];
    *outByte = v / 8;
    *outBit = v % 8;
}

// FUNCTION: 0x007C9700
void ExploredAreaMap::CellToClip(const int* cell, float* clip)
{
    clip[0] = (float)cell[0] / (float)width;
    clip[1] = (float)cell[1] / (float)height;
    clip[0] = clip[0] * 2.0 - 1.0;
    clip[1] = clip[1] * 2.0 - 1.0;
}

// FUNCTION: 0x007C9800
void ExploredAreaMap::CellToWorld(const int* cell, float* outXY)
{
    float y = (float)cell[1] / (float)height;
    float x = (float)cell[0] / (float)width;
    outXY[0] = (right - left) * x + left;
    outXY[1] = (top - bottom) * y + bottom;
}

// FUNCTION: 0x007C9940
ExploredAreaMap::~ExploredAreaMap()
{
    // Both operations have IGameRenderOperation at offset zero.
    g_graphics->RemoveEndFrameTask(renderOperation);
    g_graphics->RemoveEndFrameTask(reinterpret_cast<IGameRenderOperation*>(refreshOperation));
    if (renderOperation != 0) {
        delete renderOperation;
        renderOperation = 0;
    }
    if (refreshOperation != 0) {
        delete reinterpret_cast<IGameRenderOperation*>(refreshOperation);
        refreshOperation = 0;
    }
    if (bits != 0) {
        delete[] bits;
        bits = 0;
    }
    if (s_current == this) {
        s_current = 0;
    }
}

// FUNCTION: 0x007C99C0
void ExploredAreaMap::MarkCell(const int* cell)
{
    int byteIndex;
    int bitIndex;
    if (static_cast<unsigned char>(IsCellInGrid(cell))) {
        CellToBit(cell, &byteIndex, &bitIndex);
        bits[byteIndex] |= (unsigned char)(1 << bitIndex);
    }
}

// FUNCTION: 0x007C9A00
bool ExploredAreaMap::IsCellExplored(const int* cell)
{
    bool explored = false;
    int byteIndex;
    int bitIndex;
    if (static_cast<unsigned char>(IsCellInGrid(cell))) {
        CellToBit(cell, &byteIndex, &bitIndex);
        explored = (bits[byteIndex] & (unsigned char)(1 << bitIndex)) != 0;
    }
    return explored;
}

// FUNCTION: 0x007C9BF0
void ExploredAreaMap::UpdateMapNoteVisible(unsigned int objectId)
{
    CCObject* obj = g_clientExoApp->GetObjectById(objectId);
    if (obj != 0) {
        unsigned char vis = !NoExploredCellNear(&obj->position.x);
        obj->SetMapNoteVisible(vis);
    }
}

// FUNCTION: 0x007C9D20
void ExploredAreaMap::MarkPosition(const float* position)
{
    int cell[2];
    cell[0] = 0;
    cell[1] = 0;
    WorldToCell(position, cell);
    if (cell[0] != lastCellX || cell[1] != lastCellY) {
        lastCellY = cell[1];
        lastCellX = cell[0];
        MarkCell(cell);
    }
}

// FUNCTION: 0x007C9DE0
void ExploredAreaMap::MakeCurrent()
{
    s_current = this;
    lastCellX = -1;
    lastCellY = -1;
    RequestMaskRepaint();
}

// FUNCTION: 0x007C9E00
void ExploredAreaMap::SetAllExplored(unsigned char explored)
{
    memset(bits, explored ? 0xff : 0, bitsSize);
    RequestMaskRepaint();
}
