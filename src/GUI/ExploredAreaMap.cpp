// The original translation unit of the object 0x007C9580..0x007C9F50 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GamePCH.h"
#include "ExploredAreaMap.h"
#include "Math/Vector3f.h"
#include "Math/Vector4f.h"
#include "CClientExoApp.h"
#include "Eclipse/IGraphicsInternal.h"
#include "MinimapRefreshOperation.h"
#include "Journal.h"
#include "MapNoteList.h"
#include "GUI/GUIMap.h"
#include "GUI/GUISystem.h"
#include "Game/ScriptConstants.h"
#include "GUI/GUIMain.h"

#pragma intrinsic(_ReadWriteBarrier)

extern Eclipse::IGraphicsInternal *g_graphics;
extern CClientOptions *g_ClientOptions;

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
    if (bits != 0)
    {
        delete[] bits;
        bits = 0;
    }
    bits = new unsigned char[bitsSize];
    memset(bits, 0, bitsSize);
}

// FUNCTION: 0x007C9620
void ExploredAreaMap::SetBits(const unsigned char *data, unsigned int size)
{
    if ((int)size == bitsSize)
    {
        memcpy(bits, data, size);
    }
}

// FUNCTION: 0x007C9640
void ExploredAreaMap::OrBits(const unsigned char *data, unsigned int size)
{
    if (size == bitsSize)
    {
        int i = 0;
        if ((int)size > 0)
        {
            do
            {
                bits[i] = bits[i] | data[i];
                i = i + 1;
            } while (i < (int)size);
        }
    }
}

// FUNCTION: 0x007C9680
unsigned char *ExploredAreaMap::GetBits(unsigned int *outSize)
{
    *outSize = bitsSize;
    return bits;
}

// FUNCTION: 0x007C9690
int ExploredAreaMap::IsCellInGrid(const int *cell)
{
    if (cell[0] >= 0 && cell[1] >= 0 && cell[0] < width && cell[1] < height)
    {
        return 1;
    }
    return 0;
}

// FUNCTION: 0x007C96C0
void ExploredAreaMap::CellToBit(const int *cell, int *outByte, int *outBit)
{
    int v = cell[1] * width + cell[0];
    *outByte = v / 8;
    *outBit = v % 8;
}

// FUNCTION: 0x007C9700
void ExploredAreaMap::CellToClip(const int *cell, Vector3f &clip)
{
    clip.x = (float)cell[0] / (float)width;
    clip.y = (float)cell[1] / (float)height;
    clip.x = clip.x * 2.0 - 1.0;
    clip.y = clip.y * 2.0 - 1.0;
}

#define DMAX(a, b) (((a) > (b)) ? (a) : (b))
#define DMIN(a, b) (((a) < (b)) ? (a) : (b))

// FUNCTION: 0x007C9740
void ExploredAreaMap::WorldToCell(const float *worldXY, int *cell)
{
    float fx = (worldXY[0] - left) / (right - left);
    float fy = (worldXY[1] - bottom) / (top - bottom);
    cell[0] = DMIN(DMAX((int)((float)width * fx + 0.5), 0), width);
    cell[1] = DMIN(DMAX((int)((float)height * fy + 0.5), 0), height);
}
#undef DMAX
#undef DMIN

// FUNCTION: 0x007C9800
void ExploredAreaMap::CellToWorld(const int *cell, Vector3f &out)
{
    float y = (float)cell[1] / (float)height;
    float x = (float)cell[0] / (float)width;
    out.x = (right - left) * x + left;
    out.y = (top - bottom) * y + bottom;
}

// From src/GUI/0x007C9840_MinimapRenderOperation_Execute.cpp
// FUNCTION: 0x007C9840
void MinimapRenderOperation::Execute()
{
    if (this->guiMap != 0)
    {
        guiMap->BeginMaskRender(false);
        guiMap->StampBrush(clipPosition);
        guiMap->EndMaskRender();
    }
    this->pending = 0;
}

