#include <xmmintrin.h>
// Candidate for 0x0074C360 CCPlaceable::OnAnimationEvent.

namespace std {
class wstring {
public:
    wstring();
    wstring(const wchar_t*);
    ~wstring();
    int allocator; char buffer[16];
    unsigned int size;
    unsigned int capacity;
};
}
class String;
namespace ECBase {
class ECString : public std::wstring {
public:
    ECString(const wchar_t* s) : std::wstring(s) {}
    String Trim(const wchar_t* chars);
    unsigned int Crc32();
};
}
class String : public ECBase::ECString {
public:
    String ToLowerAscii();
};

class C2DASource {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual bool GetStringByRowId(unsigned short appearance, unsigned int crc, std::wstring& out);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

struct CRules {
    int pad0;
    GdaStore* gdaStore;
    __forceinline GdaStore* GetGdaStore() { return gdaStore; }
};
extern CRules* g_rules;

namespace Math {
class __declspec(align(16)) Vector4f {
public:
    float x,y,z,w;
    Vector4f() : x(0.0f),y(0.0f),z(0.0f),w(1.0f) {}
    static Vector4f __cdecl AddHomogeneous(const Vector4f&, const Vector4f&);
    static Vector4f __cdecl SubHomogeneous(const Vector4f&, const Vector4f&);
    static Vector4f __cdecl ScaledXYZ(const Vector4f&, float);
};
class __declspec(align(16)) Vector3f {
public:
    float x,y,z,unkC;
    Vector3f() {}
    Vector3f(float a,float b,float c) : x(a),y(b),z(c) {}
    __forceinline Vector3f& operator=(const Vector3f& v) { *(__m128*)this = *(__m128*)&v; return *this; }
};
}

class SoundPlayParams;
class SoundManager {
public:
    static SoundManager* __cdecl Get();
    bool PlayOneShot(std::wstring* path, const Math::Vector3f* pos, bool loadProject, SoundPlayParams* params);
};

namespace Graphics {
class IBaseObject {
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
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void GetWorldBoundingBoxCorners(Math::Vector4f*, Math::Vector4f*, Math::Vector4f*, Math::Vector4f*, Math::Vector4f*, Math::Vector4f*, Math::Vector4f*, Math::Vector4f*);
};

}
struct AnimModelLods {
    int pad0;
    Graphics::IBaseObject* currentModel;
};

struct AnimBase {
    char pad0[0x18];
    AnimModelLods* models;
    __forceinline Graphics::IBaseObject* GetCurrentModel() { return models->currentModel; }
};

#include <SEffectsHolder.h>

class CCObject { public: bool OnAnimationEvent(void*, bool); };
extern const wchar_t DAT_00adee0c[];
class CCPlaceable {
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
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual bool OnAnimationEvent(void* event, bool skip);
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void vfF8();
    virtual void vfFC();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void vf10C();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual void vf11C();
    virtual void vf120();
    virtual void vf124();
    virtual void vf128();
    virtual void vf12C();
    virtual void vf130();
    virtual void vf134();
    virtual void vf138();
    virtual void vf13C();
    virtual void vf140();
    virtual void vf144();
    virtual void vf148();
    virtual void vf14C();
    virtual void vf150();
    virtual void vf154();
    virtual void vf158();
    virtual void vf15C();
    virtual void vf160();
    virtual void vf164();
    virtual void vf168();
    virtual void vf16C();
    virtual void vf170();
    virtual void vf174();
    virtual void vf178();
    virtual void vf17C();
    virtual void vf180();
    virtual void vf184();
    virtual void vf188();
    virtual void vf18C();
    virtual void vf190();
    virtual void vf194();
    virtual void vf198();
    virtual bool CanGlow();
    virtual bool IsWithinCameraRange();
    virtual bool IsRoomInView();
    virtual void UpdateInteractionMarker(bool force, bool highlightHeld);

    char pad0[0x70 - 4];
    int unk70[2];
    char pad1[0x120 - 0x78];
    float position[4];
    char padPosition[0x4F0 - 0x130];
    unsigned short appearance;
    char pad2[0x638 - 0x4F2];
    unsigned char baseType;
    char pad3[0x6B0 - 0x639];
    int doorMoving;
};

// FUNCTION: 0x0074C360
bool CCPlaceable::OnAnimationEvent(void* eventPtr, bool skip)
{
    C2DASource* table;
    int* event = (int*)eventPtr;
    switch (event[0]) {
    case 0xd:
        if (baseType == 1) doorMoving = 0;
        break;
    case 0x1b: {
        ECBase::ECString key((const wchar_t*)event[7]);
        if (key.size == 0) return false;
        table = g_rules->GetGdaStore()->FindTable(0x5d);
        std::wstring sound;
        bool found = table != 0 && table->GetStringByRowId(appearance,
            key.Trim(DAT_00adee0c).ToLowerAscii().Crc32(), sound);
        if (found) {
            __declspec(align(16)) Math::Vector3f pos;
            pos.x = position[0]; pos.y = position[1]; pos.z = position[2];
            AnimBase* anim = (AnimBase*)((SEffectsHolder*)unk70)->GetAnimation();
            if (anim) {
                if (anim->GetCurrentModel()) {
                    __declspec(align(16)) Math::Vector4f c0,c1,c2,c3,c4,c5,c6,c7;
                    anim->GetCurrentModel()->GetWorldBoundingBoxCorners(&c0,&c1,&c2,&c3,&c4,&c5,&c6,&c7);
                    Math::Vector4f center = Math::Vector4f::AddHomogeneous(Math::Vector4f::ScaledXYZ(Math::Vector4f::SubHomogeneous(c0,c6),0.5f),c6);
                    pos = Math::Vector3f(center.x,center.y,center.z);
                }
            }
            SoundManager::Get()->PlayOneShot(&sound, &pos, false, 0);
        }
        return true;
    }
    }
    return ((CCObject*)this)->OnAnimationEvent(eventPtr, skip);
}


