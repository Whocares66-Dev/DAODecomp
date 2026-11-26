void __fastcall FUN_00A1BA10(void* self);

// Tail-call thunk forwarding to FUN_00A1BA10 (destroys an array of 0x48-byte records).
// FUNCTION: 0x00A1BE00
void __fastcall FUN_00A1BE00(void* self)
{
    FUN_00A1BA10(self);
}
