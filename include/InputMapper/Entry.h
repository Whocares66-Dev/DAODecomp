#pragma once

#include "ECBase/ECString.h"

namespace InputMapper {
// One mapping: the key word and state it answers to, its message text, and whether modifiers are ignored. 0x28 bytes
// (constructor 0x0087B630). The text is the engine's string (copied through 0x004C2510).
class Entry {
public:
    Entry(unsigned int w, unsigned int s, ECBase::ECString t, bool ignore);
    unsigned int word;
    unsigned int state;
    ECBase::ECString text;
    bool ignoreModifiers;
};
}
