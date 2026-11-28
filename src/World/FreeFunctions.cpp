#include "SmartData/Attribute.h"
#include "CGameObject.h" // verified class header (tools/adopt.py)
#include "CClientExoApp.h"
#include "Stub.h"
#include <windows.h>
#include <xmmintrin.h>
#include "EclipseGame.h"

// From src/World/0x0065C7D0_IsObjectInArea.cpp
// Candidate for 0x0065C7D0 IsObjectInArea. Check: python tools/daocheck.py
// <this file>

class CAreaComponent;

class CAreaComponent
{
  public:
    virtual void *unkSlot0();
    virtual void *unkSlot1();
    virtual void *unkSlot2();
    virtual void *unkSlot3();
    virtual void *unkSlot4();
    virtual void *unkSlot5();
    virtual void *unkSlot6();
    virtual void *unkSlot7();
    virtual void *unkSlot8();
    virtual void *unkSlot9();
    virtual void *unkSlot10();
    virtual void *unkSlot11();
    virtual void *unkSlot12();
    virtual void *unkSlot13();
    virtual void *unkSlot14();
    virtual void *unkSlot15();
    virtual void *unkSlot16();
    virtual void *unkSlot17();
    virtual void *unkSlot18();
    virtual void *unkSlot19();
    virtual void *unkSlot20();
    virtual void *unkSlot21();
    virtual void *unkSlot22();
    virtual void *unkSlot23();
    virtual void *unkSlot24();
    virtual void *unkSlot25();
    virtual void *unkSlot26();
    virtual void *unkSlot27();
    virtual void *unkSlot28();
    virtual void *unkSlot29();
    virtual void *unkSlot30();
    virtual void *unkSlot31();
    virtual void *unkSlot32();
    virtual void *unkSlot33();
    virtual void *unkSlot34();
    virtual void *unkSlot35();
    virtual void *unkSlot36();
    virtual void *unkSlot37();
    virtual void *unkSlot38();
    virtual void *unkSlot39();
    virtual void *GetArea();
};

// FUNCTION: 0x0065C7D0
bool __stdcall IsObjectInArea(unsigned int objectId, void *area)
{
    CGameObject *obj = g_clientExoApp->GetGameObjectById(objectId);
    bool result = false;
    if (obj != 0)
    {
        CAreaComponent *comp = reinterpret_cast<CAreaComponent *>(obj->AsObject());
        if (comp != 0)
            result = comp->GetArea() == area;
        else
            result = reinterpret_cast<void *>(obj->AsArea()) == area;
    }
    return result;
}

// From src/World/0x007C4D20_IsObjectOnScreen.cpp
__declspec(align(16)) struct Vec4
{
    float x, y, z, w;
    Vec4 &operator+=(const Vec4 &o)
    {
        *(__m128 *)this = _mm_add_ps(*(__m128 *)this, *(const __m128 *)&o);
        return *this;
    }
};

class WorldObject
{
  public:
    int pad0[0x48];
    float posX; // +0x120
    float posY; // +0x124
    float posZ; // +0x128
};

class GfxDevice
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
    virtual void *vf24();
};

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
    virtual void vf48(Vec4 *v, int *sx, int *sy, bool *ok);
    void Project(const Vec4 &p, int *sx, int *sy, bool *ok)
    {
        Vec4 q;
        q.x = p.x;
        q.y = p.y;
        q.z = p.z;
        q.w = 1.0f;
        vf48(&q, sx, sy, ok);
    }
};

extern GfxDevice *g_graphics;

class Rect
{
  public:
    bool ContainsPointWithMargin(int *point, int marginX, int marginY);
};

// FUNCTION: 0x007C4D20
unsigned char IsObjectOnScreen(WorldObject *object, const Vec4 *offset, int marginX, int marginY)
{
    if (object != 0)
    {
        Vec4 p;
        p.x = object->posX;
        p.y = object->posY;
        p.z = object->posZ;
        if (offset != 0)
        {
            __m128 a = *(__m128 *)&p;
            __m128 b = *(const __m128 *)offset;
            *(__m128 *)&p = _mm_add_ps(b, a);
        }
        int sx = 0;
        int sy = 0;
        bool ok = false;
        Stub *s = (Stub *)g_graphics->vf24();
        ((Projector *)(s->GetDword_0xC0()))->Project(p, &sx, &sy, &ok);
        if (ok)
        {
            int pt[2];
            pt[0] = sx;
            pt[1] = sy;
            Vec4 r;
            return ((Rect *)EclipseGame::Get()->GetClientRect(&r))->ContainsPointWithMargin(pt, marginX, marginY);
        }
    }
    return 0;
}
