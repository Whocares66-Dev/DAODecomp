void __fastcall FUN_00A0FD00(void* self);

// Tail-call thunk forwarding to FUN_00A0FD00 (releases archive buffers and wrapped object).
// FUNCTION: 0x00A0FDA0
void __fastcall FUN_00A0FDA0(void* self)
{
    FUN_00A0FD00(self);
}
