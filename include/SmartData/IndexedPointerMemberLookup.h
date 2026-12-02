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

// A pointer-valued attribute (Attribute<Backpack *, IndexedPointerMemberLookup>):
// the same lookup over the pointed-to collection. Its own class, no base: the
// exe's RTTI has IndexedPointerMemberLookup<Backpack *> and no
// IndexedPointerMemberLookup<Backpack> (0x0073F870 GetMemberName).
template <class A> class IndexedPointerMemberLookup<A *>
{
  public:
    void *GetMemberName(A *object, unsigned int index);
};
} // namespace SmartData
