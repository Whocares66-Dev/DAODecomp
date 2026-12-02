// The original translation unit of the object 0x007C9580..0x007C9F50 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "ExploredAreaMap.h"
#include "CCObject.h"
#include "CClientExoApp.h"
#include "Eclipse/IGraphicsInternal.h"
#include "MinimapRefreshOperation.h"
#include "dao_vc8_intrin.h"
#include <string.h>
#include "CClientOptions.h"
#include "Journal.h"
#include "MapNoteList.h"
#include "CCWayPoint.h"
#include "ECBase/ECDynArray.h"
#pragma intrinsic(_ReadWriteBarrier)

extern Eclipse::IGraphicsInternal *g_graphics;

void *__cdecl GetFullMapScene();

template <> std::vector<CCWayPoint *>::size_type std::vector<CCWayPoint *>::size() const;

extern CClientOptions *g_ClientOptions;

#include "MinimapRenderOperation.h"
#include "SaveGame.h"
#include "Gff4/BlockRef.h"
#include "LocString.h"
#include "CCParty.h"
#include "Eclipse/GroupedInputMappings.h"
#include <windows.h>
#include "ECBase/ECString.h"
#include "C2DASource.h" // verified class header (tools/adopt.py)
#include <wchar.h>
#include <stdarg.h>
#include <xstring>
#include "CRules.h" // verified class header (tools/adopt.py)
#include "GUI/GUISystem.h"
#include "GUI/ScaleformManager.h"
#include "GuiMovie.h"
#include "gfx/GFxPlayer.h"
#include "GUI/HighlightInfo.h"
#include "ECResMan/ResMan.h"
#include "Game/ScriptConstants.h"
#include "Gff4/FieldIds.h"

// From src/GUI/0x004CA960_Crc32.cpp
// Candidate for 0x004CA960 Crc32.

extern unsigned int g_crc32Table[256];

extern GUI::ScaleformManager *g_scaleformManager;

template <> void std::vector<GUI::HighlightInfo *>::_Tidy() throw();

template <> ECBase::ECDynArray<GUI::HighlightInfo *>::ECDynArray(unsigned int);

template <>
ECBase::ECDynArray<GUI::HighlightInfo *> &ECBase::ECDynArray<GUI::HighlightInfo *>::operator=(
    const ECBase::ECDynArray<GUI::HighlightInfo *> &);

namespace CharGen
{
extern wchar_t *s_rimNames[2];

extern unsigned s_rimCount;

void ReleaseRims();

} // namespace CharGen

__declspec(align(16)) struct MinimapClipVec
{
    float x;
    float y;
    float z;
    float w;
};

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
void ExploredAreaMap::SetBits(void *data, unsigned int size)
{
    if ((int)size == bitsSize)
    {
        memcpy(bits, data, size);
    }
}

// FUNCTION: 0x007C9640
void ExploredAreaMap::OrBits(void *data, unsigned int size)
{
    if (size == bitsSize)
    {
        int i = 0;
        if ((int)size > 0)
        {
            do
            {
                bits[i] = bits[i] | *(unsigned char *)((int)data + i);
                i = i + 1;
            } while (i < (int)size);
        }
    }
}

