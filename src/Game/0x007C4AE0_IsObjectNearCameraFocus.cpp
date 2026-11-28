#include <xmmintrin.h>

class CCreature;

class CCObject
{
  public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual CCreature *vf10();
    int pad0[(0x120 - 4) / 4];
    float pos0;
    float pos1;
    float pos2;
    int pad1[(0x1ac - 0x12c) / 4];
    bool unk1AC;
};

class CCreature
{
  public:
    int pad0[0xcfc / 4];
    bool unk_cfc;
};

class CFocusState
{
  public:
    int pad0[0x550 / 4];
    __m128 pos;
};

class CControlledArea
{
  public:
    int pad0[0x658 / 4];
    CFocusState *focus;
};

class CClientExoApp
{
  public:
    CControlledArea *GetControlledCreatureArea();
};

extern CClientExoApp *g_clientExoApp;

struct Vec4f
{
    float x, y, z, w;
};

namespace Math
{
namespace Vector4f
{
float __cdecl DistanceSquaredXY(float *a, float *b);
}
} // namespace Math

// FUNCTION: 0x007C4AE0
bool __cdecl IsObjectNearCameraFocus(CCObject *obj)
{
    bool result = false;
    if (obj->unk1AC == result)
    {
        goto done;
    }
    if (obj->vf10() != 0 && obj->vf10()->unk_cfc == result)
    {
        goto done;
    }
    {
        CControlledArea *area = g_clientExoApp->GetControlledCreatureArea();
        if (area != 0 && area->focus != 0)
        {
            Vec4f v;
            *(__m128 *)&v = area->focus->pos;
            float d = Math::Vector4f::DistanceSquaredXY((float *)&v, &obj->pos0);
            result = d < 2500.0f;
        }
    }
done:
    return result;
}
