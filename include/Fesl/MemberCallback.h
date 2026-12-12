#pragma once
#include <string.h>

namespace Fesl
{

class TxnPacket;
struct MemberCallback;
void __cdecl FUN_00431FA0(MemberCallback *, int, int); // 0x00431FA0

// The descriptor passed to the transaction callback queue in 0x00438420.
// 0x00438470 builds the same six-word descriptor on the stack.
struct MemberCallback
{
    typedef void(__cdecl *Dispatch)(MemberCallback *, int, int);
    typedef void(__cdecl *PacketDispatch)(MemberCallback *, TxnPacket *, int);
    typedef void(__cdecl *StatusDispatch)(MemberCallback *, TxnPacket *, const void *, unsigned);
    typedef void(__thiscall *Method)(void *, int, int);
    typedef void(__cdecl *PlainCallback)(int, int);
    typedef void(__cdecl *PacketPlainCallback)(TxnPacket *, int);
    typedef void(__cdecl *StatusPlainCallback)(TxnPacket *, const void *, unsigned);

    void Invoke(TxnPacket *fields, int status); // 0x004213E0

    MemberCallback()
    {
    }

    // A plain-function callback: the descriptor is cleared, then the function
    // goes in the first storage word (0x00424EC0, 0x00424F80).
    template <class Arg1, class Arg2> __forceinline explicit MemberCallback(void(__cdecl *callback)(Arg1, Arg2))
    {
        dispatch = 0;
        receiver = 0;
        memset(storage.words, 0, sizeof(storage.words));
        memcpy(storage.words, &callback, sizeof(callback));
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

    // Builds the descriptor in place: dispatch thunk, receiver, cleared words, then the member pointer
    // (the error-queue callbacks of 0x00439640, the transactor's 0x00438420 and 0x00438470).
    __forceinline MemberCallback(Dispatch d, void *owner, const void *cb, size_t sz)
    {
        dispatch = d;
        receiver = owner;
        memset(storage.words, 0, sizeof(storage.words));
        memcpy(storage.words, cb, sz);
    }

    template <class Receiver, class Context>
    __forceinline MemberCallback(Receiver *owner, void (Receiver::*callback)(TxnPacket *, Context *))
    {
        Init(FUN_00431FA0, owner, &callback, sizeof(callback));
    }

    template <class Receiver>
    __forceinline MemberCallback(Receiver *owner, void (Receiver::*callback)(TxnPacket *, int))
    {
        Init(FUN_00431FA0, owner, &callback, sizeof(callback));
    }

    union {
        struct
        {
            union {
                Dispatch dispatch;
                PacketDispatch packetDispatch;
                void(__cdecl *contextDispatch)(MemberCallback *, TxnPacket *, void *);
                StatusDispatch statusDispatch;
            };
            void *receiver;
            union {
                Method method;
                PlainCallback plain;
                PacketPlainCallback packetPlain;
                void(__cdecl *contextPlain)(TxnPacket *, void *);
                StatusPlainCallback statusPlain;
                unsigned words[4];
            } storage;
        };
        int rawWords[6];
    };
};

} // namespace Fesl

void __cdecl FUN_00437B40(Fesl::MemberCallback *callback, int status,
                          int value); // 0x00437B40
