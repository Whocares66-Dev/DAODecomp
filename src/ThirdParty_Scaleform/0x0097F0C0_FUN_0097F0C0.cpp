class GFxASCharacter;
struct GFxHandler {
    char pad0[8];
    struct RefVTable { void (__thiscall *add)(GFxHandler*); void (__fastcall *release)(GFxHandler*, int); } *unk8;
    int unkC;
    struct CallVTable { void* pad[11]; bool (__thiscall *call)(void*, int, unsigned*, int); } *unk10;
};
struct GFxCharacterVTable { void* pad0[54]; GFxHandler* (__thiscall *get)(GFxASCharacter*); void* padDC[4]; unsigned (__thiscall *flags)(GFxASCharacter*); };
class GFxASCharacter {
public:
    GFxCharacterVTable* table;
    int FUN_0097ED00(unsigned*);
    bool FUN_0097F0C0(int, unsigned*, int);
};
extern bool __cdecl FUN_0097BA20(unsigned*, int);
// Tests a character flag and otherwise delegates to its handler.
// FUNCTION: 0x0097F0C0
bool GFxASCharacter::FUN_0097F0C0(int a, unsigned* b, int c) {

    if (FUN_0097BA20(b, 0)) {
        GFxASCharacter* owner = (GFxASCharacter*)((char*)this - 0x6c);
        int index = owner->FUN_0097ED00(b);
        if (index != -1 && index <= 31 && ((1 << index) & owner->table->flags(owner))) return true;
    }
    GFxASCharacter* owner = (GFxASCharacter*)((char*)this - 0x6c);
    GFxHandler* handler = owner->table->get(owner);
    if (handler) {
        handler->unk8->add(handler);
        bool result = handler->unk10->call(&handler->unk10, a, b, c);
        handler->unk8->release(handler, 0);
        return result;
    }
    return false;
}

