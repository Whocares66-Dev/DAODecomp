#include "GASObjectInterface.h"  // verified class header (tools/adopt.py)
struct GFxCharacter { virtual ~GFxCharacter(); int unk4[26]; };

struct GFxASCharacter : GFxCharacter, GASObjectInterface {};
template<class T> struct GRefCountBase { virtual ~GRefCountBase(); int unk4[3]; };
struct GASObject : GRefCountBase<GASObject>, GASObjectInterface {};
struct State { char pad[8]; char* unk08; char pad0c[12]; char* unk18; int unk1c; char* FUN_00983430(unsigned); };
struct RefThingCtor { char tag; GFxASCharacter* FUN_00982CA0(char*); GASObject* FUN_00983120(char*); };

void FUN_009333D0(char*, const char*);
void __fastcall FUN_00937C70(void*, GASObjectInterface*, void*, GASObjectInterface*);
// Removes a listener supplied as the first argument, reporting invalid arguments.
// FUNCTION: 0x00937E20
void FUN_00937E20(State* state) {
    if (state->unk1c < 1) {
        FUN_009333D0(state->unk18, "Error: KeyRemoveListener needs one Argument (the listener object)\n");
        return;
    }
    GASObject* a;
    if (*state->FUN_00983430(0) == 6)
        a = ((RefThingCtor*)state->FUN_00983430(0))->FUN_00983120(state->unk18);
    else a = 0;
    GFxASCharacter* b = ((RefThingCtor*)state->FUN_00983430(0))->FUN_00982CA0(state->unk18);
    GASObjectInterface* p; void* object;
    if (a != 0) { p = a; object = a; } else { p = b; object = b; }
    if (!p) {
        FUN_009333D0(state->unk18, "Error: KeyRemoveListener passed a NULL object; ignored\n");
        return;
    }
    FUN_00937C70(state->unk08 ? state->unk08 - 0x10 : 0, p, object, p);
}



