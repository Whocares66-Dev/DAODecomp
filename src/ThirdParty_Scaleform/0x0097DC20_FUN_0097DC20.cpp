#include <GRefCountBaseImpl.h>
#include "GASObjectInterface.h"  // verified class header (tools/adopt.py)
class GMemory {
public:
    static void* __stdcall Alloc(unsigned size);
    static void __stdcall Free(void* ptr);
};

struct GFxASCharacter;

struct GASStringNode {
    int pad0[3];
    int refs;
    void FUN_009802B0();
};

struct Result {
    int refs;
    GFxASCharacter* character;
    GASStringNode* item;
    GASStringNode* ref;
    Result* FUN_0097B880(GASStringNode** source, GRefCountBaseImpl* parent,
                        GFxASCharacter* character);
    void FUN_0097B320();
};

struct GFxMovieRoot {
    GASStringNode** FUN_0094E0C0(GASStringNode** out);
};

struct Owner {
    int pad0[0x78 / 4];
    struct NameData {
        int pad0[0x10 / 4];
        GASStringNode* item;
    }* unk78;
};

// A matched caller at 0x0097DF50 identifies this class as GFxASCharacter.
struct GFxCharacter {
    virtual ~GFxCharacter();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual GFxMovieRoot* vfunction17();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual Owner* f22();

    int pad4[0x20 / 4];
    GRefCountBaseImpl* unk24;
    int pad28[0x44 / 4];
};
struct GFxASCharacter : GFxCharacter, GASObjectInterface {
    int unk74;
    Result* unk78;
    int pad7C[0x14c / 4];
    unsigned char unk1C8;

    Result* FUN_0097DC20();
};

// Creates and caches a reference-counted character handle using its owner's name or a generated instance name.
// FUNCTION: 0x0097DC20
Result* GFxASCharacter::FUN_0097DC20()
{
    GASStringNode* name;
    GASStringNode** source = &name;
    if (!unk78) {
        // This slot returns a character kind; the shared header currently declares it void.
        typedef int (__thiscall *GetCharacterKind)(GASObjectInterface*);
        GASObjectInterface* object = this;
        if ((*reinterpret_cast<GetCharacterKind**>(object))[2](object) == 2 && (unk1C8 & 4)) {
            Result* storage = static_cast<Result*>(GMemory::Alloc(sizeof(Result)));
            Result* handle;
            if (storage) {
                Owner* owner = f22();
                Owner::NameData* data = owner->unk78;
                handle = storage->FUN_0097B880(&data->item, 0, 0);
            } else {
                handle = 0;
            }

            Result* old = unk78;
            if (old && --old->refs <= 0) {
                old->FUN_0097B320();
                GMemory::Free(old);
            }
            unk78 = handle;
            return handle;
        }

        vfunction17()->FUN_0094E0C0(source);
        Result* storage = static_cast<Result*>(GMemory::Alloc(sizeof(Result)));
        Result* handle = storage ? storage->FUN_0097B880(source, unk24, this) : 0;
        Result* old = unk78;
        if (old && --old->refs <= 0) {
            old->FUN_0097B320();
            GMemory::Free(old);
        }
        GASStringNode* node = name;
        unk78 = handle;
        if (--node->refs == 0)
            node->FUN_009802B0();
    }
    return unk78;
}
