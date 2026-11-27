#include "SmartData/IndexedMemberLookup.h"

#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "SmartData/Attribute.h"

class AbilityInstance;

namespace SmartData {
typedef ECBase::ECDynArray<Attribute<ECBase::ECString> > StringAttributes;
typedef ECBase::ECDynArray<Attribute<int> > IntAttributes;
typedef ECBase::ECDynArray<Attribute<AbilityInstance *, PointerMemberLookup> >
    AbilityAttributes;
typedef ECBase::ECDynArray<Attribute<bool> > BoolAttributes;
typedef ECBase::ECDynArray<Attribute<short> > ShortAttributes;
typedef ECBase::ECDynArray<Attribute<TlkString> > TlkStringAttributes;
typedef ECBase::ECDynArray<Attribute<unsigned int> > UnsignedAttributes;
typedef ECBase::ECDynArray<Attribute<float> > FloatAttributes;

// FUNCTION: 0x005DFE40
template <>
void *IndexedMemberLookup<StringAttributes>::GetMemberName(StringAttributes *,
                                                           int index) {
  static ECBase::ECString s_name;
  s_name.IntToWide(index);
  return &s_name;
}

// FUNCTION: 0x005E0620
template <>
void *IndexedMemberLookup<IntAttributes>::GetMemberName(IntAttributes *,
                                                        int index) {
  static ECBase::ECString s_name;
  s_name.IntToWide(index);
  return &s_name;
}

// FUNCTION: 0x0062BA80
template <>
void *IndexedMemberLookup<AbilityAttributes>::GetMemberName(AbilityAttributes *,
                                                            int index) {
  static ECBase::ECString s_name;
  s_name.IntToWide(index);
  return &s_name;
}

// FUNCTION: 0x006334F0
template <>
void *IndexedMemberLookup<BoolAttributes>::GetMemberName(BoolAttributes *,
                                                         int index) {
  static ECBase::ECString s_name;
  s_name.IntToWide(index);
  return &s_name;
}

// FUNCTION: 0x006B0060
template <>
void *IndexedMemberLookup<ShortAttributes>::GetMemberName(ShortAttributes *,
                                                          int index) {
  static ECBase::ECString s_name;
  s_name.IntToWide(index);
  return &s_name;
}

// FUNCTION: 0x006F0C70
template <>
void *
IndexedMemberLookup<TlkStringAttributes>::GetMemberName(TlkStringAttributes *,
                                                        int index) {
  static ECBase::ECString s_name;
  s_name.IntToWide(index);
  return &s_name;
}

// FUNCTION: 0x0076A180
template <>
void *
IndexedMemberLookup<UnsignedAttributes>::GetMemberName(UnsignedAttributes *,
                                                       int index) {
  static ECBase::ECString s_name;
  s_name.IntToWide(index);
  return &s_name;
}

// FUNCTION: 0x007B6710
template <>
void *IndexedMemberLookup<FloatAttributes>::GetMemberName(FloatAttributes *,
                                                          int index) {
  static ECBase::ECString s_name;
  s_name.IntToWide(index);
  return &s_name;
}
} // namespace SmartData
