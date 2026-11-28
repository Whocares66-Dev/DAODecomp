#pragma once

#include <stddef.h>

namespace Fesl
{

// Growable character storage. Allocation site 0x004361C0 uses 0x10 bytes;
// 0x00425AB0 passes this object directly to the release method.
class FeslUnknown_00425940
{
  public:
    void FUN_00425940(); // 0x00425940
    FeslUnknown_00425940 *FUN_00425AB0(const char *begin,
                                       const char *end); // 0x00425AB0
    FeslUnknown_00425940 *FUN_0042A250(const char *begin,
                                       const char *end); // 0x0042A250

  private:
    void *FUN_00421550(size_t size); // 0x00421550

    __forceinline void Erase(char *dest, char *begin, char *end);

    char *first;
    char *last;
    char *end;
    char pad0C[4];
};

typedef char FeslUnknown_00425940Size[sizeof(FeslUnknown_00425940) == 0x10 ? 1 : -1];

} // namespace Fesl
