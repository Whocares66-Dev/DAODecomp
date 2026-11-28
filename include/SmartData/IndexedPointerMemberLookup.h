#pragma once
namespace SmartData
{
// the member lookup over an array of pointers
// (Attribute<ECDynArray<PRCInstalledContent*>, IndexedPointerMemberLookup, ...>
// 0x004AB920 GetMemberName; CCPlaceable and Store attributes). GetMemberName is
// one out-of-line body per array type: thiscall on the (empty) lookup, the
// array unused, the index as text in a function-local string.
template <class A> class IndexedPointerMemberLookup
{
  public:
    void *GetMemberName(A *array, unsigned int index);
    int GetMemberId(void *name); // 0x007268E0: the name text as a signed number
};

// A pointer-valued attribute delegates lookup to the pointed-to collection.
template <class A> class IndexedPointerMemberLookup<A *> : public IndexedPointerMemberLookup<A>
{
};
} // namespace SmartData
