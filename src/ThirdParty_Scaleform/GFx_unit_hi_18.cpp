// 0x009AE7B0 toggles the IME manager impl's flag at +0x24 and calls its
// virtual slot 25 (+0x64); gfx/GFxIMEManager.h has neither the field nor
// that slot yet.
typedef struct
{
    int pad[9];
    bool unk24;
} State;
typedef void(__thiscall *VirtualFunction)(void *, bool);
typedef struct
{
    VirtualFunction slots[26];
} VTable;
typedef struct
{
    VTable *vtable;
    int pad[4];
    State *unk14;
} Object;

// Toggles the state when it equals the argument, then invokes virtual slot
// 0x64.
// From src/ThirdParty_Scaleform/0x009AE7B0_FUN_009AE7B0.cpp
// FUNCTION: 0x009AE7B0
void __fastcall FUN_009AE7B0(Object *self, void *, bool value)
{
    if (self->unk14->unk24 == value)
    {
        self->unk14->unk24 = !self->unk14->unk24;
        self->vtable->slots[25](self, value);
    }
}
