#pragma once
#include "ECBase/ECString.h"
#include <string>
#include <stddef.h>

class LocalString
{
  public:
    ECBase::ECString text; // +0x0
    int buffer;            // +0x1C
};
typedef char LocalString_off_text[offsetof(LocalString, text) == 0x0 ? 1 : -1];
typedef char LocalString_off_buffer[offsetof(LocalString, buffer) == 0x1C ? 1 : -1];
