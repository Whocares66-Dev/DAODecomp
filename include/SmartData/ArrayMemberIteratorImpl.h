#pragma once
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "SmartData/Attribute.h"
#include "SmartData/MemberIteratorImpl.h"
#include "TlkString.h"

#include "AbilityInstance.h"

namespace SmartData
{
typedef Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification> StringAttribute;
typedef ECBase::ECDynArray<StringAttribute> StringArray;
typedef Attribute<int, NoMemberLookup, InternalStorage, ObserverNotification> IntAttribute;
typedef ECBase::ECDynArray<IntAttribute> IntArray;
typedef Attribute<AbilityInstance *, PointerMemberLookup, InternalStorage, ObserverNotification> AbilityAttribute;
typedef ECBase::ECDynArray<AbilityAttribute> AbilityArray;
typedef Attribute<bool, NoMemberLookup, InternalStorage, ObserverNotification> BoolAttribute;
typedef ECBase::ECDynArray<BoolAttribute> BoolArray;
typedef Attribute<TlkString, NoMemberLookup, InternalStorage, ObserverNotification> TlkAttribute;
typedef ECBase::ECDynArray<TlkAttribute> TlkArray;
typedef Attribute<unsigned int, NoMemberLookup, InternalStorage, ObserverNotification> UIntAttribute;
typedef ECBase::ECDynArray<UIntAttribute> UIntArray;
typedef SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                             SmartData::ObserverNotification>
    FloatAttribute;
typedef ECBase::ECDynArray<FloatAttribute> FloatArray;
typedef SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage,
                             SmartData::ObserverNotification>
    ShortAttribute;
typedef ECBase::ECDynArray<ShortAttribute> ShortArray;
} // namespace SmartData
typedef SmartData::ShortArray Arr;
