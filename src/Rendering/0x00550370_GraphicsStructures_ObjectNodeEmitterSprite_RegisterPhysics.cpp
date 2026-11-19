namespace std {
class wstring {
public:
    wchar_t buf[8];
    int pad[3];
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

namespace ECBase {
class ECString {
public:
    static void __cdecl Format(void* dest, unsigned short* format, ...);
};
}

namespace Physics {
class MaterialPrototype {
public:
    MaterialPrototype();
    float unk0;
    float unk4;
    float unk8;
    char pad0[0x3c - 0xc];
    std::wstring name;
    char pad1[0x60 - 0x58];
};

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
        m->name = *(std::wstring*)((char*)this + 0x314);
        void** vt = *(void***)physicsWorld;
        ((void (__thiscall*)(void*, void*))vt[17])(physicsWorld, m);
    }
}
