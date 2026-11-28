#pragma once
// The member lookup of array attributes (Attribute<ECDynArray<T>,
// IndexedMemberLookup>): no data; the value of such an attribute is at +0xC,
// after IAttribute (+0) and ObserverNotification (+4), within its 0x1C bytes
// (CCCreature::classRanks, structs.csv). GetMemberName: thiscall on the (empty)
// lookup, the array unused, the index as text (0x005DFE40, ret 8; its callers
// 0x005DFEC0 and 0x005E06E0 pass the lookup at this+0xC in ecx).
namespace SmartData
{
template <class A> class IndexedMemberLookup
{
  public:
    void *GetMemberName(A *array, int index);
};
} // namespace SmartData
