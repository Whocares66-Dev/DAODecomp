#pragma once
#include "ECBase/ECString.h"
#include "ECBase/ECHashMap.h"
template <class T, class K> class IdMap;
namespace SmartData
{
// The member lookup of attributes holding a table of member attributes keyed by
// the CRC of the member name (SmartObject's table). Both are out of line:
// FindMember 0x004072F0 (cdecl) returns the attribute for the id or the shared
// null attribute; GetMemberName 0x00407350 (thiscall on the empty lookup: the
// attribute's GetMemberName 0x00408260 passes ecx = this + 0xC; ret 8, ecx
// unused) reads the global name table s_memberNames (id -> name, DAT_00C3256C: an IdMap, built by IdMap's
// constructor 0x00506BD0 and destroyed by its destructor 0x00506970 through the atexit stub 0x00AD62C0).
template <class T> class NamedMemberLookup
{
  public:
    static void *__cdecl FindMember(T *members, unsigned int id);
    ECBase::ECString *GetMemberName(T *members, unsigned int id);
    static IdMap<ECBase::ECString, unsigned int> s_memberNames;
};
} // namespace SmartData
