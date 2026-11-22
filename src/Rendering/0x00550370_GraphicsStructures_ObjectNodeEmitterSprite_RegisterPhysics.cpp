#define wstring HeaderWideString
#include "ECBase/ECString.h"
#undef wstring

// Retain the game's out-of-line string entry points on the verified layout.
namespace std {
class wstring : public basic_string<wchar_t> {
public:
    wstring();
    ~wstring();
    wstring& operator=(const wstring&);
};
}

// Isolate the header's legacy string declarations while using the verified name type.
namespace Physics { namespace MaterialHeaderStrings = ::ECBase; }
#define std MaterialHeaderStd
#define ECBase MaterialHeaderStrings
#include "Physics/MaterialPrototype.h"
#undef ECBase
#undef std

namespace Physics {
class PhysicsFlags {
public:
    char pad0[0x130];
    unsigned char bit130;
};
}

namespace GraphicsStructures {
class ObjectNodeEmitterSprite {
public:
    virtual ~ObjectNodeEmitterSprite();
    void RegisterPhysics(void* physicsWorld);
private:
    int pad0[(0x310 - 4) / 4];
    Physics::PhysicsFlags* unk310;
    int pad1[(0x328 - 0x314) / 4];
    int unk328;
    int pad2[(0x3e0 - 0x32c) / 4];
    float unk3E0;
    float unk3E4;
};
}

#pragma strict_gs_check(on)
// FUNCTION: 0x00550370
void GraphicsStructures::ObjectNodeEmitterSprite::RegisterPhysics(void* physicsWorld)
{
    if (unk310->bit130 & 1) {
        Physics::MaterialPrototype* m = 0;
        if (unk328 == 0) {
            std::wstring local;
            ECBase::ECString::Format(&local, (unsigned short*)L"ObjectNodeEmitterSprite_%d", this);
            *(std::wstring*)((char*)this + 0x314) = local;
        }
        m = new Physics::MaterialPrototype();
        m->unk0 = unk3E4;
        m->unk4 = 0.5f;
        m->unk8 = unk3E0;
        *(std::wstring*)&m->name = *(std::wstring*)((char*)this + 0x314);
        void** vt = *(void***)physicsWorld;
        ((void (__thiscall*)(void*, void*))vt[17])(physicsWorld, m);
    }
}
