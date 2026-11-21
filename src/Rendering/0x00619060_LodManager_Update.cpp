void __cdecl _invalid_parameter_noinfo();
// Candidate for 0x00619060 LodManager::Update.

namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
};
}

class Clock {
public:
    static unsigned __int64 Microseconds();
};

class AnimBase {
public:
    bool HasAnyLodSlot();
};

class CCAnimBase {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual AnimBase* GetAnimation();
};
class CCObject {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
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
    virtual void vf1A();
    virtual void vf1B();
    virtual void vf1C();
    virtual void vf1D();
    virtual void vf1E();
    virtual void vf1F();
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
    virtual void vf2A();
    virtual void vf2B();
    virtual void vf2C();
    virtual void vf2D();
    virtual void vf2E();
    virtual void vf2F();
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
    virtual void vf3A();
    virtual void vf3B();
    virtual void vf3C();
    virtual void vf3D();
    virtual void vf3E();
    virtual void vf3F();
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
    virtual void vf4A();
    virtual void vf4B();
    virtual void vf4C();
    virtual void vf4D();
    virtual void vf4E();
    virtual void vf4F();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void UpdateModelLoads();
    char pad4[0x70-4];
    CCAnimBase animation;
};

class CClientExoApp {
public:
    CCObject* GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class LodManager {
public:
    char pad0[0x24];
    float unk24;                 // 0x24
    unsigned char unk28;        // 0x28
    char pad1[0x150 - 0x29];
    unsigned int* unk150;      // 0x150
    unsigned int* unk154;        // 0x154
    char pad2[0x15c - 0x158];
    unsigned char unk15C;       // 0x15c
    bool UpdateOrigin();
    void RebuildBands();
    void ClassifyDistancesTimed();
    void Update(float deltaTime);
};

unsigned int ECBase::ECDynArray<unsigned int>::s_default;

// FUNCTION: 0x00619060
void LodManager::Update(float deltaTime)
{
    unk15C = 0;
    deltaTime = unk24 - deltaTime;
    unk24 = deltaTime;
    if (deltaTime < 0.0f) {
        unk24 = 0.3333333432674408f;
        if (unk28 != 0 && UpdateOrigin()) {
            RebuildBands();
        }
        ClassifyDistancesTimed();
        return;
    }
    ClassifyDistancesTimed();
    unsigned __int64 start = Clock::Microseconds();
    unsigned int count = (unk150 == 0) ? 0 : (unsigned int)(unk154 - unk150);
    unsigned int i = 0;
    while (i < count) {
        unsigned int* idp;
        if (i < (unk150 == 0 ? 0 : (unsigned int)(unk154 - unk150))) {
            if (!(i < (unk150 == 0 ? 0 : (unsigned int)(unk154 - unk150))))
                _invalid_parameter_noinfo();
            idp = unk150 + i;
        } else {
            idp = &ECBase::ECDynArray<unsigned int>::s_default;
        }
        CCObject* obj = g_clientExoApp->GetObjectById(*idp);
        if (obj != 0) {
            obj->UpdateModelLoads();
            if (unk15C == 0) {
                AnimBase* a = obj->animation.GetAnimation();
                if (a != 0 && a->HasAnyLodSlot()) {
                    unk15C = 1;
                }
            }
        }
        unsigned __int64 now = Clock::Microseconds();
        if (now - start > 10000) {
            unk15C = 1;
            return;
        }
        ++i;
    }
}
