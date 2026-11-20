struct Object;
struct Dispatch { void* unk0; void (__fastcall *release)(Object*, int); };
struct Object { int unk0; int unk4; Dispatch* unk8; };
struct State { Object* unk0; Object* unk4; unsigned char unk8; };

// Releases the two owned objects and clears their pointers.
// FUNCTION: 0x00980BF0
void __fastcall FUN_00980BF0(State* state)
{
    if (!(state->unk8 & 2) && state->unk0)
        state->unk0->unk8->release(state->unk0, 0);
    state->unk0 = 0;
    if (!(state->unk8 & 1) && state->unk4)
        state->unk4->unk8->release(state->unk4, 0);
    state->unk4 = 0;
}
