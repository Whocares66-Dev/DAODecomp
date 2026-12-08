#pragma once
// Drafted by tools/gen_headers.py for Gff4::GenericRef: verify and fix; every
// line is from what matched files prove. sizeof 0x10 (structs.csv / matched
// files), 0 virtual slots own, 0 overrides.
#include <stddef.h>
#include <string>
class Block;

namespace ECBase
{
class ECString;
}

namespace Gff4
{
class GenericRef
{
  public:
    float GetFloat();                                 // 0x00702840
    int GetInt32();                                   // 0x00702870
    StructReader *GetStructReader(StructReader *out); // 0x004D53E0
    ECBase::ECString GetWideString();                 // 0x00702560
    void SetFloat(float value);                       // 0x00702800
    void SetInt32(int value);                         // 0x007027C0
    void SetUInt32(unsigned int value);               // 0x00702B80
    void SetWideString(ECBase::ECString value);       // 0x00702AC0

    Block *block;           // +0x0
    unsigned int imageSize; // +0x4
    unsigned int a;         // +0x8
    unsigned int typeIndex; // +0xC
};
} // namespace Gff4
