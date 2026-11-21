namespace Math {
struct Vector4f {
    float x;
    float y;
    float z;
    float w;
    static float __cdecl Distance(void* a, void* b);
};
}

namespace SmartData {
class Attribute {
public:
    int unk0;
    int Get();
};
}

class CCObject {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual float GetHeight(bool followed);
    SmartData::Attribute unk4;
    int pad8[(0x120-8)/4];
    Math::Vector4f position;
};

namespace ECBase {
class ECList {
public:
    bool Contains(void* value);
    char pad[0x5c];
};
}

namespace Camera {
class VectorEase {
public:
    char pad0[0x20];
    float length;
    char pad1[0x30 - 0x24];
    Math::Vector4f current;
    char pad2[0x50 - 0x40];
    float elapsed;
    float fraction;
    unsigned char active;
    char pad3[0x60 - 0x59];
    __forceinline void Stop() {
        active = 0;
        fraction = 0.0;
        elapsed = 0.0;
        length = 0.0;
    }
    void Start(const Math::Vector4f* from, const Math::Vector4f* to, float seconds);
};
}

class FloatRamp {
public:
    char pad0[0x8];
    float duration;
    float current;
    char pad1[0x14 - 0x10];
    float elapsed;
    float fraction;
    unsigned char active;
    char pad2[0x20 - 0x1d];
    __forceinline void Stop() {
        fraction = 0.0;
        active = 0;
        elapsed = 0.0;
        duration = 0.0;
    }
    void Begin(float* from, float* to, float duration);
};

class CameraControllerExplore {
public:
    virtual void vf0();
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
    virtual Math::Vector4f* GetFocus(Math::Vector4f* out);
    char pad0[0x2c - 0x4];
    float targetHeight;
    char pad00[4];
    ECBase::ECList followedObjects;
    int tacticalViewFlag;
    char pad1[0x120 - 0x94];
    Math::Vector4f flatRight;
    Camera::VectorEase focusEase;
    FloatRamp heightRamp;
    float usageTimer;
    static float s_focusEaseSeconds;
    static float s_focusEaseMinSeconds;
    static float s_focusEaseMaxDistance;
    void BeginFocusEase(CCObject* target, CCObject* from);
};

// FUNCTION: 0x007707D0
void CameraControllerExplore::BeginFocusEase(CCObject* param1, CCObject* from)
{
    if (tacticalViewFlag != 0) return;
    CCObject* target = param1;
    param1 = (CCObject*)target->unk4.Get();
    // Reuse the dead argument slots for distance/duration and destination height.
    union { bool followed; float start; } temp;
    temp.followed = followedObjects.Contains(&param1);
    Math::Vector4f* endPosition;
    Math::Vector4f* startPosition;
    if (focusEase.active) {
        endPosition = &target->position;
        startPosition = &focusEase.current;
        *(float*)&param1 = Math::Vector4f::Distance(startPosition, endPosition);
        if (*(float*)&param1 > s_focusEaseMaxDistance) {
            focusEase.Stop();
            heightRamp.Stop();
            return;
        }

        double t = (1.0 - *(float*)&param1 / s_focusEaseMaxDistance) * s_focusEaseSeconds;
        *(float*)&param1 = s_focusEaseMinSeconds < t ? t : s_focusEaseMinSeconds;
        focusEase.Start(startPosition, endPosition, *(float*)&param1);
        *(float*)&from = target->GetHeight(temp.followed);
        heightRamp.Begin(&heightRamp.current, (float*)&from, *(float*)&param1);
        return;
        
    }
    endPosition = &target->position;
    startPosition = &from->position;
    *(float*)&param1 = Math::Vector4f::Distance(startPosition, endPosition);
    if (*(float*)&param1 <= s_focusEaseMaxDistance) {
        double t = (1.0 - *(float*)&param1 / s_focusEaseMaxDistance) * s_focusEaseSeconds;
        *(float*)&param1 = s_focusEaseMinSeconds < t ? t : s_focusEaseMinSeconds;
        focusEase.Start(startPosition, endPosition, *(float*)&param1);
        *(float*)&from = target->GetHeight(temp.followed);
        temp.start = targetHeight;
        heightRamp.Begin(&temp.start, (float*)&from, *(float*)&param1);
    }
}
