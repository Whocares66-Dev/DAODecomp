#pragma once

#include "Fesl/FeslUnknown_004226B0.h"
#include "Fesl/MemberCallback.h"
#include <stddef.h>

namespace Fesl
{

class FeslUnknown_0041F960;

// A pending transaction (0x5C bytes), kept in TransactorImpl's record array at
// +0x2C. 0x004305B0 fills one (callback at +0x20, context at +0x3C, state 1);
// 0x00425060 and the destructor 0x00426F60 clear it; 0x00422640 hands the
// response to its callback.
struct FeslUnknown_00422640
{
    // The vector's push_back (0x0042F740) constructs cleared records (the callbacks' storage first).
    __forceinline FeslUnknown_00422640()
    {
        memset(statusCallback.storage.words, 0, sizeof(statusCallback.storage.words));
        memset(callback.storage.words, 0, sizeof(callback.storage.words));
        state = 0;
        id = 0;
        response = 0;
        context = 0;
        unk50 = 0;
        block = 0;
        unk4C = 0;
        callback.Clear();
        statusCallback.Clear();
        debugError = 0;
    }
    ~FeslUnknown_00422640(); // 0x00426F60

    void Invoke(FeslUnknown_0041F960 *response);       // 0x00422640
    void FUN_00422670(FeslUnknown_0041F960 *response); // 0x00422670: hands the response to statusCallback
    bool HasCallback() const;                          // 0x0041D460: callback.dispatch or its first storage word set
    bool HasStatusCallback() const;                    // 0x0041D480: the same test on statusCallback

    __forceinline void Reset()
    {
        if (block)
            delete block;
        state = 0;
        id = 0;
        response = 0;
        context = 0;
        unk50 = 0;
        block = 0;
        unk4C = 0;
        callback.Clear();
        statusCallback.Clear();
        debugError = 0;
    }

    int id;                         // +0x00
    int state;                      // +0x04 (1 pending, 2 done)
    MemberCallback statusCallback;  // +0x08
    MemberCallback callback;        // +0x20
    FeslUnknown_0041F960 *response; // +0x38 (blocking requests)
    union {
        void *context;             // +0x3C
        unsigned char payload[16]; // +0x3C, Nonblock (0x00430840) copies up to 16 bytes
    };
    int unk4C;                   // +0x4C, the payload size
    int unk50;                   // +0x50
    FeslUnknown_004226B0 *block; // +0x54
    int debugError;              // +0x58
};

typedef char FeslUnknown_00422640_off_callback[offsetof(FeslUnknown_00422640, callback) == 0x20 ? 1 : -1];
typedef char FeslUnknown_00422640_off_block[offsetof(FeslUnknown_00422640, block) == 0x54 ? 1 : -1];
typedef char FeslUnknown_00422640_size[sizeof(FeslUnknown_00422640) == 0x5C ? 1 : -1];

} // namespace Fesl
