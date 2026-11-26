#include <windows.h>

namespace GMemory { void __stdcall Free(void*); }
struct Data { unsigned length, capacity; volatile long refs; };
struct Object { Data* data; Object* FUN_0090F2A0(const char*); };
struct GLock { int pad[12]; void Lock(); void Unlock(); };
class GFxMovieDataDef { public: class LoadTaskData { public:
    int pad0[0x74/4]; int unk74; int pad78[(0xe4-0x78)/4]; GLock lock; int unk114;
    void FUN_0091D190(Object*, int*);
    void FUN_0091D5E0(const char*, int);
}; };
// Constructs a string, passes it to the protected collection, and releases it.

class GFxCharacterTarget {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void Forward();
};

class GFxCharacter {
public:
    char pad0[0x24];
    GFxCharacterTarget* target;
    void vfunction20();
};

class GFxASCharacter {
public:
    char pad0[0x8c];
    unsigned char flags;
    unsigned char vfunction4();
};

// From src/ThirdParty_Scaleform/0x0091D5E0_FUN_0091D5E0.cpp
// FUNCTION: 0x0091D5E0
void GFxMovieDataDef::LoadTaskData::FUN_0091D5E0(const char* s, int unused) {
    Object* obj = (Object*)&s;
    obj->FUN_0090F2A0(s);
    lock.Lock();
    ((LoadTaskData*)&unk114)->FUN_0091D190(obj, &unk74);
    lock.Unlock();
    Data* data = obj->data;
    if (InterlockedExchangeAdd(&data->refs, -1) - 1 == 0) GMemory::Free(data);
}

// From src/ThirdParty_Scaleform/0x0091FBD0_FUN_0091FBD0.cpp
// FUNCTION: 0x0091FBD0
void GFxCharacter::vfunction20() {
    target->Forward();
}

// From src/ThirdParty_Scaleform/0x0091FCD0_FUN_0091FCD0.cpp
// FUNCTION: 0x0091FCD0
unsigned char GFxASCharacter::vfunction4() {
    return flags & 1;
}
