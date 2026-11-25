#pragma once
// The member lookup of array attributes (Attribute<ECDynArray<T>, IndexedMemberLookup>): no data; the value of
// such an attribute is at +0xC, after IAttribute (+0) and ObserverNotification (+4), within its 0x1C bytes
// (CCCreature::classRanks, structs.csv). GetMemberName: stdcall, the array unused, the index as text (0x005DFE40).
namespace SmartData {
template<class A> class IndexedMemberLookup {
public:
    static void* __stdcall GetMemberName(A* array, int index);
};
}