// FUNCTION: 0x007C9890
ExploredAreaMap::ExploredAreaMap()
{
    left = 0.0f;
    _ReadWriteBarrier();
    bottom = 0.0f;
    bits = 0;
    _ReadWriteBarrier();
    right = 0.0f;
    bitsSize = 0;
    _ReadWriteBarrier();
    top = 0.0f;
    width = 0;
    height = 0;
    _ReadWriteBarrier();
    lastCellX = 0;
    lastCellY = 0;
    renderOperation = new MinimapRenderOperation;
    refreshOperation = new MinimapRefreshOperation;
    g_graphics->AddEndFrameTask(refreshOperation);
    g_graphics->AddEndFrameTask(renderOperation);
}

// FUNCTION: 0x007C9940
ExploredAreaMap::~ExploredAreaMap()
{
    g_graphics->RemoveEndFrameTask(renderOperation);
    g_graphics->RemoveEndFrameTask(refreshOperation);
    if (renderOperation != 0)
    {
        delete renderOperation;
        renderOperation = 0;
    }
    if (refreshOperation != 0)
    {
        delete refreshOperation;
        refreshOperation = 0;
    }
    if (bits != 0)
    {
        delete[] bits;
        bits = 0;
    }
    if (s_current == this)
    {
        s_current = 0;
    }
}

// FUNCTION: 0x007C99C0
void ExploredAreaMap::MarkCell(const int *cell)
{
    int byteIndex;
    int bitIndex;
    if (static_cast<unsigned char>(IsCellInGrid(cell)))
    {
        CellToBit(cell, &byteIndex, &bitIndex);
        bits[byteIndex] |= (unsigned char)(1 << bitIndex);
    }
}

// FUNCTION: 0x007C9A00
bool ExploredAreaMap::IsCellExplored(const int *cell)
{
    bool explored = false;
    int byteIndex;
    int bitIndex;
    if (static_cast<unsigned char>(IsCellInGrid(cell)))
    {
        CellToBit(cell, &byteIndex, &bitIndex);
        explored = (bits[byteIndex] & (unsigned char)(1 << bitIndex)) != 0;
    }
    return explored;
}

// FUNCTION: 0x007C9A50
bool ExploredAreaMap::NoExploredCellNear(const Math::Vector4f &position)
{
    Vector3f low, high;
    low.x = position.x - s_noExploredCellRadius;
    low.y = position.y - s_noExploredCellRadius;
    bool noneExplored = true;
    int maxCell[2], minCell[2], cell[2];
    minCell[0] = 0;
    minCell[1] = 0;
    maxCell[0] = 0;
    maxCell[1] = 0;
    cell[1] = 0;
    high.x = position.x + s_noExploredCellRadius;
    high.y = s_noExploredCellRadius + position.y;

    WorldToCell(&low.x, minCell);
    WorldToCell(&high.x, maxCell);
    if (minCell[0] < 0)
        minCell[0] = 0;
    if (minCell[1] < 0)
        minCell[1] = 0;
    if (maxCell[0] >= width)
        maxCell[0] = width - 1;
    if (maxCell[1] >= height)
        maxCell[1] = height - 1;

    // Reuse the bound vectors for the cell center and its offset from position.
    low.x = 0.0f;
    low.y = 0.0f;
    low.z = 0.0f;
    for (cell[0] = minCell[0]; cell[0] <= maxCell[0]; ++cell[0])
    {
        for (cell[1] = minCell[1]; cell[1] <= maxCell[1]; ++cell[1])
        {
            if (IsCellExplored(cell))
            {
                CellToWorld(cell, low);
                high.simd = _mm_sub_ps(low.simd, position.v);
                float z = 0.0f;
                float distanceSquared = high.y * high.y + high.x * high.x + z * z;
                float radiusSquared = s_noExploredCellRadius * s_noExploredCellRadius;
                if (distanceSquared < radiusSquared)
                    noneExplored = false;
            }
        }
    }
    return noneExplored;
}

