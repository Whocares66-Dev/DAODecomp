#pragma once
#include "DirtySDK/TelemApi.h"

namespace DirtySDK
{
struct ProtoAriesRef;

struct TelemFilter
{
    int type;
    unsigned int module;
    unsigned int group;
};

struct TelemCallback
{
    void (*func)(TelemApiRef *, void *);
    void *userData;
};

// TelemApiCreate allocates the state, two text buffers and the event ring in one block.
struct TelemApiRef
{
    enum Flags
    {
        Empty = 1,
        Full = 2,
        Halted = 4
    };

    enum CallbackIndex
    {
        OnFull,
        OnEmpty,
        OnDrained,
        CallbackCount
    };

    typedef char TextBuffer[1024];

    ProtoAriesRef *proto; // +0x000
    int memGroup;
    char authText[128];
    unsigned addr; // +0x088
    int port;
    int active;
    int drainPending;
    char locale[4];          // +0x098
    char countryList[0x400]; // +0x09C
    int countryListed;       // +0x49C
    int unblock;
    int identPending;
    void (*identCallback)(TelemApiRef *, void *, int);
    void *identUser;
    unsigned startTime;
    unsigned lastFlush;
    char *formatBuf; // +0x4B8
    int formatBufSize;
    char *sendBuf; // +0x4C0
    int sendBufSize;
    char region;
    char anonymous;
    unsigned numFilters;        // +0x4CC
    TelemFilter filters[32];    // +0x4D0

    TelemCallback callbacks[CallbackCount]; // +0x650

    int overwrite;              // +0x668
    unsigned capacity;          // +0x66C
    unsigned head;              // +0x670
    unsigned tail;              // +0x674
    unsigned flags;             // +0x678
    unsigned threshold;         // +0x67C
    int flushInterval;          // +0x680
    TelemRecord *records;       // +0x684
    TextBuffer textBuffers[2];  // +0x688, +0xA88. The event ring starts at +0xE88.
};
} // namespace DirtySDK
