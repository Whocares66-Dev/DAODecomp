// The original translation unit of the object 0x007C4C30..0x007C56E0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "AreaObjectsIterator.h"
#include <CCArea.h>
#include <CCObject.h>
#include <CCCreature.h>
#include <CClientExoApp.h>
#include "World.h"
#include <vector>
#pragma hdrstop

// Out of line in the exe (one folded body each).
template __declspec(noinline) bool std::vector<unsigned int>::empty() const;

template __declspec(noinline) std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;

#include <TargetIterator.h>
#include <ECBase/ECDynArray.h>
#include <algorithm>
#include "ECBase/ECDynArrayOps.h"

// Out of line in the exe (one folded body each).
template __declspec(noinline) bool std::vector<CCObject *>::empty() const;

static __forceinline int Size(ECBase::ECDynArray<CCObject *> &a)
{
    return a.RawFirst() == 0 ? 0 : (int)(a.RawLast() - a.RawFirst());
}

#include "SmartData/Attribute.h"
#include "CGameObject.h"
#include "ScriptCommand.h"
#include "Graphics/ISceneInstance.h"
#include <windows.h>
#include <xmmintrin.h>
#include "EclipseGame.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Math/Vector4f.h"
#include "Rect.h"
#include "CCModule.h"
#include "EC/ModelPlacement.h"
#include "Gff4/StructReader.h"
#include "IRoomLayout.h"
#include "Math/CollisionOutputParameter.h"
#include "Math/Vector3.h"
#include "Physics/IPhysicsScene.h"
#include "World/HitResult.h"
#include <math.h>
#include <new>

namespace ECBase
{
template <> __forceinline void ECDynArrayResizeDefault(std::vector<Math::CollisionOutputParameter> &v, unsigned int n)
{
    v.resize(n);
}

} // namespace ECBase

extern Eclipse::IGraphicsInternal *g_graphics;

// Use the template-view storage for the unaligned orientation between field
// reads.
__forceinline void *operator new(size_t, Gff4::TemplateView *storage)
{
    return storage;
}

static __forceinline bool HasBit(unsigned int flags, unsigned int bit)
{
    return ((flags >> bit) & 1) ? true : false;
}

static __forceinline float DistanceSquared(const Math::Vector4f &point, const Math::Vector4f &camera)
{
    Math::Vector4f delta;
    delta.v = _mm_sub_ps(point.v, camera.v);
    return delta.y * delta.y + delta.x * delta.x + delta.z * delta.z;
}

static __forceinline float *ProjectablePosition(const Math::Vector4f &position)
{
    return const_cast<float *>(&position.x);
}

template __declspec(noinline) bool std::vector<Math::CollisionOutputParameter>::empty() const;

template <> __forceinline ECBase::ECDynArray<Math::CollisionOutputParameter>::~ECDynArray()
{
}

// FUNCTION: 0x007C4C30
__declspec(noinline) TargetIterator::TargetIterator(void *searcher)
{
    unk4 = (int)searcher;
}

// From src/Game/0x007C4C50_TargetIterator_TargetIterator.cpp
// FUNCTION: 0x007C4C50
TargetIterator::~TargetIterator()
{
}

// From src/World/0x007C4C60_AreaObjectsIterator_AreaObjectsIterator.cpp
// FUNCTION: 0x007C4C60
AreaObjectsIterator::AreaObjectsIterator(unsigned int referenceId, CandidateFilter filter)
    : TargetIterator((void *)referenceId), filter(filter)
{
}

// From src/World/0x007C4C80_AreaObjectsIterator_AreaObjectsIterator.cpp
// FUNCTION: 0x007C4C80
AreaObjectsIterator::~AreaObjectsIterator()
{
}

// From src/World/0x007C4C90_AreaObjectsIterator_IsCandidate.cpp
// FUNCTION: 0x007C4C90
unsigned char AreaObjectsIterator::IsCandidate(CCObject *object)
{
    return static_cast<unsigned char>(filter(object));
}

// From src/World/0x007C4D20_IsObjectOnScreen.cpp
class Projector
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48(Math::Vector4f *v, int *sx, int *sy, bool *ok);
    void Project(const Math::Vector4f &p, int *sx, int *sy, bool *ok)
    {
        Math::Vector4f q;
        q.x = p.x;
        q.y = p.y;
        q.z = p.z;
        q.w = 1.0f;
        vf48(&q, sx, sy, ok);
    }
};

