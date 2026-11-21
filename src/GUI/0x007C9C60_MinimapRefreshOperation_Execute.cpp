// Candidate for 0x007C9C60 MinimapRefreshOperation::Execute.

namespace GUI { class GUIMap {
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
    virtual void Execute();
    virtual void Restore();
    float brushScale;
    ExploredAreaMap* exploredMap;
};

__declspec(align(16)) struct Vec4f {
    float x;
    float y;
    float z;
    float w;
};

int ExploredAreaMap::IsCellInGrid(const int* cell)
{
    if (cell[0] >= 0 && cell[1] >= 0 && cell[0] < width && cell[1] < height) {
        return 1;
    }
    return 0;
}

void ExploredAreaMap::CellToBit(const int* cell, int* outByte, int* outBit)
{
    int v = cell[1] * width + cell[0];
    *outByte = v / 8;
    *outBit = v % 8;
}

void ExploredAreaMap::CellToClip(const int* cell, float* clip)
{
    clip[0] = (float)cell[0] / (float)width;
    clip[1] = (float)cell[1] / (float)height;
    clip[0] = clip[0] * 2.0 - 1.0;
    clip[1] = clip[1] * 2.0 - 1.0;
}

bool ExploredAreaMap::IsCellExplored(const int* cell)
{
    bool explored = false;
    int byteIndex;
    int bitIndex;
    if (IsCellInGrid(cell)) {
        CellToBit(cell, &byteIndex, &bitIndex);
        explored = (bits[byteIndex] & (unsigned char)(1 << bitIndex)) != 0;
    }
    return explored;
}

// FUNCTION: 0x007C9C60
void MinimapRefreshOperation::Execute()
{
    int cell[2];
    Vec4f clip;

    guiMap->SetBrushScale(brushScale);
    guiMap->BeginMaskRender(true);
    clip.x = 0.0f;
    clip.y = 0.0f;
    clip.z = 0.0f;
    cell[1] = 0;
    for (cell[0] = 0; cell[0] < exploredMap->width; ++cell[0]) {
        for (cell[1] = 0; cell[1] < exploredMap->height; ++cell[1]) {
            ExploredAreaMap* map = exploredMap;
            if (map->IsCellExplored(cell)) {
                map->CellToClip(cell, (float*)&clip);
                guiMap->StampBrush((float*)&clip);
            }
        }
    }
    guiMap->EndMaskRender();
    pending = 0;
}
