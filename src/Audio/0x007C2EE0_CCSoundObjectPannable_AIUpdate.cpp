#include "CCObject.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <math.h>
#include <stdlib.h>
#include "CGameObject.h"

__declspec(align(16)) struct Vec4f {
    float x, y, z, w;
};


class SoundEventInstance {
public:
    char pad0[0x10];
    float unk10;
    void Set3DPosition(void* position);
    void Set3DOrientation(void* forward);
};

class SoundManager {
public:
    char pad0[0x5c];
    int unk5C;
    static SoundManager* Get();
    void GetListenerPosition(Vec4f* out);
};

#include <vector>
template<class T> struct StackReference { const T& value; };
template<class T> __forceinline StackReference<T> MakeStackReference(const T& v) { StackReference<T> r = { v }; return r; }
namespace Core { template<class T> bool __fastcall VectorContains(const std::vector<T>& values, StackReference<T> key); }
class CCArea { public: int pad0[0x368 / 4]; std::vector<unsigned int> unk368; };

class CCCreature;
class SubActionProgress;


class CCTrigger : public CCObject {
public:
    char pad440[0x530 - 0x440];
    float unk530;
    bool GetNearestPointOnOutline(const Vec4f* point, Vec4f* out);
};

class CCSoundObject : public CCObject {
public:
    SoundEventInstance* eventInstance;
    char pad444[0x4B0 - 0x444];
    virtual void AIUpdate(float seconds);
};

class CCSoundObjectPannable : public CCSoundObject {
public:
    float unk4B0, unk4B4;
    CCTrigger* owner4B8;
    int unk4BC;
    Vec4f vec4C0;
    float unk4D0;
    virtual void AIUpdate(float seconds);
};

// FUNCTION: 0x007C2EE0
void CCSoundObjectPannable::AIUpdate(float seconds)
{
    static const float s_placedRearmSeconds = 0.06f;
    static const double s_randomRearmStepSeconds = 0.00029999998514540493;
    static const double s_randomRearmOffsetSeconds = 0.004999999888241291;

    if (eventInstance == 0 || owner4B8 == 0) return;
    unk4D0 = seconds + unk4D0;
    CCSoundObject::AIUpdate(seconds);
    if (SoundManager::Get()->unk5C == 9) return;
    Vec4f d;
    Vec4f listener;
    SoundManager::Get()->GetListenerPosition(&listener);
    CCTrigger* owner = owner4B8;
    _mm_store_ps((float*)&d, _mm_sub_ps(_mm_load_ps((float*)&owner->position), _mm_load_ps((float*)&listener)));
    float dist = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
    if (!(dist - eventInstance->unk10 > owner->unk530))
    {
        CCArea* area = GetArea();
        if (area != 0)
        {
            if (Core::VectorContains<unsigned int>(area->unk368,
                    MakeStackReference<unsigned int>(owner4B8->CGameObject_data.Get())))
            {
                eventInstance->Set3DPosition(&listener);
                return;
            }
            __m128 previous = _mm_load_ps(&vec4C0.x);
            __m128 current = _mm_load_ps(&listener.x);
            // Keep both aligned position loads ahead of the subtraction.
            _ReadBarrier();
            _mm_store_ps(&d.x, _mm_sub_ps(current, previous));
            dist = Vector3::Magnitude(*(Vector3*)&d);
            float four = 4.0f;
            if (unk4D0 >= (double)s_placedRearmSeconds || dist > four)
            {
                int r = rand() % 100;
                unk4D0 = (float)(r * s_randomRearmStepSeconds - s_randomRearmOffsetSeconds);
                float quarter = 0.25f;
                if (dist > quarter)
                {
                    d.x = 0.0f;
                    d.y = 0.0f;
                    d.z = 0.0f;
                    _mm_store_ps((float*)&vec4C0, *(__m128*)&listener);
                    owner4B8->GetNearestPointOnOutline(&listener, &d);
                    d.z = listener.z;
                    eventInstance->Set3DPosition(&d);
                    Vec4f n;
                    Vec4f diff;
                    _mm_store_ps((float*)&diff, _mm_sub_ps(*(__m128*)&listener, _mm_load_ps((float*)&d)));
                    eventInstance->Set3DOrientation(Vector3::Normalized((Vector3*)&n, (Vector3*)&diff));
                    unk4D0 = s_placedRearmSeconds;
                }
            }
        }
    }
}
