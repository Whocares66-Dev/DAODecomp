// best attempt, score 8 (0 = match), GPT-6.1 Sol (Codex): Score 8: all 121 function bytes and generated EH handler bytes match; only two name-check failures remain at 0x00AC85E1 (_ehhandler) and 0x00BE3E40 (_ehfuncinfo), both rejected against empty library names. Conditional-capacity inline constructor preserves EH and final -1 state; user-constructed empty placement tag gives exact 8-byte frame. Plain placement/new/custom allocation/guards lost EH; constructor alone gave 119 bytes/frame4; extra reference tag gave frame12 and stores; empty tag with user ctor gave byte identity. Upper/lower target naming did not fix empty-name rejection; extern C lost EH. Suspect checker names_agree incorrectly rejects generated exception symbols for unnamed library rows. No supported semantic name proposal.
namespace OC3Ent { namespace Face {
void* __cdecl FxAlloc(unsigned int);
} }

// Placement construction tag; its temporary preserves the allocation expression's frame.
struct FxTag {
    FxTag() {}
};
__forceinline void* operator new(unsigned int, void* memory, FxTag) {
    return memory;
}
void operator delete(void*, void*, FxTag);

struct FxArray {
    int unk0;
    int unk4;
    int unk8;

    FxArray(unsigned initialCapacity = 0) : unk0(0), unk4(0), unk8(0) {
        if (initialCapacity)
            FUN_00A10B20(initialCapacity);
    }
    void FUN_00A10B20(int);
};
extern FxArray* DAT_00C4BD60;

// Allocates and initializes the shared container, then calls its capacity helper with 64.
// FUNCTION: 0x00A0DD00
void FUN_00A0DD00() {
    if (!DAT_00C4BD60) {
        DAT_00C4BD60 = (FxArray*)OC3Ent::Face::FxAlloc(sizeof(FxArray));
        new (DAT_00C4BD60, FxTag()) FxArray;
        DAT_00C4BD60->FUN_00A10B20(64);
    }
}