// FUNCTION: 0x007C9680
void *ExploredAreaMap::GetBits(unsigned int *outSize)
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
void ExploredAreaMap::CellToClip(const int *cell, float *clip)
{
    clip[0] = (float)cell[0] / (float)width;
    clip[1] = (float)cell[1] / (float)height;
    clip[0] = clip[0] * 2.0 - 1.0;
    clip[1] = clip[1] * 2.0 - 1.0;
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
void ExploredAreaMap::CellToWorld(const int *cell, float *outXY)
{
    float y = (float)cell[1] / (float)height;
    float x = (float)cell[0] / (float)width;
    outXY[0] = (right - left) * x + left;
    outXY[1] = (top - bottom) * y + bottom;
}

// From src/GUI/0x007C9840_MinimapRenderOperation_Execute.cpp
// FUNCTION: 0x007C9840
void MinimapRenderOperation::Execute()
{
    if (this->guiMap != 0)
    {
        this->guiMap->BeginMaskRender(false);
        this->guiMap->StampBrush(this->unk10);
        this->guiMap->EndMaskRender();
    }
    this->pending = 0;
}

MinimapRenderOperation *CreateMinimapRenderOperationForVtable()
{
    return new MinimapRenderOperation;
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

#include <xmmintrin.h>

// FUNCTION: 0x007C9A50
bool ExploredAreaMap::NoExploredCellNear(const float *position)
{
    __declspec(align(16)) float low[4], high[4];
    low[2] = 0.0f;
    high[2] = 0.0f;
    low[0] = position[0] - s_noExploredCellRadius;
    low[1] = position[1] - s_noExploredCellRadius;
    bool noneExplored = true;
    int maxCell[2], minCell[2], cell[2];
    minCell[0] = 0;
    minCell[1] = 0;
    maxCell[0] = 0;
    maxCell[1] = 0;
    cell[1] = 0;
    high[0] = position[0] + s_noExploredCellRadius;
    high[1] = s_noExploredCellRadius + position[1];

    WorldToCell(low, minCell);
    WorldToCell(high, maxCell);
    if (minCell[0] < 0)
        minCell[0] = 0;
    if (minCell[1] < 0)
        minCell[1] = 0;
    if (maxCell[0] >= width)
        maxCell[0] = width - 1;
    if (maxCell[1] >= height)
        maxCell[1] = height - 1;

    // Reuse the bound vectors for the cell center and its offset from position.
    low[0] = 0.0f;
    low[1] = 0.0f;
    low[2] = 0.0f;
    for (cell[0] = minCell[0]; cell[0] <= maxCell[0]; ++cell[0])
    {
        for (cell[1] = minCell[1]; cell[1] <= maxCell[1]; ++cell[1])
        {
            if (IsCellExplored(cell))
            {
                CellToWorld(cell, low);
                _mm_store_ps(high, _mm_sub_ps(_mm_load_ps(low), _mm_load_ps(position)));
                float z = 0.0f;
                float distanceSquared = high[1] * high[1] + high[0] * high[0] + z * z;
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
        unsigned char vis = !NoExploredCellNear(&obj->position.x);
        obj->SetMapNoteVisible(vis);
    }
}

// From src/GUI/0x0051C580_Gui_Get2DACellAsString.cpp
// Candidate for 0x0051C580 Gui_Get2DACellAsString.

// From src/GUI/0x0051F110_ReplaceDesignerTags.cpp
// CRules embeds an abbreviated C2DASource declaration.
extern "C" void _ReadWriteBarrier();

extern CRules *g_rules;

ECBase::ECString ExpandDesignerTag(const ECBase::ECString &tag);

// Keep the character-search call out of line while inlining the public
// accessors below.
#pragma inline_depth(0)

__forceinline unsigned FindTagEnd(const ECBase::ECString *s, unsigned i)
{
    return s->find(L'>', i);
}

#pragma inline_depth(8)

// From src/GUI/0x007C9C40_GetFullMapScene.cpp
// Candidate for 0x007C9C40 GetFullMapScene. Check: python tools/daocheck.py
// <this file>

extern CClientExoApp *g_clientExoApp;

// FUNCTION: 0x007C9C40
void *GetFullMapScene(void)
{
    return g_clientExoApp->guiSystem->Scene(ScriptConst::GUI_MAP);
}

// From src/GUI/0x00A27970_SoftwareResample.cpp
// Candidate for 0x00A27970 SoftwareResample.

void __stdcall ResampleImage(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int mode);

// From src/GUI/0x0072B750_GUI_TournamentScoreboardEntry_TournamentScoreboardEntry.cpp
#include "GUI/TournamentScoreboardEntry.h"
#include "ECFileAccess/Aliases.h"
#include "EclipseGame.h"
#include "GUI/DragonAgeGUISystem.h"
#include "LockerUploadRequest.h"
#include "OnlineFeatures.h"
#include "PopupData.h"

static __forceinline const ECBase::ECString &FindFileAlias(const ECBase::ECString &name)
{
    return ECFileAccess::Aliases::Get()->Find(name);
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
        GUI::GUIMap *scene = static_cast<GUI::GUIMap *>(GetFullMapScene());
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

MinimapRefreshOperation *CreateMinimapRefreshOperationForVtable()
{
    return new MinimapRefreshOperation;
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
    typedef SmartData::Attribute<ECBase::ECDynArray<CCWayPoint *> > MapNotesAttribute;
    MapNotesAttribute *mapNotes = static_cast<MapNotesAttribute *>(MapNoteList::GetMapNotes());
    ECBase::ECDynArray<CCWayPoint *> *v = mapNotes->GetValueAddress();
    unsigned int i = 0;
    if ((unsigned int)v->size() > 0)
    {
        do
        {
            CCWayPoint **p;
            CCWayPoint **first = v->RawFirst();
            if (first != 0 && i < v->InlineSize())
            {
                p = &v->CheckedAt(i);
            }
            else
            {
                p = &ECBase::ECDynArray<CCWayPoint *>::s_default;
            }
            unsigned int id = (*p)->CGameObject_data.Get();
            UpdateMapNoteVisible(id);
            i = i + 1;
        } while (i < (unsigned int)v->size());
    }
    Journal *__restrict journal = g_clientExoApp->GetJournal();
    if (journal != 0)
    {
        int giverCount = journal->GetPlotGiverCount();
        i = 0;
        for (; (int)i < giverCount; ++i)
        {
            unsigned int objectId = journal->GetPlotGiverId(i);
            UpdateMapNoteVisible(objectId);
        }
        bool useObj = g_ClientOptions->attrA8.Get() > 1;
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

float ExploredAreaMap::s_exploreRadius;

float ExploredAreaMap::s_noExploredCellRadius;
