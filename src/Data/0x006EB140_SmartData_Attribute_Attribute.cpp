#include "JournalEntry.h"
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#define vector ObservableVector
#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
#undef vector

inline SmartData::IAttribute::~IAttribute() {}

#include "SmartData/Attribute.h"
#include "SmartData/Attribute.h"

// FUNCTION: 0x006EB140
template <>
SmartData::Attribute<JournalEntry*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}
