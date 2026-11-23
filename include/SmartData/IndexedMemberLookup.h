#pragma once
// The member lookup of array attributes (Attribute<ECDynArray<T>, IndexedMemberLookup>): no data; the value of
// such an attribute is at +0xC, after IAttribute (+0) and ObserverNotification (+4), within its 0x1C bytes
// (CCCreature::classRanks, structs.csv).
namespace SmartData {
template<class T> class IndexedMemberLookup {};
}
