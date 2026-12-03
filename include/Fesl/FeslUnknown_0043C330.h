#pragma once
#include "Fesl/FeslDateTime.h"
#include "Fesl/FeslUnknown_00439950.h"
#include <EASTL/string.h>
#include <EASTL/vector_map.h>

namespace Fesl
{
// 0x0043C3A0 copies the 0x78-byte mapped value of the inner vector_map.
class FeslUnknown_0043C3A0 : public FeslUnknown_00439950
{
  public:
    FeslUnknown_0043C3A0();
    FeslUnknown_0043C3A0(const FeslUnknown_0043C3A0 &); // 0x0043C3A0
    virtual ~FeslUnknown_0043C3A0();                    // 0x00439BC0
    char key[32];
    int points;
    int unk60;
    int count;
    FeslDateTime date;
    bool binary;
};

// Table 0x00AE5758. The map at +0x40 stores 0x88-byte string/value pairs.
class FeslUnknown_0043C330 : public FeslUnknown_00439950
{
  public:
    FeslUnknown_0043C330();                                                       // 0x0043C330
    FeslUnknown_0043C330(const FeslUnknown_0043C330 &);                           // 0x00440760
    virtual ~FeslUnknown_0043C330();                                              // 0x0043CE70
    FeslUnknown_0043C3A0 *FUN_00437BF0(int index);                                // 0x00437BF0
    FeslUnknown_0043C3A0 *FUN_00439AD0(const char *key);                          // 0x00439AD0
    bool GetEntryAttribute(int index, const char *key, char *out, unsigned size); // 0x00439A80
    void FUN_00440D80(const FeslUnknown_0043C3A0 &);                              // 0x00440D80
    int indexed;
    eastl::vector_map<eastl::string, FeslUnknown_0043C3A0> entries;
};
typedef eastl::vector_map<eastl::string, FeslUnknown_0043C330> GroupMap;
typedef char InnerValueSize[sizeof(FeslUnknown_0043C3A0) == 0x78 ? 1 : -1];
typedef char OuterValueSize[sizeof(FeslUnknown_0043C330) == 0x54 ? 1 : -1];
typedef char GroupRecordSize[sizeof(GroupMap::value_type) == 0x64 ? 1 : -1];
} // namespace Fesl
