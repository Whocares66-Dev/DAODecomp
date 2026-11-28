#pragma once

namespace Fesl
{

class FeslUnknown_0041F960;

// The descriptor passed to the transaction callback queue in 0x00438420.
// 0x00438470 builds the same six-word descriptor on the stack.
struct MemberCallback
{
    typedef void(__cdecl *Dispatch)(MemberCallback *, int, int);
    typedef void(__thiscall *Method)(void *, int, int);
    typedef void(__cdecl *PlainCallback)(int, int);

    void FUN_004213E0(FeslUnknown_0041F960 *fields, int status); // 0x004213E0

    Dispatch dispatch;
    void *receiver;
    union {
        Method method;
        PlainCallback plain;
    };
    unsigned unk0C;
    unsigned unk10;
    unsigned unk14;
};

typedef char MemberCallback_size[sizeof(MemberCallback) == 0x18 ? 1 : -1];

} // namespace Fesl

void __cdecl FUN_00437B40(Fesl::MemberCallback *callback, int status,
                          int value); // 0x00437B40
