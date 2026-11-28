
// best attempt, score 23 (0 = match), Claude Haiku (subscription): Best score
// 23 (23 bytes differ, first at +0x145; size 1035 matches). Stand-in: this =
// ISimulatableNode subobject (ecx = obj+4), so all member offsets are the asm's
// esi offsets; ObjectNodeCloth declared with no virtuals and Update
// non-virtual. Matched: frame (sub esp,0x68), all calls, both branches, the
// 0x5ad distance test (written as 'if (DAT_00BF87B0 < tmp) 1 else 0' with tmp =
// (y*y + x*x) + z*z order; limit loaded first), field48 at +0x48 via IGraphics
// pad. Remaining: (1) the Vec3f temp for FromQuaternionTranslationScale (passed
// as const ref, constructed after the lea) sits at esp+0x48, original esp+0x44:
// a 4-byte gap between the Vec4 point (esp+0x34) and the temp, cause not found;
// (2) at +0x206 and +0x31e the original loads [esi+0x150] into eax and does lea
// ecx,[eax+8]/[eax+4] after the vptr read; mine loads into ecx and adds 8/4 to
// ecx. Tried, all worse or no change: inlining FromHomogeneous into the Update
// argument (swaps node/nx registers: node must be edi, nx ebx), a separate
// vtable local (+1 byte, worse), a separate handle local (no change), keeping a
// cloth local (worse), other distance compare shapes (test ah,1/5/0x41
// variants), wp declared at top (no change, but removing the wp local changes
// the register allocation, so keep it). Next steps: try a struct temp for the
// scale in a different declaration position, or an explicit float[3] temporary
// built in the argument list; for (2) try reading the handle through a
// Field<void**> lvalue.
#include <windows.h>
#include <xmmintrin.h>

// Stand-ins. `this` in Update is the Physics::ISimulatableNode subobject (ecx =
// object + 4), so the offsets below are the asm's esi offsets. Virtual calls go
// through the vtable pointer.

namespace Math
{
class Sphere
{
  public:
    float x, y, z, r;
    char pad[0x30 - 0x10];
    Sphere();
    Sphere &operator=(const Sphere &other);
};
class Vector4f
{
  public:
    static void *UnitW();
};
struct Vec3f
{
    float x, y, z, w;
    Vec3f(float a, float b, float c) : x(a), y(b), z(c)
    {
    }
};
class Matrix4x4f
{
  public:
    static void *FromQuaternionTranslationScale(void *out, void *q, void *translation, const Vec3f &scale);
};
class Quaternion
{
  public:
    static void *RotateVector(void *out, void *q, void *v);
};
} // namespace Math

class Vector3
{
  public:
    void *FromHomogeneous(void *v);
};

namespace Stub
{
class Holder
{
  public:
    void *GetDword_0xC0();
};
} // namespace Stub

namespace Physics
{
class PhysicsCloth
{
  public:
    void GetBoundingSphere(void *out);
    void PutToSleep();
    bool IsDynamic();
    void SetStatic();
    void ClearStatic();
    void WakeUp();
};
class PhysicsScene
{
  public:
    void SetClothParameter(void *nxCloth, float value, int parameter);
};
} // namespace Physics

namespace Graphics
{
class ISceneInstance
{
  public:
    void *GetPhysicsScene();
};
class IGraphics
{
  public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void *GetCurrentScene();
    char pad_0x04[0x3c];
    double field48;
};
} // namespace Graphics

extern Graphics::IGraphics *g_graphics;
extern float DAT_00AF9B28;
extern double DAT_00AE7118;
extern float DAT_00BF87B0;

namespace GraphicsStructures
{
class ClothWind
{
  public:
    void Update(float dt, void *pos);
    void GetWindVector(void *out);
};

class ObjectNode
{
  public:
    virtual void vf0();
    virtual void vf4();
    virtual void GetWorldTranslation(float *pos4);
    void UpdateUmbraObjectBounds(void **umbraObjectRef);
};

class ObjectNodeCloth
{
  public:
    void Update();
};
} // namespace GraphicsStructures

__declspec(align(16)) struct Vec4
{
    float x, y, z, w;
};

template <class T> static inline T &Field(void *base, int off)
{
    return *(T *)((char *)base + off);
}

#define VFN(obj, slot) ((*(void ***)(obj))[(slot)])

