#pragma once
// The member lookup of an attribute holding an array of object ids
// (CCItem::runeSlots, Attribute<ECDynArray<unsigned int>,
// ObjectIDArrayMemberLookup>, constructed by 0x00635000): no data.
// GetMemberName (0x00631990, one body for the unsigned int array): thiscall on
// the lookup (Attribute::GetMemberName 0x00631A10 loads ecx = the attribute +
// 0xC before the call), the array unused, the index as text.
template <class T> class ObjectIDArrayMemberLookup
{
  public:
    void *GetMemberName(T *array, unsigned int index);
};
