extern "C" void __cdecl _invalid_parameter_noinfo();
#include "Renderer/SubmissionQueueNULL.h"
#include "Graphics/MaterialSemantic.h" // verified class header (tools/adopt.py)
#include "MaterialObjectRef.h"         // verified class header (tools/adopt.py)

namespace Graphics
{
class RenderObject;
}

#include "ECBase/ECDynArray.h"

namespace Graphics
{
class MaterialObjectInstance;
}

namespace Graphics
{
class MaterialObjectInstance
{
  public:
    unsigned long long GetCategories();
    void SetSemanticOverride(void *material, int clearAfterRender);
};
} // namespace Graphics

namespace Graphics
{
}

namespace SmartData
{
class Attribute
{
  public:
    int Get();
};
} // namespace SmartData

namespace Renderer
{
class EclipseUmbraScene
{
  public:
    static unsigned __int64 s_nonOpaquePassMask;
};
} // namespace Renderer

namespace Graphics
{
class RenderObject
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void *vf08();
    virtual void *vf0C();
    virtual void vf10();
    virtual void vf14(void *drawContext);
    virtual Graphics::MaterialObjectInstance *GetMaterialObjectInstance();
};
} // namespace Graphics

struct Core
{
    template <class T> void VectorRemoveValue(T value);
    struct Vector
    {
        void VectorClear(int flags);
    };
};

struct RawVecRange
{
    int pad0;
    void **first;
    void **last;
};

namespace Graphics
{
unsigned __int64 ParseMaterialCategory(const wchar_t *name);
}

// From
// src/Rendering/0x004696B0_Renderer_SubmissionQueueNULL_SubmissionQueueNULL.cpp
// FUNCTION: 0x004696B0
Renderer::SubmissionQueueNULL::~SubmissionQueueNULL()
{
}

// From src/Rendering/0x00469760_Renderer_SubmissionQueueNULL_Remove.cpp
// FUNCTION: 0x00469760
void Renderer::SubmissionQueueNULL::Remove(void *objects)
{
    RawVecRange *v = (RawVecRange *)objects;
    void **value = v->first;
    unsigned int n;
    if (value == 0)
    {
        n = 0;
    }
    else
    {
        n = v->last - value;
    }
    if (value != 0)
    {
        void **end = v->last;
        unsigned m = end - value;
        if (m != 0)
        {
            if (m < 0)
                _invalid_parameter_noinfo();
            if (value > end)
            {
                _invalid_parameter_noinfo();
            }
            if (value >= v->last)
            {
                _invalid_parameter_noinfo();
            }
        }
        else
        {
            value = 0;
        }
    }
    else
    {
        value = 0;
    }
    if (n > 0)
    {
        Core *c = (Core *)&items;
        do
        {
            c->VectorRemoveValue<void *>(value);
            value = value + 1;
            n = n - 1;
        } while (n != 0);
    }
}

// VC8 pointer-vector layout used by the project's checked fallback helper.
// Keep this helper after Remove: VC8's earlier-function optimization affects
// its bytes.
struct RenderObjectRange
{
    int pad0;
    Graphics::RenderObject **first;
    Graphics::RenderObject **last;
};

static __forceinline Graphics::RenderObject *&RenderObjectAtOrDefault(std::vector<Graphics::RenderObject *> &items,
                                                                      unsigned index)
{
    RenderObjectRange *range = reinterpret_cast<RenderObjectRange *>(&items);
    unsigned count = range->first == 0 ? 0u : (unsigned)(range->last - range->first);
    if (index < count)
    {
        unsigned checkedCount = range->first == 0 ? 0u : (unsigned)(range->last - range->first);
        if (!(index < checkedCount))
            _invalid_parameter_noinfo();
        return range->first[index];
    }
    return ECBase::ECDynArray<Graphics::RenderObject *>::s_default;
}

#include <xmmintrin.h>
static __forceinline void CopyBlock64(char *d, const char *s)
{
    *(__m128 *)(d + 0x00) = *(const __m128 *)(s + 0x00);
    *(__m128 *)(d + 0x10) = *(const __m128 *)(s + 0x10);
    *(__m128 *)(d + 0x20) = *(const __m128 *)(s + 0x20);
    *(__m128 *)(d + 0x30) = *(const __m128 *)(s + 0x30);
}

// From src/Rendering/0x00469530_Renderer_SubmissionQueueNULL_Render.cpp
// FUNCTION: 0x00469530
void Renderer::SubmissionQueueNULL::Render(void *drawContext)
{
    for (unsigned int i = 0; i < items.size();)
    {
        Graphics::RenderObject *item = RenderObjectAtOrDefault(items, i);
        Graphics::MaterialObjectInstance *obj = item->GetMaterialObjectInstance();
        if (obj != 0)
        {
            *(Graphics::RenderObject **)((char *)drawContext + 0xe8) = item;
            CopyBlock64((char *)drawContext + 0x40, (const char *)item->vf0C());
            CopyBlock64((char *)drawContext + 0x80, (const char *)item->vf08());

            if (f8 != -1)
            {
                void *material;
                union {
                    unsigned __int64 value;
                    struct
                    {
                        unsigned lo, hi;
                    };
                } cats;
                cats.value = obj->GetCategories();
                cats.lo &= f18;
                cats.hi &= f1C;
                if (cats.value != 0)
                {
                    material = ((MaterialObjectRef *)obj)->FindMaterialById(f10);
                }
                else
                {
                    material = 0;
                    Graphics::MaterialSemantic *semantic =
                        (Graphics::MaterialSemantic *)((SmartData::Attribute *)obj)->Get();
                    if (semantic != 0)
                    {
                        unsigned __int64 mask = EclipseUmbraScene::s_nonOpaquePassMask;
                        if ((semantic->GetCategories() & mask) == 0)
                            material = ((MaterialObjectRef *)obj)->FindMaterialById(fC);
                    }
                    if (material == 0)
                        material = ((MaterialObjectRef *)obj)->FindMaterialById(f8);
                }
                if (material == 0)
                    goto next;
                obj->SetSemanticOverride(material, 1);
            }
            item->vf14(drawContext);
        }
    next:
        ++i;
    }
}

// From
// src/Rendering/0x004697D0_Renderer_SubmissionQueueNULL_SubmissionQueueNULL.cpp
// FUNCTION: 0x004697D0
Renderer::SubmissionQueueNULL::SubmissionQueueNULL() : SubmissionQueue(0), f8(-1), fC(-1), f10(-1), items(0)
{
    unsigned __int64 r = Graphics::ParseMaterialCategory(L"LowLOD");
    f18 = (int)r;
    f1C = (int)(r >> 32);
}

// From src/Rendering/0x00469850_Renderer_SubmissionQueueNULL_Submit.cpp
#define pending (*reinterpret_cast<std::vector<unsigned int> *>(&items))
// FUNCTION: 0x00469850
void Renderer::SubmissionQueueNULL::Submit(void *obj)
{
    pending.push_back(reinterpret_cast<const unsigned &>(obj));
}

// From src/Rendering/0x00469860_Renderer_SubmissionQueueNULL_Clear.cpp
#undef pending
#define items (*reinterpret_cast<Core::Vector *>(&this->items))
// FUNCTION: 0x00469860
void Renderer::SubmissionQueueNULL::Clear()
{
    items.VectorClear(0);
}

#undef items
