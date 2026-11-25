#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#define vector ObserverVector
#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
#undef vector

inline SmartData::IAttribute::~IAttribute() {}

#include "SmartData/Attribute.h"

// FUNCTION: 0x00735860
template <>
SmartData::Attribute<unsigned char, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}

