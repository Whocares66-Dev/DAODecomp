#include "SmartData/Attribute.h"
namespace SmartData { class SmartObject; }

inline SmartData::IAttribute::~IAttribute() {}

// FUNCTION: 0x005C6250
template <>
SmartData::Attribute<SmartData::SmartObject*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(SmartObject* const& value)
    : InternalStorage<SmartObject*>(value)
{
}
