#include "SmartData/ObserverNotification.h"
#include "SmartData/Attribute.h"
#define vector msvc_vector
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#undef vector
#include "Messages/Observable.h"  // verified class header (tools/adopt.py)

namespace SmartData {
inline IAttribute::~IAttribute() {}


}

// FUNCTION: 0x00735990
template <>
SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage, SmartData::ObserverNotification>::~Attribute()
{
}

