#pragma once
#include <string.h>

namespace Fesl
{

class FeslUnknown_0041F960;
struct MemberCallback;
void __cdecl FUN_00431FA0(MemberCallback *, int, int); // 0x00431FA0

// The descriptor passed to the transaction callback queue in 0x00438420.
// 0x00438470 builds the same six-word descriptor on the stack.
struct MemberCallback
{
    typedef void(__cdecl *Dispatch)(MemberCallback *, int, int);
    typedef void(__thiscall *Method)(void *, int, int);
    typedef void(__cdecl *PlainCallback)(int, int);

    void FUN_004213E0(FeslUnknown_0041F960 *fields, int status); // 0x004213E0

    MemberCallback()
    {
    }

    // A plain-function callback: the descriptor is cleared, then the function
    // goes in the first storage word (0x00424EC0, 0x00424F80).
    __forceinline explicit MemberCallback(PlainCallback callback) : dispatch(0), receiver(0)
    {
        memset(storage.words, 0, sizeof(storage.words));
        storage.plain = callback;
    }

    __forceinline void Clear()
    {
        dispatch = 0;
        receiver = 0;
        memset(storage.words, 0, sizeof(storage.words));
    }

    // Clears the bound receiver and member pointer as one block, then the whole descriptor (the slots of 0x0042FA30).
    __forceinline void Reset()
    {
        memset(&receiver, 0, sizeof(receiver) + sizeof(storage));
        Clear();
    }

    __forceinline void Init(Dispatch d, void *owner, const void *cb, size_t sz)
    {
        MemberCallback temporary;
        memset(temporary.storage.words, 0, sizeof(temporary.storage.words));
        memcpy(temporary.storage.words, cb, sz);
        dispatch = d;
        receiver = owner;
        memcpy(storage.words, temporary.storage.words, sizeof(storage.words));
    }

    // Builds the descriptor in place: cleared words, dispatch thunk, receiver, then the member pointer
    // (the error-queue callbacks of 0x00439640).
    __forceinline MemberCallback(Dispatch d, void *owner, const void *cb, size_t sz)
    {
        memset(storage.words, 0, sizeof(storage.words));
        dispatch = d;
        receiver = owner;
        memcpy(storage.words, cb, sz);
    }

    template <class Receiver, class Context>
    __forceinline MemberCallback(Receiver *owner, void (Receiver::*callback)(FeslUnknown_0041F960 *, Context *))
    {
        Init(FUN_00431FA0, owner, &callback, sizeof(callback));
    }

    template <class Receiver>
    __forceinline MemberCallback(Receiver *owner, void (Receiver::*callback)(FeslUnknown_0041F960 *, int))
    {
        Init(FUN_00431FA0, owner, &callback, sizeof(callback));
    }

    Dispatch dispatch;
    void *receiver;
    union {
        Method method;
        PlainCallback plain;
        unsigned words[4];
    } storage;
};

typedef char MemberCallback_size[sizeof(MemberCallback) == 0x18 ? 1 : -1];

} // namespace Fesl

void __cdecl FUN_00437B40(Fesl::MemberCallback *callback, int status,
                          int value); // 0x00437B40
