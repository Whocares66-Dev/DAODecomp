#include "SmartData/Attribute.h"
#include "CGameObject.h"
#include "ScriptCommand.h"
#include "CCObject.h"
#include "CClientExoApp.h"
#include "Graphics/ISceneInstance.h"
#include "Stub.h"
#include <windows.h>
#include <xmmintrin.h>
#include "EclipseGame.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Math/Vector4f.h"
#include "Rect.h"

// From src/World/0x0065C7D0_IsObjectInArea.cpp
// FUNCTION: 0x0065C7D0
bool ScriptCommand::IsObjectInArea(unsigned int objectId, CCArea *area)
{
    CGameObject *obj = g_clientExoApp->GetGameObjectById(objectId);
    bool result = false;
    if (obj != 0)
    {
        CCObject *comp = obj->AsObject();
        if (comp != 0)
            result = comp->GetArea() == area;
        else
            result = reinterpret_cast<void *>(obj->AsArea()) == area;
    }
    return result;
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

extern Eclipse::IGraphicsInternal *g_graphics;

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
