#pragma once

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
    virtual ~FeslUnknown_00439950();                               // 0x0043A4C0 (scalar deleting)
    eastl::vector_map<eastl::string, eastl::string> attributes;
    bool FUN_00439950(const char *, char *, unsigned); // 0x00439950
    void SetAttribute(const char *, const char *);     // 0x0043C1F0
    char name[32];
    eastl::string *displayName;
};
} // namespace Fesl
