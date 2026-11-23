#include "../../include/SmartData/ArrayMemberIteratorImpl.h"
#include "ECBase/ECDynArray.h"


// From src/Data/0x005DFF20_SmartData_ArrayMemberIteratorImpl_IsValid.cpp
// FUNCTION: 0x005DFF20
template<> int SmartData::ArrayMemberIteratorImpl<SmartData::StringArray>::IsValid()
{
    if (index >= 0) {
        int first = (int)container->first;
        int count = (first == 0) ? 0 : ((int)container->last - first) / 0x28;
        if (index < count)
            return 1;
    }
    return 0;
}

// From src/Data/0x005E0040_SmartData_ArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x005E0040
template<> void* SmartData::ArrayMemberIteratorImpl<SmartData::StringArray>::GetValue()
{
    return (void*)&(*container)[index];
}

// From src/Data/0x005E0700_SmartData_ArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x005E0700
template<> void* SmartData::ArrayMemberIteratorImpl<SmartData::IntArray>::GetValue()
{
    return (void*)&(*container)[index];
}

// From src/Data/0x0062BB90_SmartData_ArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x0062BB90
template<> void* SmartData::ArrayMemberIteratorImpl<SmartData::AbilityArray>::GetValue()
{
 return (void*)&(*container)[index];
}

// From src/Data/0x00633600_SmartData_ArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x00633600
template<> void* SmartData::ArrayMemberIteratorImpl<SmartData::BoolArray>::GetValue()
{
 return (void*)&(*container)[index];
}

// From src/Data/0x006B0170_SmartData_ArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x006B0170
template<> void* SmartData::ArrayMemberIteratorImpl<Arr>::GetValue() { return (void*)&(*container)[index]; }

// From src/Data/0x006B01A0_SmartData_ArrayMemberIteratorImpl_IsValid.cpp
// FUNCTION: 0x006B01A0
template<> int SmartData::ArrayMemberIteratorImpl<SmartData::IntArray>::IsValid()
{
    if (index >= 0) {
        int first = (int)container->first;
        int count = (first == 0) ? 0 : ((int)container->last - first) >> 4;
        if (index < count)
            return 1;
    }
    return 0;
}

// From src/Data/0x006F0D80_SmartData_ArrayMemberIteratorImpl_IsValid.cpp
// FUNCTION: 0x006F0D80
template<> int SmartData::ArrayMemberIteratorImpl<SmartData::TlkArray>::IsValid()
{
    if (index >= 0) {
        int first = (int)container->first;
        int count = (first == 0) ? 0 : ((int)container->last - first) / 0x34;
        if (index < count)
            return 1;
    }
    return 0;
}

// From src/Data/0x006F0E70_SmartData_ArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x006F0E70
template<> void* SmartData::ArrayMemberIteratorImpl<SmartData::TlkArray>::GetValue()
{
    return (void*)&(*container)[index];
}

// From src/Data/0x0076A270_SmartData_ArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x0076A270
template<> void* SmartData::ArrayMemberIteratorImpl<SmartData::UIntArray>::GetValue()
{
    return (void*)&(*container)[index];
}

// From src/Data/0x007B6820_SmartData_ArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x007B6820
template<> void* SmartData::ArrayMemberIteratorImpl<SmartData::FloatArray>::GetValue()
{
 return (void*)&(*container)[index];
}

namespace SmartData {
template<class T> int ArrayMemberIteratorImpl<T>::IsValid() { if(index >= 0 && index < (int)container->size()) return 1; return 0; }
template class ArrayMemberIteratorImpl<StringArray>;
template class ArrayMemberIteratorImpl<IntArray>;
template class ArrayMemberIteratorImpl<AbilityArray>;
template class ArrayMemberIteratorImpl<BoolArray>;
template class ArrayMemberIteratorImpl<TlkArray>;
template class ArrayMemberIteratorImpl<UIntArray>;
template class ArrayMemberIteratorImpl<FloatArray>;
template class ArrayMemberIteratorImpl<ShortArray>;
}
