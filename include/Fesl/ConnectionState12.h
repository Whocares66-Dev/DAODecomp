#pragma once

#include "Fesl/ConnectionStateHandler.h"
#include "Fesl/FeslUnknown_00431710.h"
#include <stddef.h>

namespace Fesl
{
class TxnPacket;

// Handler 12 in 0x00432E20, allocated (0x60 bytes) at 0x0043308A, table 0x00AE4EA0.
// The scalar deleting destructor releases the record at +0x10.
class ConnectionState12 : public ConnectionStateHandler
{
  public:
    explicit __forceinline ConnectionState12(StateMachine *owner) : ConnectionStateHandler(owner)
    {
        record = 0;
        nameTransaction = 0;
        recordTransaction = 0;
        valueTransaction = 0;
        name[0] = 0;
    }
    // The OnActivate argument: 0x004334E0 and 0x004341F0 build one on the stack (type 6) and
    // pass it with key 12. kind 1 logs in with the record, kind 2 with the name.
    struct Activation
    {
        explicit __forceinline Activation(int kind) : type(6), kind(kind)
        {
        }
        int type;                    // 6
        int kind;                    // +0x04
        FeslUnknown_00431710 record; // +0x08
        char name[64];               // +0x54
    };

    virtual ~ConnectionState12();                          // 0x004337B0 (scalar deleting)
    virtual void OnActivate(int value);                    // 0x00436840
    virtual void OnDeactivate(unsigned nextKey);           // 0x00433D40
    virtual void vf40(const char *name);                   // 0x00436150
    virtual void vf44(const FeslUnknown_00431710 *source); // 0x00436140
    virtual void vf48(int value);                          // 0x004358F0
    virtual void vf4C();                                   // 0x00432C50
    virtual void vf50();                                   // 0x00431E30

    void FUN_00434880(TxnPacket *response, int unused);    // 0x00434880
    void FUN_00434950(TxnPacket *response, int unused);    // 0x00434950
    void FUN_00434A70(TxnPacket *response, int unused);    // 0x00434A70
    void FUN_00435730(const FeslUnknown_00431710 *source); // 0x00435730
    void FUN_00435840(const char *name);                   // 0x00435840
    void FUN_00436410(TxnPacket *response, int unused);    // 0x00436410

    FeslUnknown_00431710 *record; // +0x10
    int nameTransaction;          // +0x14, set by 0x00435840
    int recordTransaction;        // +0x18, set by 0x00435730
    int valueTransaction;         // +0x1C, set by 0x004358F0
    char name[64];                // +0x20
};

typedef char ConnectionState12_off_name[offsetof(ConnectionState12, name) == 0x20 ? 1 : -1];
typedef char ConnectionState12_size[sizeof(ConnectionState12) == 0x60 ? 1 : -1];
} // namespace Fesl
