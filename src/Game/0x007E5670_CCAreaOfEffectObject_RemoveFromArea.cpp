extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#include "Pathfinding/AreaGridMap.h"
namespace SmartData
{
class Attribute
{
  public:
    int pad0[1];
    void *Get();
};
} // namespace SmartData

namespace ECBase
{
template <class T> class ECDynArray
{
  public:
    int pad0;
    T *first;
    T *last;
    T *Back();
    __forceinline int NonEmpty()
    {
        if (first == 0)
            return 0;
        return last - first;
    }
};
} // namespace ECBase

namespace Pathfinding
{
class Grid
{
  public:
    void RemovePlaceableCounter(int row, int column);
};

} // namespace Pathfinding

class Core
{
  public:
    template <class T> void VectorRemoveValue(T value);
};

class CCArea
{
  public:
    char pad0[4];
    SmartData::Attribute attr;
    char pad1[0x1c0 - 8];
    Core triggerAndAreaOfEffectIds;
    void RemoveObject(void *obj);
};

class CCObject
{
  public:
    CCArea *Area();
};

class World
{
  public:
    Pathfinding::AreaGridMap *areaGrids;
};

class CClientExoApp
{
  public:
    char pad0[0x118];
    World *pathfindingWorld;
};

extern CClientExoApp *g_clientExoApp;

class CCAreaOfEffectObject : public CCObject
{
  public:
    char pad0[4];
    SmartData::Attribute attr;
    char pad1[0x254 - 8];
    int unk254;
    char pad2[0x4e0 - 0x258];
    ECBase::ECDynArray<unsigned int> stampedGridCells;
    void ExitListedCreatures(int unused);
    void RemoveFromArea();
};

// FUNCTION: 0x007E5670
void CCAreaOfEffectObject::RemoveFromArea()
{
    CCArea *area = this->Area();
    if (area != 0)
    {
        this->ExitListedCreatures(1);
        area->RemoveObject(this->attr.Get());
        {
            void *key = this->attr.Get();
            area->triggerAndAreaOfEffectIds.VectorRemoveValue<void *>(&key);
        }
        World *w = g_clientExoApp->pathfindingWorld;
        if (w != 0)
        {
            Pathfinding::AreaGridMap *grids = w->areaGrids;
            if (grids != 0)
            {
                void **slot = (void **)grids->Find((int)area->attr.Get());
                Pathfinding::Grid *grid = slot != 0 ? (Pathfinding::Grid *)*slot : 0;
                if (grid != 0)
                {
                    ECBase::ECDynArray<unsigned int> *cells = &this->stampedGridCells;
                    for (;;)
                    {
                        if (!cells->NonEmpty())
                            break;
                        unsigned int v = *cells->Back();
                        if (cells->NonEmpty())
                        {
                            cells->last = cells->last - 1;
                        }
                        grid->RemovePlaceableCounter((int)v >> 16, v & 0xffff);
                    }
                    // Keep each cleanup path separate, as in the original code.
                    _ReadWriteBarrier();
                    this->unk254 = -1;
                    return;
                }
            }
        }
        _ReadWriteBarrier();
        this->unk254 = -1;
        return;
    }
    this->unk254 = -1;
}
