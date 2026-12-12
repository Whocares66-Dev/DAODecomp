#pragma once

#include "Fesl/FeslUnknown_0041D1B0.h"
#include "Fesl/AllocatorImpl.h"
#include <stdio.h>
#include <stdlib.h>

namespace Fesl
{

class TxnPacket;

// Tag field selector at 0x00AE1A28. Its complete 0x4C-byte footprint
// runs from +0x44 to +0x90 in the constructor at 0x00426370.
class TagFieldReader : public Serializable
{
  public:
    // Stores in this order in both inlined copies (0x00422100, 0x00426370).
    __forceinline TagFieldReader()
    {
        suffix[0] = 0;
        prefix[0] = 0;
        owner = 0;
        count = 0;
    }

    virtual ~TagFieldReader();                    // scalar deleting 0x004224B0
    virtual int Serialize(TagArchive *archive);   // 0x0041CF20
    virtual int Deserialize(TagArchive *archive); // 0x0041D080
    virtual bool vf0C() const;
    virtual unsigned GetCount() const;
    virtual unsigned vf14() const;
    virtual unsigned GetKeyBufferSize() const; // 0x0041D1C0
    virtual unsigned GetValueBufferSize() const;
    virtual bool GetStringField(const char *key, char *out,
                                int size);                          // 0x00425DA0
    virtual int SetStringField(const char *key, const char *value); // 0x0041D1D0
    virtual bool GetBoolField(const char *key, char fallback);      // 0x00425DC0
    virtual int vf2C(const char *key, char value);
    virtual int GetIntField(const char *key, int fallback); // 0x00425DE0
    virtual int vf34(const char *key, int value);
    virtual __int64 GetInt64Field(const char *key, __int64 fallback); // 0x0042B920
    virtual int FUN_0041D1E0(int first, int second, int third);  // 0x0041D1E0
    virtual float GetFloatField(const char *key, float fallback); // 0x00425E50
    virtual int vf44(int first, int second, int third);
    virtual const char *GetPrefix() const; // 0x0041D2B0
    virtual bool ReadNextField(const char **input, char *output,
                               unsigned size); // 0x0041D2C0
    virtual int FUN_0041D1F0(int value);       // 0x0041D1F0
    virtual void vf54(int first, int second, int third, int fourth);
    virtual void vf58(TxnPacket *fields, const char *prefix,
                      const char *suffix); // no-op here (0x0048D0A0); derived selectors write their attributes

    void Init(TxnPacket *fields, const char *prefix,
              const char *suffix); // 0x0041D200
    bool ReadStringField(const char *key, char *out, int size,
                         bool raw);                               // 0x00422500
    bool ReadBoolField(const char *key, char fallback, bool raw); // 0x004225A0

    // The scalar deleting destructor (0x004224B0) frees through the FESL allocator.
    static __forceinline void operator delete(void *memory)
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        if (DAT_00C1D9E0)
            DAT_00C1D9E0->vf08_Free(memory, 0);
        else
            free(memory);
    }

  private:
    unsigned count;   // +0x04
    char suffix[32];  // +0x08
    char prefix[32];  // +0x28
    TxnPacket *owner; // +0x48
};

} // namespace Fesl