// FUNCTION: 0x007C9BF0
void ExploredAreaMap::UpdateMapNoteVisible(unsigned int objectId)
{
    CCObject *obj = g_clientExoApp->GetObjectById(objectId);
    if (obj != 0)
    {
        bool visible = !NoExploredCellNear(obj->position);
        obj->SetMapNoteVisible(visible);
    }
}

// FUNCTION: 0x007C9C40
GUI::GUIMap *GetFullMapScene(void)
{
    return static_cast<GUI::GUIMap *>(g_clientExoApp->guiSystem->Scene(ScriptConst::GUI_MAP));
}

// FUNCTION: 0x007C9C60
void MinimapRefreshOperation::Execute()
{
    int cell[2];

    guiMap->SetBrushScale(brushScale);
    guiMap->BeginMaskRender(true);
    Vector3f clip;
    cell[1] = 0;
    for (cell[0] = 0; cell[0] < exploredMap->width; ++cell[0])
    {
        for (cell[1] = 0; cell[1] < exploredMap->height; ++cell[1])
        {
            ExploredAreaMap *map = exploredMap;
            if (map->IsCellExplored(cell))
            {
                map->CellToClip(cell, clip);
                guiMap->StampBrush(clip);
            }
        }
    }
    guiMap->EndMaskRender();
    pending = 0;
}

// FUNCTION: 0x007C9D20
void ExploredAreaMap::MarkPosition(const float *position)
{
    int cell[2];
    cell[0] = 0;
    cell[1] = 0;
    WorldToCell(position, cell);
    if (cell[0] != lastCellX || cell[1] != lastCellY)
    {
        lastCellY = cell[1];
        lastCellX = cell[0];
        MarkCell(cell);
    }
}

// FUNCTION: 0x007C9D70
void ExploredAreaMap::RequestMaskRepaint()
{
    if (s_current == this)
    {
        GUI::GUIMap *scene = GetFullMapScene();
        if (scene != 0)
        {
            float brush = (float)((s_exploreRadius / (right - left)) * 2.0 * 2.0 * 1.25);
            refreshOperation->guiMap = scene;
            refreshOperation->exploredMap = this;
            refreshOperation->brushScale = brush;
            refreshOperation->pending = 1;
        }
    }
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

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
void MinimapRenderOperation::Restore()
{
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

// FUNCTION: 0x007C9E30
void ExploredAreaMap::UpdateMapNoteVisibility()
{
    ExploredAreaMap *savedThis = this;
    ECBase::ECDynArray<CCWayPoint *> *v = MapNoteList::GetMapNotes()->GetValueAddress();
    for (unsigned int i = 0; i < v->size(); ++i)
    {
        unsigned int id = (*v)[i]->CGameObject_data.Get();
        UpdateMapNoteVisible(id);
    }
    Journal *__restrict journal = g_clientExoApp->GetJournal();
    if (journal != 0)
    {
        int giverCount = journal->GetPlotGiverCount();
        unsigned int i = 0;
        for (; (int)i < giverCount; ++i)
        {
            unsigned int objectId = journal->GetPlotGiverId(i);
            UpdateMapNoteVisible(objectId);
        }
        bool useObj = g_ClientOptions->plotAssist.Get() > 1;
        int destCount = journal->GetPlotDestinationCount();
        for (int k = 0; k < destCount; ++k)
        {
            if (useObj)
            {
                CClientExoApp *app = g_clientExoApp;
                unsigned int id = journal->GetPlotDestinationObjectId(k);
                CCObject *o = app->GetObjectById(id);
                if (o != 0)
                {
                    o->SetMapNoteVisible(1);
                }
            }
            else
            {
                unsigned int id = journal->GetPlotDestinationObjectId(k);
                savedThis->UpdateMapNoteVisible(id);
            }
        }
    }
}

ExploredAreaMap *ExploredAreaMap::s_current;

float ExploredAreaMap::s_exploreRadius = GUI::GUIMain::s_defaultMinimapDistance;

float ExploredAreaMap::s_noExploredCellRadius = (float)(ExploredAreaMap::s_exploreRadius * (double)0.95f);
