#pragma once
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "SmartData/Attribute.h"
#include "SmartData/MemberIteratorImpl.h"
#include "TlkString.h"

class AbilityInstance;

namespace SmartData {
typedef Attribute<ECBase::ECString, NoMemberLookup, InternalStorage,
                  ObserverNotification>
    StringAttribute;
typedef ECBase::ECDynArray<StringAttribute> StringArray;
typedef Attribute<int, NoMemberLookup, InternalStorage, ObserverNotification>
    IntAttribute;
typedef ECBase::ECDynArray<IntAttribute> IntArray;
typedef Attribute<AbilityInstance *, PointerMemberLookup, InternalStorage,
                  ObserverNotification>
    AbilityAttribute;
typedef ECBase::ECDynArray<AbilityAttribute> AbilityArray;
typedef Attribute<bool, NoMemberLookup, InternalStorage, ObserverNotification>
    BoolAttribute;
typedef ECBase::ECDynArray<BoolAttribute> BoolArray;
typedef Attribute<TlkString, NoMemberLookup, InternalStorage,
                  ObserverNotification>
    TlkAttribute;
typedef ECBase::ECDynArray<TlkAttribute> TlkArray;
typedef Attribute<unsigned int, NoMemberLookup, InternalStorage,
                  ObserverNotification>
    UIntAttribute;
typedef ECBase::ECDynArray<UIntAttribute> UIntArray;
typedef Attribute<float, NoMemberLookup, InternalStorage, ObserverNotification>
    FloatAttribute;
typedef ECBase::ECDynArray<FloatAttribute> FloatArray;
typedef Attribute<short, NoMemberLookup, InternalStorage, ObserverNotification>
    ShortAttribute;
typedef ECBase::ECDynArray<ShortAttribute> ShortArray;
template <class T> class ArrayMemberIteratorImpl : public MemberIteratorImpl {
public:
  ArrayMemberIteratorImpl() {}
  virtual void MoveNext() { ++index; }
  virtual int IsValid();
  virtual unsigned int GetKey() { return index; }
  virtual void *GetValue();
  const T *container;
  int index;
};
} // namespace SmartData
typedef SmartData::ShortArray Arr;