// FUNCTION: 0x007C4D20
unsigned char IsObjectOnScreen(CCObject *object, const Math::Vector4f *offset, int marginX, int marginY)
{
    if (object != 0)
    {
        Math::Vector4f p;
        p.x = object->position.x;
        p.y = object->position.y;
        p.z = object->position.z;
        if (offset != 0)
        {
            __m128 a = *(__m128 *)&p;
            __m128 b = *(const __m128 *)offset;
            *(__m128 *)&p = _mm_add_ps(b, a);
        }
        int sx = 0;
        int sy = 0;
        bool ok = false;
        Graphics::ISceneInstance *s = g_graphics->GetCurrentScene();
        ((Projector *)(s->GetCamera()))->Project(p, &sx, &sy, &ok);
        if (ok)
        {
            int pt[2];
            pt[0] = sx;
            pt[1] = sy;
            Math::Vector4f r;
            return ((Rect *)EclipseGame::Get()->GetClientRect(&r))->ContainsPointWithMargin(pt, marginX, marginY);
        }
    }
    return 0;
}

// FUNCTION: 0x007C4E20
float __cdecl World::DistanceToCamera(CCObject *object, ...)
{
    Graphics::ISceneInstance *scene = g_graphics->GetCurrentScene();
    Graphics::ICamera *camera = static_cast<Graphics::ICamera *>(scene->GetCamera());
    Math::Vector4f position;
    position.x = 0.0f;
    position.y = 0.0f;
    position.z = 0.0f;
    camera->GetPosition(&position.x);
    return sqrtf(DistanceSquared(object->position, position));
}

// FUNCTION: 0x007C4EB0
int __cdecl World::ObjectScreenX(CCObject *object)
{
    int x = 0;
    int y = 0;
    char inFront = 0;
    Graphics::ISceneInstance *scene = g_graphics->GetCurrentScene();
    Graphics::ICamera *camera = static_cast<Graphics::ICamera *>(scene->GetCamera());
    camera->ProjectToScreenInt(
        ProjectablePosition(Math::Vector4f(object->position.x, object->position.y, object->position.z, 1.0f)), &x, &y,
        &inFront);
    return x;
}

// From src/World/0x007C4F50_AreaObjectsIterator_LessByScreenX.cpp
// FUNCTION: 0x007C4F50
bool __cdecl AreaObjectsIterator::LessByScreenX(void *a, void *b)
{
    int left = World::ObjectScreenX(static_cast<CCObject *>(a));
    int right = World::ObjectScreenX(static_cast<CCObject *>(b));
    return left < right;
}

// From src/Game/0x007C52C0_TargetIterator_StepSortedTarget.cpp
// FUNCTION: 0x007C52C0
int TargetIterator::StepSortedTarget(int step)
{
    ECBase::ECDynArray<CCObject *> cands(0);
    CollectCandidates(&cands);
    void **last = (void **)cands.RawLast();
    if ((void **)cands.RawFirst() > last)
        _invalid_parameter_noinfo();
    void **first = (void **)cands.RawFirst();
    if (first > (void **)cands.RawLast())
        _invalid_parameter_noinfo();
    std::_Sort(first, last, last - first, AreaObjectsIterator::LessByScreenX);
    if (!cands.empty())
    {
        CCObject *sel;
        if (unk4 != -1)
            sel = g_clientExoApp->GetObjectById(unk4);
        else
            sel = 0;
        int idx = cands.IndexOf(sel);
        int r;
        if (((idx + step) > 0 ? (idx + step) : 0) < Size(cands) - 1)
            r = ((idx + step) > 0 ? (idx + step) : 0);
        else
            r = Size(cands) - 1;
        int size = Size(cands);
        CCObject **p;
        if (cands.RawFirst() == 0 || (unsigned int)r >= (unsigned int)size)
            p = &ECBase::ECDynArray<CCObject *>::s_default;
        else
        {
            // The checked vector access repeats the size calculation.
            if (!((unsigned int)r < (unsigned int)Size(cands)))
                _invalid_parameter_noinfo();
            p = cands.RawFirst() + r;
        }
        unk4 = (*p)->CGameObject_data.Get();
    }
    else
    {
        unk4 = -1;
    }
    return unk4;
}

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).

// From src/World/0x007C5430_AreaObjectsIterator_CollectCandidates.cpp
// FUNCTION: 0x007C5430
void AreaObjectsIterator::CollectCandidates(void *outObjects)
{
    CCCreature *creature = g_clientExoApp->GetControlledCreature();
    if (creature == 0)
        return;
    CCArea *area = creature->Area();
    if (area == 0)
        return;
    ECBase::ECDynArray<unsigned int> *ids = &area->objectIds;
    if (ids->empty())
        return;
    unsigned int i = 0;
    if (i < ids->size())
    {
        std::vector<CCObject *> *dst = static_cast<std::vector<CCObject *> *>(outObjects);
        do
        {
            CCObject *object = g_clientExoApp->GetObjectById((*ids)[i]);
            if (object != 0 && IsCandidate(object))
            {
                dst->push_back(object);
            }
            ++i;
        } while (i < ids->size());
    }
}
