#pragma once

#include "Fesl/FeslUnknown_0041CD10.h"
#include <stddef.h>

class TransactorImpl;
class OnlineFeatures;

namespace Fesl
{

struct FeslAriesPacket;
class ConnectionState10;

// 0x00424420 constructs the tag packet and its leading value subobject.
// 0x00424F10 allocates the 0x40-byte packet plus its text.
class TxnPacket
{
  public:
    enum RequiredState
    {
        Connected = 3,
        Ready = 4
    };

    TxnPacket();                       // 0x00424420
    TxnPacket(char *buffer, int size); // 0x00424460
    __forceinline explicit TxnPacket(const TxnPacket &rhs) : value(rhs.value)
    {
        requiredState = rhs.requiredState;
        encrypted = rhs.encrypted;
        transactionId = rhs.transactionId;
        messageType = rhs.messageType;
        status = rhs.status;
        data = 0;
        length = 0;
        capacity = 0;
        flags = 0;
        last = 0;
        first = 0;
        chunkCount = 0;
        ownsChunks = false;
    }
    ~TxnPacket();                                              // 0x004244C0
    TxnPacket &operator=(const TxnPacket &other);              // 0x0041F8D0
    bool HasError() const;                                     // 0x0041FCE0
    int GetStatus() const;                                     // 0x009601A0
    void Reset();                                              // 0x0041F960
    unsigned FUN_0041F9C0(unsigned offset, unsigned size);     // 0x0041F9C0
    void FUN_0041FA20(size_t size);                            // 0x0041FA20
    void FUN_0041FA90(unsigned size);                          // 0x0041FA90
    void FUN_0041FB30();                                       // 0x0041FB30
    char *FUN_0041FB90(char *destination, int unused);         // 0x0041FB90
    char *GetTxnName(char *destination, unsigned size);        // 0x0041FBE0
    const char *Find(const char *key) const;                   // 0x0041FC40
    unsigned char Delete(const char *key);                     // 0x0041FC90
    void AppendData(const void *source, unsigned size);        // 0x0041FCF0
    int GetNumber(const char *key, int fallback) const;
    bool GetString(const char *key, char *out, int size);      // 0x0041FDE0
    void Clear();                                              // 0x0041FE20
    bool GetBinaryField(const char *key, char *out, int size); // 0x004202F0

    int Reserve(unsigned size, const char *key);            // 0x004244D0
    char *FormatDebugString(char *output, unsigned size);   // 0x00424530
    void SetNumber(const char *key, int value);             // 0x00424580
    __int64 GetNumber64(const char *key, __int64 fallback); // 0x00424630
    void SetString(const char *key, const char *value);     // 0x00424690
    void SetBinary(const char *key, const unsigned char *bytes,
                   int count); // 0x004247C0

    void FUN_004248C0(const char *key, const char *value, int size); // 0x004248C0
    void SetBinaryField(const char *key, const unsigned char *value,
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
    int GetTransactionId() const
    {
        return transactionId;
    }
    void SetTransactionId(int value)
    {
        transactionId = value;
    }
    void SetRequiredState(RequiredState value)
    {
        requiredState = value;
    }
    RequiredState GetRequiredState() const
    {
        return requiredState;
    }
    __forceinline int GetMessageType() const
    {
        return messageType;
    }
    __forceinline unsigned GetFlags() const
    {
        return flags;
    }
    __forceinline void SetFlags(unsigned value)
    {
        flags = value;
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
        Reset();
        data = buffer;
        capacity = size;
        chunkCount = 1;
    }
    __forceinline void AttachBuffer(char *buffer)
    {
        Reset();
        data = buffer;
        chunkCount = 1;
    }
    __forceinline void AttachBufferCapFirst(char *buffer, unsigned size)
    {
        Reset();
        capacity = size;
        data = buffer;
        chunkCount = 1;
    }

  private:
    friend class ::TransactorImpl;  // 0x00430D70 fills a reply packet's fields directly
    friend class ::OnlineFeatures;  // 0x00478AE0 measures `data` directly (the accessor schedules differently)
    friend class ConnectionState10; // 0x00434530 measures `data` directly (the accessor schedules differently)
    friend unsigned char FUN_004208C0(FeslAriesPacket *out,
                                      TxnPacket *source); // 0x004208C0

    struct Chunk
    {
        unsigned size;
        unsigned used;
        Chunk *next;
        __forceinline char *Data()
        {
            return reinterpret_cast<char *>(this + 1);
        }
        bool RemoveFromChain(TxnPacket *owner, const char *key);
    };

    unsigned GetSize() const;

    EndpointAddress value;
    char *data;
    unsigned capacity;
    unsigned length;
    unsigned messageType; // +0x18
    int flags;
    int status;
    int transactionId;           // +0x24
    RequiredState requiredState; // +0x28: checked against ConnectionStateNotifier before sending
    char encrypted;
    Chunk *first;
    Chunk *last;
    int chunkCount;
    bool ownsChunks;
};

} // namespace Fesl
