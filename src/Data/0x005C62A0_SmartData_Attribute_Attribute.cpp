// Keep Observable's layout-compatible vector separate from the STL vector.
#include "SmartData/ObserverNotification.h"
#include "SmartData/Attribute.h"
#define vector ObservableVector
#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
#undef vector
#include "SmartData/IAttribute.h"

namespace SmartData {
inline IAttribute::~IAttribute() {}
class SmartObject;

}

// FUNCTION: 0x005C62A0
template <>
SmartData::Attribute<SmartData::SmartObject*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}
