// Starts DirtySDK networking if the inner flag bit 0 at +0x12c is clear and NetConn is not open.

namespace DirtySDK {
int __cdecl NetConnStatus(int selector, int value, void* buffer, int length);
int __cdecl NetConnStartup(const char* params);
}

struct FeslInner {
    char pad0[0x12c];
    unsigned char flags12c;
};

struct FeslOuter {
    int unk0;
    FeslInner* unk4;
};

// FUNCTION: 0x00431F10
int __fastcall FUN_00431F10(FeslOuter* self)
{
    if ((self->unk4->flags12c & 1) == 0) {
        if (DirtySDK::NetConnStatus(0x6f70656e, 0, 0, 0) == 0) {
            return DirtySDK::NetConnStartup(0);
        }
    }
    return 0;
}
