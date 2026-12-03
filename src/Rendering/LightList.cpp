// The original translation unit of the object 0x004632F0..0x004655A0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// Scene headers supply their own VC8 container layouts.
#define DAO_VECTOR4F_OUT_OF_LINE_ASSIGNMENT
#include "Quaternion.h"
#include "Renderer/LightList.h"
#include "Renderer/LightGroup.h"
#include "Renderer/LightSlot.h"
#include "Renderer/ObjectNodeLightReference.h"
#include "Renderer/Renderer.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNodeLight.h"
#include "GraphicsStructures/ObjectNodePointLight.h"
#include "ECBase/ECStaticArray.h"

typedef General::SafePointer<Renderer::ObjectNodeLightReference> LightPointer;

namespace Renderer
{
template <class T> static __forceinline T &AtOrEmpty(std::vector<T> &v, unsigned index)
{
    if (index < v.size())
    {
        return v[index];
    }
    return ECBase::ECDynArray<T>::s_default;
}

typedef General::SafePointer<ObjectNodeLightReference> LightRef;

inline bool LightList::LightBefore::operator()(LightRef &left, LightRef &right) const
{
    return LightList::LightBefore(reinterpret_cast<GraphicsStructures::ObjectNodeLight *>(left.Get()->unk18),
                                  reinterpret_cast<GraphicsStructures::ObjectNodeLight *>(right.Get()->unk18));
}

} // namespace Renderer

static inline bool ContainsLightId(const ECBase::ECStaticArray<int> &subset, int id)
{
    unsigned total = subset.count;
    const int *ids = subset.data;
    for (unsigned i = 0; i < total; ++i)
    {
        int candidate = ids[i];
        if (candidate == id)
            return true;
        if (candidate > id)
            return false;
    }
    return false;
}

#include "Renderer/LightManagerDefault.h"
#undef DAO_VECTOR4F_OUT_OF_LINE_ASSIGNMENT
#include "Math/Sphere.h"
#include "Math/Vector3f.h"

extern int g_graphicsDetailLevel;

namespace Renderer
{
class FocusObject
{
  public:
    int pad0[0x10];
    float x, y, z, w;
    int pad1[7];
    unsigned char flag;
};

} // namespace Renderer

struct SunVec4
{
    float x, y, z, w;
};

typedef char(__thiscall *Fn_bc)(void *self, float *a, float *b);

typedef void *(__thiscall *Fn_34)(void *self, void *out);

typedef void *(__thiscall *Fn_70)(void *self);

typedef void(__thiscall *Fn_74)(void *self, void *out);

namespace Math
{
namespace
{
namespace Vector4f
{
namespace UnitW
{
extern Math::Float4 s_vector;

extern unsigned s_guard;

} // namespace UnitW

} // namespace Vector4f

namespace SunVector = Vector4f;

} // namespace

} // namespace Math

namespace Renderer
{
class Renderable
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void *vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5c();
    virtual void vf60();
    virtual void vf64();
    virtual void *vf68();
    virtual int vf6c();
    virtual void vf70();
    virtual void vf74();
    virtual char vf78();
};

class Owner
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5c();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6c();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7c();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8c();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9c();
    virtual void vfa0();
    virtual unsigned vfa4();
    virtual void vfa8();
    virtual void vfac();
    virtual void vfb0();
    virtual void vfb4();
    virtual void vfb8();
    virtual void vfbc();
    virtual void vfc0();
    virtual void vfc4();
    virtual void vfc8();
    virtual void vfcc();
    virtual void vfd0();
    virtual void vfd4();
    virtual void vfd8();
    virtual void vfdc();
    virtual void vfe0();
    virtual void vfe4();
    virtual void vfe8();
    virtual void vfec();
    virtual void vff0();
    virtual void vff4();
    virtual void vff8();
    virtual void vffc();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void vf10c();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual void vf11c();
    virtual void vf120();
    virtual void vf124();
    virtual void vf128();
    virtual void vf12c();
    virtual void vf130();
    virtual void vf134();
    virtual void vf138();
    virtual void vf13c();
    virtual void vf140();
    virtual void vf144();
    virtual void vf148();
    virtual void vf14c();
    virtual void vf150();
    virtual void vf154();
    virtual void vf158();
    virtual void vf15c();
    virtual void vf160();
    virtual void vf164();
    virtual void vf168();
    virtual void vf16c();
    virtual void vf170();
    virtual void vf174();
    virtual void vf178(bool *a, float *b);
};

} // namespace Renderer

// The aligned overload shares the executable body at 0x00451A30; its body here lets VC8 see it does not escape
// its arguments (ChooseForMoving shares the result's stack slot).
inline __declspec(noinline) Math::Vector4f *Vector3::Normalized(Math::Vector4f *__restrict out, const Math::Vector4f *v)
{
    float lenSq = v->x * v->x + v->y * v->y + v->z * v->z;
    if (lenSq <= 0.000001f)
    {
        Vector3 *u = Vector3::UnitX();
        out->x = u->x;
        out->y = u->y;
        out->z = u->z;
        return out;
    }
    float len = (float)sqrt((double)lenSq);
    float r = 1.0f / len;
    out->x = v->x * r;
    out->y = v->y * r;
    out->z = v->z * r;
    return out;
}

__forceinline Math::Vector4f SunDirection(float x, float y, float z)
{
    Math::Vector4f v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = 1.0f;
    return v;
}

__declspec(align(16)) struct Aligned4f
{
    float v[4];
};

extern "C" void __cdecl _invalid_parameter_noinfo();

typedef ECBase::ECDynArray<GraphicsStructures::ILight *> LightVector;

typedef LightVector *(__thiscall *GetLightsFn)(void *);

typedef int(__thiscall *LightFn)(GraphicsStructures::ILight *);

__forceinline int LightType(GraphicsStructures::ILight *p)
{
    return ((LightFn *)(*(void ***)p))[4](p);
}

__forceinline int LightDomain(GraphicsStructures::ILight *p)
{
    return ((LightFn *)(*(void ***)p))[5](p);
}

// FUNCTION: 0x00461EB0
bool __cdecl Renderer::LightList::LightBefore(const void *a, const void *b)
{
    const GraphicsStructures::ObjectNodeLight *pa = static_cast<const GraphicsStructures::ObjectNodeLight *>(a);
    const GraphicsStructures::ObjectNodeLight *pb = static_cast<const GraphicsStructures::ObjectNodeLight *>(b);
    if (pa->priority == 1 && pb->priority == 0)
        return true;
    if (pa->priority != 0 || pb->priority != 1)
    {
        if (pa->version < pb->version)
            return true;
        if (pa->version <= pb->version && pa->score > pb->score)
            return true;
    }
    return false;
}

// FUNCTION: 0x00461F10
void Renderer::LightList::SetLimits(int count, bool (*before)(const void *, const void *))
{
    capacity = count;
    comparator = reinterpret_cast<int>(before);
}

// FUNCTION: 0x00461F20
int __stdcall Renderer::LightList::AdvanceGroupFades(LightGroup &group, bool atOnce)
{
    return group.AdvanceFades(atOnce);
}

// FUNCTION: 0x00463DB0 std::vector<General::SafePointer<Renderer::ObjectNodeLightReference>>::push_back
