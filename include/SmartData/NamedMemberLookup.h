#pragma once
#include "ECBase/ECString.h"
#include "ECBase/ECHashMap.h"
namespace SmartData
{
// The member lookup of attributes holding a table of member attributes keyed by
// the CRC of the member name (SmartObject's table). Both are out of line:
// FindMember 0x004072F0 (cdecl) returns the attribute for the id or the shared
// null attribute; GetMemberName 0x00407350 (thiscall on the empty lookup: the
// attribute's GetMemberName 0x00408260 passes ecx = this + 0xC; ret 8, ecx
// unused) reads the global name table s_memberNames (id -> name, DAT_00C3256C).
template <class T> class NamedMemberLookup
{
  public:
    static void *__cdecl FindMember(T *members, unsigned int id);
    void *GetMemberName(T *members, unsigned int id);
    static ECBase::ECHashMap<unsigned int, ECBase::ECString> s_memberNames;
};
template <class T> ECBase::ECHashMap<unsigned int, ECBase::ECString> NamedMemberLookup<T>::s_memberNames;
} // namespace SmartData
