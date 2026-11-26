// Copies 16 bytes from src into offset +0x48 of self when src is non-null.

struct FeslBlock16 {
    int a;
    int b;
    int c;
    int d;
};

struct FeslState {
    char pad0[0x48];
    FeslBlock16 data48;
};

// FUNCTION: 0x00436EC0
void __fastcall FUN_00436EC0(FeslState* self, int, const FeslBlock16* src)
{
    if (src != 0) {
        self->data48 = *src;
    }
}
