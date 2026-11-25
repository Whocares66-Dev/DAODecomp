namespace GUI { namespace GUICommunityFeatures { struct tagFilterData; } }
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

// FUNCTION: 0x00624D80
template<>
SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData*> const& value) : InternalStorage<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData*>>(value) {}
