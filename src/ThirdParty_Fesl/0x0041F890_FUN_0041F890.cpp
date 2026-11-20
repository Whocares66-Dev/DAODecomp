typedef struct { virtual void vfunction0(int); } Object;
extern struct { char pad0[0xd4]; Object* unkD4; } *DAT_00C1D9E4;

// Calls the first virtual function on the object at offset 0xd4 and clears the pointer.
// FUNCTION: 0x0041F890
void FUN_0041F890()
{
    Object** p = &DAT_00C1D9E4->unkD4;
    if (*p) (*p)->vfunction0(1);
    *p = 0;
}
