#pragma once

#include "Fesl/FeslUnknown_0041CD10.h"
#include <stddef.h>

class TransactorImpl;

namespace Fesl
{

struct FeslAriesPacket;
class FeslUnknown_00432A00;

// 0x00424420 constructs the tag packet and its leading value subobject.
// 0x00424F10 allocates the 0x40-byte packet plus its text.
class FeslUnknown_0041F960
{
  public:
    FeslUnknown_0041F960();                                // 0x00424420
    FeslUnknown_0041F960(unsigned char *buffer, int size); // 0x00424460
    __forceinline explicit FeslUnknown_0041F960(const FeslUnknown_0041F960 &rhs) : value(rhs.value)
    {
        unk28 = rhs.unk28;
        unk2C = rhs.unk2C;
        unk24 = rhs.unk24;
        messageType = rhs.messageType;
        status = rhs.status;
        data = 0;
        length = 0;
        capacity = 0;
        unk1C = 0;
        last = 0;
        first = 0;
        chunkCount = 0;
        ownsChunks = false;
    }
    ~FeslUnknown_0041F960();                                            // 0x004244C0
    FeslUnknown_0041F960 &operator=(const FeslUnknown_0041F960 &other); // 0x0041F8D0
    bool HasError() const;                                              // 0x0041FCE0
    int GetStatus() const;                                              // 0x009601A0
    void FUN_0041F960();                                                // 0x0041F960
    unsigned FUN_0041F9C0(unsigned offset, unsigned size);              // 0x0041F9C0
    void FUN_0041FA20(size_t size);                                     // 0x0041FA20
    void FUN_0041FA90(unsigned size);                                   // 0x0041FA90
    void FUN_0041FB30();                                                // 0x0041FB30
    char *FUN_0041FB90(char *destination, int unused);                  // 0x0041FB90
    char *FUN_0041FBE0(char *destination, unsigned size);               // 0x0041FBE0
    unsigned char *FUN_0041FC40(const char *key);                       // 0x0041FC40
    unsigned char FUN_0041FC90(unsigned char *key);                     // 0x0041FC90
    void FUN_0041FCF0(const void *source, unsigned size);               // 0x0041FCF0
    bool FUN_0041FDE0(const char *key, unsigned char *out,
                      int size);                             // 0x0041FDE0
    void FUN_0041FE20();                                     // 0x0041FE20
    bool FUN_004202F0(const char *key, void *out, int size); // 0x004202F0

    int FUN_004244D0(unsigned size, const char *key);        // 0x004244D0
    char *FUN_00424530(char *output, unsigned size);         // 0x00424530
    void FUN_00424580(const char *key, int value);           // 0x00424580
    __int64 FUN_00424630(const char *key, __int64 fallback); // 0x00424630
    void FUN_00424690(const char *key, const char *value);   // 0x00424690
    void FUN_004247C0(const char *key, const unsigned char *bytes,
                      int count); // 0x004247C0

    void FUN_004248C0(const char *key, const char *value, int size); // 0x004248C0
    void FUN_004249C0(const char *key, const unsigned char *value,
                      unsigned size); // 0x004249C0

    bool HasChunks() const;

    __forceinline void SetMessageType(unsigned type)
    {
        messageType = type;
    }
    __forceinline char *GetData() const
    {
        return data;
    }
    __forceinline unsigned GetLength() const
    {
        return length;
    }
    __forceinline int GetUnk24() const
    {
        return unk24;
    }
    __forceinline void SetUnk24(int value)
    {
        unk24 = value;
    }
    __forceinline void SetUnk28(int value)
    {
        unk28 = value;
    }
    __forceinline int GetUnk28() const
    {
        return unk28;
    }
    __forceinline int GetMessageType() const
    {
        return messageType;
    }
    __forceinline unsigned GetFlags() const
    {
        return unk1C;
    }
    __forceinline void SetFlags(unsigned flags)
    {
        unk1C = flags;
    }
    __forceinline int GetStatusValue() const
    {
        return status;
    }
    __forceinline void SetStatus(int value)
    {
        status = value;
    }
    __forceinline void AttachBuffer(char *buffer, unsigned size)
    {
        FUN_0041F960();
        data = buffer;
        capacity = size;
        chunkCount = 1;
    }
    __forceinline void AttachBuffer(char *buffer)
    {
        FUN_0041F960();
        data = buffer;
        chunkCount = 1;
    }
    __forceinline void AttachBufferCapFirst(char *buffer, unsigned size)
    {
        FUN_0041F960();
        capacity = size;
        data = buffer;
        chunkCount = 1;
    }

  private:
    friend class ::TransactorImpl;     // 0x00430D70 fills a reply packet's fields directly
    friend class FeslUnknown_00432A00; // 0x00434530 measures `data` directly (the accessor schedules differently)
    friend unsigned char FUN_004208C0(FeslAriesPacket *out,
                                      FeslUnknown_0041F960 *source); // 0x004208C0

    struct Chunk
    {
        unsigned size;
        unsigned used;
        Chunk *next;
        bool RemoveFromChain(FeslUnknown_0041F960 *owner, unsigned char *key);
    };

    unsigned GetSize() const;

    FeslUnknown_0041CD10 value;
    char *data;
    unsigned capacity;
    unsigned length;
    unsigned messageType; // +0x18
    int unk1C;
    int status;
    int unk24, unk28;
    char unk2C;
    Chunk *first;
    Chunk *last;
    int chunkCount;
    bool ownsChunks;
};

typedef char FeslUnknown_0041F960_size[sizeof(FeslUnknown_0041F960) == 0x40 ? 1 : -1];

} // namespace Fesl
