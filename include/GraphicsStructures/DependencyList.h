#pragma once
// GraphicsStructures::DependencyList, read from the exe. Size 0x44, no vftable.
//   +0x00 ECHashMap<const wchar_t*, DependencyEntry>  (0x34 bytes): constructor
//   0x005796A0 builds the hash base with
//         0x00577ED0 (stdext::_Hash: comparator +0, list +4 (head from _Buynode
//         at +8, size +0xC), bucket vector +0x10 built by _Construct_n(9) and
//         mask/maxidx +0x20/+0x24 = 1, i.e. the standard 0x28-byte
//         stdext::hash_map), then stores the ECHashMap defaults it adds: +0x28
//         key 0, +0x2C value.data 0, +0x30 value.offset -1. The lookup
//         operator[] 0x005AC340 returns node+0xC (a list node is next, prev,
//         key, value) and inserts a value built as (0, -1).
//   +0x34 ECDynArray<Resources> (16 bytes: the ctor 0x00577F50 with 0 and
//   Load's push_back 0x005ABD70 of a Resources).
// Load 0x005AC3D0 reads a GFF4 resource (list of structs: name string ptr at
// field 0x61A9, a list at 0x61AA), fills the map and appends the resource.
#include "ECBase/ECHashMap.h"
#include "ECBase/ECDynArray.h"
#include "Resources.h"
#include <stddef.h>

// Value of the map, as Load fills it: a char pointer and an offset (the default
// is {0, -1}).
struct DependencyEntry
{
    const char *data;    // +0x0
    unsigned int offset; // +0x4
    DependencyEntry() : data(0), offset(0xFFFFFFFF)
    {
    }
};

namespace GraphicsStructures
{
class DependencyList
{
  public:
    ~DependencyList();           // 0x00577140
    DependencyList();            // 0x005796A0
    bool Load(const ECBase::ECString &name); // 0x005AC3D0 (ret 4)
    DependencyEntry FindNoCase(
        const ECBase::ECString &key); // 0x005ABB60 (ret 8: hidden DependencyEntry* out, const
                                      // ECString& key; addr-lib misnames as Animation::FindNoCase)

    typedef ECBase::ECHashMap<const wchar_t *, DependencyEntry> DependencyMap;
    DependencyMap dependencies;              // +0x0
    ECBase::ECDynArray<Resources> resources; // +0x34

  private:
    DependencyMap::Cursor FindDependency(const wchar_t *const &key); // 0x005ABAF0
};
} // namespace GraphicsStructures
typedef char GraphicsStructures__DependencyList_off_dependencies
    [offsetof(GraphicsStructures::DependencyList, dependencies) == 0x0 ? 1 : -1];
typedef char GraphicsStructures__DependencyList_off_resources
    [offsetof(GraphicsStructures::DependencyList, resources) == 0x34 ? 1 : -1];
typedef char GraphicsStructures__DependencyList_size[sizeof(GraphicsStructures::DependencyList) == 0x44 ? 1 : -1];
