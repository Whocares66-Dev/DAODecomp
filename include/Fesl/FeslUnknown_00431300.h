#pragma once

namespace Fesl
{

// Two bounded texts copied together by 0x00431300; FeslUnknown_00432220's constructor (0x004322F0) copies one into
// its +0x08 (name, shortName).
struct FeslUnknown_00431300
{
    FeslUnknown_00431300 &operator=(const FeslUnknown_00431300 &other); // 0x00431300

    char text[0x400];
    char shortText[0x40]; // +0x400
};

typedef char FeslUnknown_00431300_size[sizeof(FeslUnknown_00431300) == 0x440 ? 1 : -1];

} // namespace Fesl
