void __fastcall FUN_00A17350(void* self);

// Tail-call thunk forwarding to FUN_00A17350 (destroys an array of 12-byte FxName records).
// FUNCTION: 0x00A17720
void __fastcall FUN_00A17720(void* self)
{
    FUN_00A17350(self);
}
