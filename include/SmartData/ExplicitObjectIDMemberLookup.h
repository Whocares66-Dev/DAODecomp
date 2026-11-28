#pragma once
namespace SmartData
{
// the member lookup of an attribute holding an object id given explicitly
// (0x005D6400): GetMemberName is thiscall on the (empty) lookup
// (Attribute<unsigned int, ExplicitObjectIDMemberLookup>::GetMemberName
// 0x005D7060 passes this+0xC in ecx, &id and id), the first argument unused,
// the index as text in a function-local string
template <class T> class ExplicitObjectIDMemberLookup
{
  public:
    void *GetMemberName(void *array, T index);
};
} // namespace SmartData
