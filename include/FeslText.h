#pragma once
// sizeof 0x40 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>

class FeslText
{
  public:
    FeslText();                      // 0x0041E120 (folded ICF body: clears the first byte)
    FeslText *Set(const char *text); // 0x0041E130
    FeslText &operator=(const FeslText &other)
    {
        Set(other.buf);
        return *this;
    }

    char buf[64]; // +0x0
};
typedef char FeslText_off_buf[offsetof(FeslText, buf) == 0x0 ? 1 : -1];
typedef char FeslText_size[sizeof(FeslText) == 0x40 ? 1 : -1];
