#pragma once

namespace Fesl
{

// Two bounded texts copied together by 0x00431300; SessionSettings's constructor (0x004322F0) copies one into
// its +0x08 (name, shortName).
struct SessionNames
{
    SessionNames &operator=(const SessionNames &other); // 0x00431300

    char text[0x400];
    char shortText[0x40]; // +0x400
};

typedef char SessionNames_size[sizeof(SessionNames) == 0x440 ? 1 : -1];

} // namespace Fesl
