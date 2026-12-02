#include "MinimapRefreshOperation.h"

__declspec(align(16)) struct MinimapClipVec
{
    float x;
    float y;
    float z;
    float w;
};

inline __declspec(noinline) int ExploredAreaMap::IsCellInGrid(const int *cell)
{
    if (cell[0] >= 0 && cell[1] >= 0 && cell[0] < width && cell[1] < height)
    {
        return 1;
    }
    return 0;
}

inline __declspec(noinline) void ExploredAreaMap::CellToBit(const int *cell, int *outByte, int *outBit)
{
    int v = cell[1] * width + cell[0];
    *outByte = v / 8;
    *outBit = v % 8;
}

void ExploredAreaMap::CellToClip(const int *cell, float *clip)
{
    clip[0] = (float)cell[0] / (float)width;
    clip[1] = (float)cell[1] / (float)height;
    clip[0] = clip[0] * 2.0 - 1.0;
    clip[1] = clip[1] * 2.0 - 1.0;
}

inline __declspec(noinline) bool ExploredAreaMap::IsCellExplored(const int *cell)
{
    bool explored = false;
    int byteIndex;
    int bitIndex;
    if (IsCellInGrid(cell))
    {
        CellToBit(cell, &byteIndex, &bitIndex);
        explored = (bits[byteIndex] & (unsigned char)(1 << bitIndex)) != 0;
    }
    return explored;
}

// From src/GUI/0x007C9C60_MinimapRefreshOperation_Execute.cpp
// FUNCTION: 0x007C9C60
void MinimapRefreshOperation::Execute()
{
    int cell[2];
    MinimapClipVec clip;

    guiMap->SetBrushScale(brushScale);
    guiMap->BeginMaskRender(true);
    clip.x = 0.0f;
    clip.y = 0.0f;
    clip.z = 0.0f;
    cell[1] = 0;
    for (cell[0] = 0; cell[0] < exploredMap->width; ++cell[0])
    {
        for (cell[1] = 0; cell[1] < exploredMap->height; ++cell[1])
        {
            ExploredAreaMap *map = exploredMap;
            if (map->IsCellExplored(cell))
            {
                map->CellToClip(cell, (float *)&clip);
                guiMap->StampBrush((float *)&clip);
            }
        }
    }
    guiMap->EndMaskRender();
    pending = 0;
}

// From src/GUI/0x007C9DD0_MinimapRefreshOperation_Restore.cpp
// FUNCTION: 0x007C9DD0
void MinimapRefreshOperation::Restore()
{
    if (exploredMap != 0)
    {
        exploredMap->RequestMaskRepaint();
        return;
    }
}

MinimapRefreshOperation *CreateMinimapRefreshOperationForVtable()
{
    return new MinimapRefreshOperation;
}

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
void MinimapRenderOperation::Restore()
{

}
