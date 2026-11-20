// Scaleform: walks the list at +0xa18 for the given id, passing each entry found to FUN_0094E5F0 with this.

// Stand-in for the entry found: the callee takes it in ecx (this) and one stack argument, ret 4.
struct GFxUnkNode {
    void FUN_0094E5F0(void* arg);
};

// Iterator object (20 bytes): FUN_009568F0 is its constructor (list head, id).
struct Obj { int unk0, unk4, unk8, unkC; Obj(int value); };
struct FUN_009568F0 : Obj {
    int unk10;
    FUN_009568F0(int value, int field);
};

// The iterator's next-entry and release functions: the iterator comes in ecx, no stack arguments.
void* __fastcall FUN_00956910(FUN_009568F0* it);
void __fastcall FUN_00956810(FUN_009568F0* it);

// Stand-in owner: +0xa18 is the list the iterator walks.
struct FUN_00958000_Owner {
    char pad0[0xa18];
    char list[0x10];

    void FUN_00958000(int param);
};

// FUNCTION: 0x00958000
void FUN_00958000_Owner::FUN_00958000(int param)
{
    FUN_009568F0 it((int)&list, param);
    GFxUnkNode* node = (GFxUnkNode*)FUN_00956910(&it);
    while (node != 0) {
        node->FUN_0094E5F0(this);
        node = (GFxUnkNode*)FUN_00956910(&it);
    }
    FUN_00956810(&it);
}
