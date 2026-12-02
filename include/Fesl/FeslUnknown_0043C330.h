#pragma once
#include "Fesl/FeslDateTime.h"
#include <EASTL/string.h>
#include <EASTL/vector_map.h>

namespace Fesl
{
// 0x0043C100 copies the string map, 32-byte name and display-name pointer.
// The deleting destructor installs the single-slot table 0x00AE56F8.
class FeslUnknown_00439950
{
  public:
    FeslUnknown_00439950();
    FeslUnknown_00439950 &operator=(const FeslUnknown_00439950 &); // 0x0043C190
    FeslUnknown_00439950(const FeslUnknown_00439950 &);            // 0x0043C100
    virtual ~FeslUnknown_00439950();
    eastl::vector_map<eastl::string, eastl::string> attributes;
    bool FUN_00439950(const char *, char *, unsigned); // 0x00439950
    void FUN_0043C1F0(const char *, const char *);     // 0x0043C1F0
    char name[32];
    eastl::string *displayName;
};

// 0x0043C3A0 copies the 0x78-byte mapped value of the inner vector_map.
class FeslUnknown_0043C3A0 : public FeslUnknown_00439950
{
  public:
    FeslUnknown_0043C3A0();
    FeslUnknown_0043C3A0(const FeslUnknown_0043C3A0 &); // 0x0043C3A0
    virtual ~FeslUnknown_0043C3A0();
    char key[32];
    int unk5C;
    int unk60;
    int unk64;
    FeslDateTime date;
    bool unk74;
};

// Table 0x00AE5758. The map at +0x40 stores 0x88-byte string/value pairs.
class FeslUnknown_0043C330 : public FeslUnknown_00439950
{
  public:
    FeslUnknown_0043C330();                                                  // 0x0043C330
    FeslUnknown_0043C330(const FeslUnknown_0043C330 &);                      // 0x00440760
    virtual ~FeslUnknown_0043C330();                                         // 0x0043CE70
    FeslUnknown_0043C3A0 *FUN_00437BF0(int index);                           // 0x00437BF0
    FeslUnknown_0043C3A0 *FUN_00439AD0(const char *key);                     // 0x00439AD0
    bool FUN_00439A80(int index, const char *key, char *out, unsigned size); // 0x00439A80
    void FUN_00440D80(const FeslUnknown_0043C3A0 &);                         // 0x00440D80
    int unk3C;
    eastl::vector_map<eastl::string, FeslUnknown_0043C3A0> entries;
};
typedef eastl::vector_map<eastl::string, FeslUnknown_0043C330> GroupMap;
typedef char InnerValueSize[sizeof(FeslUnknown_0043C3A0) == 0x78 ? 1 : -1];
typedef char OuterValueSize[sizeof(FeslUnknown_0043C330) == 0x54 ? 1 : -1];
typedef char GroupRecordSize[sizeof(GroupMap::value_type) == 0x64 ? 1 : -1];
} // namespace Fesl
