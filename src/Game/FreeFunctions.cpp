#include "Graphics/IRenderableNode.h"
#include "Graphics/IBaseObject.h"
#include "CClientExoApp.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Math/VectorUA4f.h"
#include "ECBase/ECString.h"
#include <windows.h>
#include "SmartData/Attribute.h"
#include "ECBase/ECDynArray.h"
#include "AnimBaseWield.h"
#include "EffectGUIInfo.h"
#include "Ability.h"
#include "CCObject.h"
#include "CCCreature.h"
#include "CCArea.h"
#include "EC/ChunkManager.h"
#include "Math/Vector4f.h"
#include "SubActions.h"
#include "CAppearance.h"
#include "AnimBase.h"
#include "AnimModelLods.h"
#include "TintBlock.h"
#include <xmmintrin.h>
#include <math.h>

class CCParty;

// From src/Game/0x006A0FA0_ApplyFacialHairColor.cpp
// Candidate for 0x006A0FA0 ApplyFacialHairColor.

// From src/Game/0x006AD2A0_FindInListByAttribute0x58.cpp
extern "C" void __cdecl _invalid_parameter_noinfo();

// From src/Game/0x0073D540_RandomSymmetric.cpp
// Candidate for 0x0073D540 RandomSymmetric. Check: python tools/daocheck.py
// <this file>

unsigned int g_randomSymmetricSeed;

// FUNCTION: 0x0073D540
int RandomSymmetric(int n)
{
    g_randomSymmetricSeed = g_randomSymmetricSeed * 0x343fd + 0x269ec3;
    int r = (int)((g_randomSymmetricSeed >> 0x10) & 0x7fff);
    return r % (n * 2) - n;
}

// From src/Game/0x0064A500_Commands_Start.cpp
class CommandTarget
{
  public:
    virtual void Slot0();
    virtual void Slot1();
    virtual int Slot2(void *a, void *b);
    virtual void Slot3(int a);
};

class Commands
{
  public:
    char pad0[0x6c];
    CommandTarget *target;

    int Start(void *a, void *b);
    void End(int a);
};

// From src/Game/0x0075AD40_Ability_Ability.cpp

template <>
inline __declspec(noinline) SmartData::Attribute<int>::Attribute(const int &value) throw() : InternalStorage<int>(value)
{
}

// From src/Game/0x007A3090_SubActions_WithinBand.cpp

// FUNCTION: 0x007A3090
unsigned char SubActions::WithinBand(const Math::Vector4f *a, const Math::Vector4f *b, float p3, float p4)
{
    Math::Vector4f d;
    _mm_store_ps(&d.x, _mm_sub_ps(_mm_load_ps(&b->x), _mm_load_ps(&a->x)));
    float zero = 0.0f;
    float sum = d.y * d.y + d.x * d.x + zero * zero;
    volatile float t = (float)sqrt((double)sum);
    float s = t;
    double band = 0.05000000074505806;
    double lo = p4 - band;
    if (lo < 0.0)
    {
        lo = 0.0;
    }
    int ok = (lo <= s) ? 1 : 0;
    int res = (s <= p3 + band) ? 1 : 0;
    return res & ok;
}