// FUNCTION: 0x00563950
void GraphicsStructures::ObjectNodeCloth::Update()
{
    float tmp;
    void *wp;
    void *nx;
    Vec4 v;
    struct
    {
        Vec4 wind;
        Vec4 pt;
    } wp2;
    Vec4 q54;
    Vec4 rot;

    Field<Physics::PhysicsCloth *>(this, 0x3d0)->GetBoundingSphere(&Field<char>(this, 0x44c));
    if (Field<void *>(this, 0x160) == 0)
    {
        Math::Sphere *sp = new Math::Sphere();
        Field<Math::Sphere *>(this, 0x160) = sp;
    }
    Field<Math::Sphere *>(this, 0x160)->operator=(Field<Math::Sphere>(this, 0x44c));

    void *scene = g_graphics->GetCurrentScene();
    if (scene != 0)
    {
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 0.0f;
        void *obj = ((Stub::Holder *)scene)->GetDword_0xC0();
        if (obj != 0)
        {
            ((void(__thiscall *)(void *, Vec4 *))VFN(obj, 14))(obj, &v);
            __m128 a = *(__m128 *)&v;
            a = _mm_sub_ps(a, *(__m128 *)&Field<char>(this, 0x45c));
            *(__m128 *)&v = a;
            tmp = v.y * v.y + v.x * v.x + v.z * v.z;
            if (DAT_00BF87B0 < tmp)
            {
                Field<bool>(this, 0x5ad) = true;
            }
            else
            {
                Field<bool>(this, 0x5ad) = false;
            }
        }
    }

    GraphicsStructures::ObjectNode *node = (GraphicsStructures::ObjectNode *)((char *)this - 4);
    node->UpdateUmbraObjectBounds(Field<void **>(this, 0x19c));
    tmp = Field<float>(this, 0x46c);
    Math::Matrix4x4f::FromQuaternionTranslationScale(&Field<char>(this, 0x56c), Math::Vector4f::UnitW(),
                                                     &Field<char>(this, 0x45c), Math::Vec3f(tmp, tmp, tmp));

    if (!Field<bool>(this, 0x443))
    {
        if (Field<bool>(this, 0x444))
        {
            Field<Physics::PhysicsCloth *>(this, 0x3d0)->PutToSleep();
            Field<Physics::PhysicsCloth *>(this, 0x3d0)->SetStatic();
            Field<bool>(this, 0x440) = true;
            Field<bool>(this, 0x444) = false;
        }
        return;
    }

    void *h = Field<void *>(this, 0x150);
    void *sc = ((void *(__thiscall *)(void *, int))VFN(h, 41))(h, 0);
    void *ps = ((Graphics::ISceneInstance *)sc)->GetPhysicsScene();
    if (!((bool(__thiscall *)(void *))VFN(ps, 27))(ps))
    {
        Field<bool>(this, 0x440) = true;
        Field<bool>(this, 0x443) = false;
        return;
    }

    void *hh = Field<void *>(this, 0x150);
    void *h8 = (char *)hh + 8;
    unsigned int flags = ((unsigned int(__thiscall *)(void *))(*(void ***)((char *)hh + 8))[41])(h8);
    if ((flags & 0x20) == 0 || !Field<bool>(this, 0x442) || Field<bool>(this, 0x5ac) || Field<bool>(this, 0x5ad))
    {
        if (Field<Physics::PhysicsCloth *>(this, 0x3d0)->IsDynamic())
        {
            Field<Physics::PhysicsCloth *>(this, 0x3d0)->SetStatic();
        }
        return;
    }
    if (!Field<Physics::PhysicsCloth *>(this, 0x3d0)->IsDynamic())
    {
        Field<Physics::PhysicsCloth *>(this, 0x3d0)->WakeUp();
        Field<Physics::PhysicsCloth *>(this, 0x3d0)->ClearStatic();
    }
    Field<char>(Field<void *>(this, 0x150), 0xec) = 1;
    Field<char>(Field<void *>(this, 0x150), 0xed) = 1;
    Field<float>(this, 0x5b0) = (float)(g_graphics->field48 * DAT_00AE7118);

    void *c8 = Field<void *>(Field<void *>(this, 0x3d0), 8);
    if (!(*(unsigned int *)Field<void *>(c8, 0x24) > 0u))
    {
        return;
    }
    nx = Field<void *>(Field<void *>(this, 0x3d0), 0x18);
    if (!Field<bool>(this, 0x48c))
    {
        Field<bool>(this, 0x440) = true;
        return;
    }

    wp2.pt.x = 0.0f;
    wp2.pt.y = 0.0f;
    wp2.pt.z = 0.0f;
    wp2.pt.w = 1.0f;
    node->GetWorldTranslation((float *)&wp2.pt);
    GraphicsStructures::ClothWind *cw = (GraphicsStructures::ClothWind *)&Field<char>(this, 0x49c);
    wp = ((Vector3 *)&v)->FromHomogeneous(&wp2.pt);
    cw->Update(Field<float>(this, 0x5b0), wp);
    cw->GetWindVector(&wp2.wind);
    if (Field<int>(this, 0x490) == 1)
    {
        void *ph4 = (char *)Field<void *>(this, 0x150) + 4;
        ((void(__thiscall *)(void *, void *))Field<void **>(Field<void *>(this, 0x150), 4)[4])(ph4, &q54);
        void *r = Math::Quaternion::RotateVector(&rot, &q54, &wp2.wind);
        *(__m128 *)&wp2.wind = *(__m128 *)r;
    }
    Field<Physics::PhysicsScene *>(Field<void *>(Field<void *>(this, 0x3d0), 0xc), 4)
        ->SetClothParameter(nx, wp2.wind.x, 0xc);
    Field<Physics::PhysicsScene *>(Field<void *>(Field<void *>(this, 0x3d0), 0xc), 4)
        ->SetClothParameter(nx, wp2.wind.y, 0xd);
    Field<Physics::PhysicsScene *>(Field<void *>(Field<void *>(this, 0x3d0), 0xc), 4)
        ->SetClothParameter(nx, wp2.wind.z, 0xe);
    void *s18 = Field<void *>(Field<void *>(this, 0x3d0), 0x18);
    ((void(__thiscall *)(void *, float))VFN(s18, 77))(s18, DAT_00AF9B28);
    Field<bool>(this, 0x440) = true;
}
