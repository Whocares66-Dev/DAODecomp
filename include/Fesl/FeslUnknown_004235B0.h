#pragma once

#include "Fesl/FeslUnknown_00423600.h"

namespace Fesl
{

// 0x00423500 invokes the second slot for each non-null entry. Its table is 0x00AE1A8C (folded with
// FeslUnknown_0041D440's): the inline destructor, then OnValueChanged (handler 14 registers its +0x10 base).
class FeslUnknown_004235B0Listener
{
  public:
    virtual ~FeslUnknown_004235B0Listener()
    {
    }
    virtual void OnValueChanged(int value, int context, int arg) = 0;
};

// Vftable 0x00AE32A4, inline table+0x08, eight entries of eight bytes.
class FeslUnknown_004235B0 : public FeslUnknown_00423600
{
  public:
    FeslUnknown_004235B0();

    virtual int GetValue() const;
    virtual void FUN_00423500(int value, int arg); // 0x00423500
    virtual void FUN_00423550(FeslUnknown_004235B0Listener *listener,
                              int arg);                                // 0x00423550
    virtual void FUN_00423580(FeslUnknown_004235B0Listener *listener); // 0x00423580

    static void operator delete(void *memory);

  private:
    struct Entry
    {
        FeslUnknown_004235B0Listener *listener;
        int context;

        __forceinline Entry() : listener(0), context(0)
        {
        }
    };

    int currentValue;
    Entry entries[8];
};

typedef char FeslUnknown_004235B0_size[sizeof(FeslUnknown_004235B0) == 0x48 ? 1 : -1];

FeslUnknown_004235B0 *FUN_00423620(); // 0x00423620: allocates and constructs one (TransactorImpl's +0x33C0)

} // namespace Fesl
